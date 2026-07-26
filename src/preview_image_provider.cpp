// SPDX-License-Identifier: GPL-3.0-or-later

#include "preview_image_provider.h"

#include <QMutexLocker>

PreviewImageProvider::PreviewImageProvider()
    : QQuickImageProvider(
          QQuickImageProvider::Image,
          QQuickImageProvider::ForceAsynchronousImageLoading
      )
{
}

void PreviewImageProvider::setRequest(
    const QString& sourcePath,
    const greyroom::EditRecipe& recipe,
    quint64 revision
)
{
    const QMutexLocker lock(&requestMutex_);
    sourcePath_ = sourcePath;
    recipe_ = recipe;
    revision_ = revision;
}

QImage PreviewImageProvider::requestImage(
    const QString& id,
    QSize* size,
    const QSize& requestedSize
)
{
    Q_UNUSED(id)

    QString sourcePath;
    greyroom::EditRecipe recipe;
    quint64 revision = 0;
    {
        const QMutexLocker lock(&requestMutex_);
        sourcePath = sourcePath_;
        recipe = recipe_;
        revision = revision_;
    }

    if (sourcePath.isEmpty()) {
        return {};
    }

    const QMutexLocker renderLock(&renderMutex_);
    QString error;
    if (sourcePath != cachedSourcePath_) {
        if (!cachedEngine_.open(sourcePath, &error)) {
            cachedSourcePath_.clear();
            emit previewFailed(revision, error);
            return {};
        }
        cachedSourcePath_ = sourcePath;
    }

    auto maximumSize = requestedSize;
    if (!maximumSize.isValid()) {
        maximumSize = QSize(2048, 2048);
    }

    auto image = cachedEngine_.renderPreview(recipe, maximumSize, &error);
    if (image.isNull()) {
        emit previewFailed(revision, error);
        return {};
    }

    if (size != nullptr) {
        *size = image.size();
    }
    return image;
}
