// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_controller.h"

#include "core/image_engine.h"
#include "preview_image_provider.h"

#include <QDir>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QtConcurrentRun>

AppController::AppController(
    PreviewImageProvider* previewProvider,
    QObject* parent
)
    : QObject(parent)
    , previewProvider_(previewProvider)
{
    Q_ASSERT(previewProvider_ != nullptr);
    connect(
        previewProvider_,
        &PreviewImageProvider::previewFailed,
        this,
        [this](quint64 revision, const QString& message) {
            if (revision == previewRevision_) {
                setStatusMessage(message);
            }
        }
    );
}

QString AppController::currentFolder() const
{
    return currentFolder_;
}

QString AppController::version() const
{
    return QStringLiteral(GREYROOM_VERSION);
}

QStringList AppController::imageFiles() const
{
    return imageFiles_;
}

QString AppController::currentImagePath() const
{
    return document_.originalPath();
}

QString AppController::currentImageName() const
{
    return QFileInfo(document_.originalPath()).fileName();
}

QString AppController::previewSource() const
{
    return previewSource_;
}

double AppController::exposure() const
{
    return exposure_;
}

bool AppController::hasCurrentImage() const
{
    return document_.isValid();
}

bool AppController::busy() const
{
    return busy_;
}

QString AppController::statusMessage() const
{
    return statusMessage_;
}

void AppController::openFolder(const QUrl& folder)
{
    const auto selectedPath = folder.toLocalFile();
    if (selectedPath.isEmpty()) {
        return;
    }

    const auto localPath = QDir::cleanPath(selectedPath);
    const QFileInfo selectedFolder(localPath);
    if (!selectedFolder.exists() || !selectedFolder.isDir()) {
        setStatusMessage(QStringLiteral("The selected folder is unavailable."));
        return;
    }

    if (selectedFolder.absoluteFilePath() == currentFolder_) {
        return;
    }

    currentFolder_ = selectedFolder.absoluteFilePath();
    emit currentFolderChanged();

    ++folderScanRevision_;
    const auto revision = folderScanRevision_;
    const auto folderPath = currentFolder_;

    imageFiles_.clear();
    emit imageFilesChanged();
    clearCurrentImage();
    setStatusMessage(QStringLiteral("Scanning folder…"));

    auto* watcher = new QFutureWatcher<QStringList>(this);
    connect(
        watcher,
        &QFutureWatcher<QStringList>::finished,
        this,
        [this, watcher, revision, folderPath] {
            const auto files = watcher->result();
            watcher->deleteLater();
            if (
                revision != folderScanRevision_
                || folderPath != currentFolder_
            ) {
                return;
            }

            imageFiles_ = files;
            emit imageFilesChanged();

            if (imageFiles_.isEmpty()) {
                setStatusMessage(
                    QStringLiteral(
                        "No supported images found in this folder."
                    )
                );
                return;
            }

            selectImage(imageFiles_.first());
        }
    );
    watcher->setFuture(
        QtConcurrent::run(
            [folderPath] {
                return greyroom::ImageEngine::discoverReadableImages(
                    folderPath
                );
            }
        )
    );
}

void AppController::selectImage(const QString& path)
{
    if (!imageFiles_.contains(path)) {
        setStatusMessage(QStringLiteral("That image is outside the open folder."));
        return;
    }

    QString warning;
    auto document = greyroom::EditDocument::load(path, &warning);
    if (!document.isValid()) {
        setStatusMessage(warning);
        return;
    }

    document_ = std::move(document);
    exposure_ = document_.recipe().exposureEv;
    emit currentImageChanged();
    emit exposureChanged();
    refreshPreview();

    if (!warning.isEmpty()) {
        setStatusMessage(warning);
    } else {
        setStatusMessage(
            QStringLiteral("Editing %1").arg(currentImageName())
        );
    }
}

void AppController::exportCurrent(const QUrl& destination)
{
    if (!hasCurrentImage() || busy_) {
        return;
    }

    const auto destinationPath = destination.toLocalFile();
    if (destinationPath.isEmpty()) {
        setStatusMessage(QStringLiteral("Choose a local export destination."));
        return;
    }

    const auto sourcePath = document_.originalPath();
    const auto recipe = document_.recipe();
    setBusy(true);
    setStatusMessage(QStringLiteral("Exporting…"));

    auto* watcher = new QFutureWatcher<QString>(this);
    connect(
        watcher,
        &QFutureWatcher<QString>::finished,
        this,
        [this, watcher, destinationPath] {
            const auto error = watcher->result();
            watcher->deleteLater();
            setBusy(false);
            if (!error.isEmpty()) {
                setStatusMessage(error);
                return;
            }

            setStatusMessage(
                QStringLiteral("Exported %1")
                    .arg(QFileInfo(destinationPath).fileName())
            );
        }
    );

    watcher->setFuture(QtConcurrent::run(
        [sourcePath, recipe, destinationPath] {
            greyroom::ImageEngine engine;
            QString error;
            if (!engine.open(sourcePath, &error)) {
                return error;
            }
            if (!engine.exportImage(recipe, destinationPath, &error)) {
                return error;
            }
            return QString();
        }
    ));
}

void AppController::setExposure(double exposure)
{
    if (!hasCurrentImage()) {
        return;
    }

    const auto boundedExposure = qBound(-5.0, exposure, 5.0);
    if (qFuzzyCompare(exposure_, boundedExposure)) {
        return;
    }

    exposure_ = boundedExposure;
    auto recipe = document_.recipe();
    recipe.exposureEv = exposure_;
    document_.setRecipe(recipe);
    emit exposureChanged();

    QString error;
    if (!document_.save(&error)) {
        setStatusMessage(error);
    } else {
        setStatusMessage(
            QStringLiteral("Saved edits for %1").arg(currentImageName())
        );
    }
    refreshPreview();
}

void AppController::clearCurrentImage()
{
    ++previewRevision_;
    document_ = {};
    exposure_ = 0.0;
    previewSource_.clear();
    emit currentImageChanged();
    emit exposureChanged();
    emit previewSourceChanged();
}

void AppController::refreshPreview()
{
    if (!hasCurrentImage()) {
        return;
    }

    ++previewRevision_;
    previewProvider_->setRequest(
        document_.originalPath(),
        document_.recipe(),
        previewRevision_
    );
    previewSource_ = QStringLiteral(
        "image://greyroom-preview/current?revision=%1"
    ).arg(previewRevision_);
    emit previewSourceChanged();
}

void AppController::setBusy(bool busy)
{
    if (busy_ == busy) {
        return;
    }
    busy_ = busy;
    emit busyChanged();
}

void AppController::setStatusMessage(const QString& message)
{
    if (statusMessage_ == message) {
        return;
    }
    statusMessage_ = message;
    emit statusMessageChanged();
}
