// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "core/edit_document.h"

#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

class PreviewImageProvider;

class AppController final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString currentFolder READ currentFolder NOTIFY currentFolderChanged)
    Q_PROPERTY(QString version READ version CONSTANT)
    Q_PROPERTY(QStringList imageFiles READ imageFiles NOTIFY imageFilesChanged)
    Q_PROPERTY(QString currentImagePath READ currentImagePath NOTIFY currentImageChanged)
    Q_PROPERTY(QString currentImageName READ currentImageName NOTIFY currentImageChanged)
    Q_PROPERTY(QString previewSource READ previewSource NOTIFY previewSourceChanged)
    Q_PROPERTY(double exposure READ exposure WRITE setExposure NOTIFY exposureChanged)
    Q_PROPERTY(bool hasCurrentImage READ hasCurrentImage NOTIFY currentImageChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString statusMessage READ statusMessage NOTIFY statusMessageChanged)

public:
    explicit AppController(
        PreviewImageProvider* previewProvider,
        QObject* parent = nullptr
    );

    [[nodiscard]] QString currentFolder() const;
    [[nodiscard]] QString version() const;
    [[nodiscard]] QStringList imageFiles() const;
    [[nodiscard]] QString currentImagePath() const;
    [[nodiscard]] QString currentImageName() const;
    [[nodiscard]] QString previewSource() const;
    [[nodiscard]] double exposure() const;
    [[nodiscard]] bool hasCurrentImage() const;
    [[nodiscard]] bool busy() const;
    [[nodiscard]] QString statusMessage() const;

    Q_INVOKABLE void openFolder(const QUrl& folder);
    Q_INVOKABLE void selectImage(const QString& path);
    Q_INVOKABLE void exportCurrent(const QUrl& destination);

    void setExposure(double exposure);

signals:
    void currentFolderChanged();
    void imageFilesChanged();
    void currentImageChanged();
    void previewSourceChanged();
    void exposureChanged();
    void busyChanged();
    void statusMessageChanged();

private:
    void clearCurrentImage();
    void refreshPreview();
    void setBusy(bool busy);
    void setStatusMessage(const QString& message);

    PreviewImageProvider* previewProvider_;
    QString currentFolder_;
    QStringList imageFiles_;
    greyroom::EditDocument document_;
    QString previewSource_;
    double exposure_ = 0.0;
    bool busy_ = false;
    QString statusMessage_;
    quint64 folderScanRevision_ = 0;
    quint64 previewRevision_ = 0;
};
