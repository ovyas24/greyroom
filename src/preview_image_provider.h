// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "core/image_engine.h"

#include <QMutex>
#include <QObject>
#include <QQuickImageProvider>
#include <QString>

class PreviewImageProvider final : public QQuickImageProvider
{
    Q_OBJECT

public:
    PreviewImageProvider();

    void setRequest(
        const QString& sourcePath,
        const greyroom::EditRecipe& recipe,
        quint64 revision
    );

    [[nodiscard]] QImage requestImage(
        const QString& id,
        QSize* size,
        const QSize& requestedSize
    ) override;

signals:
    void previewFailed(quint64 revision, const QString& message);

private:
    QMutex requestMutex_;
    QMutex renderMutex_;
    QString sourcePath_;
    greyroom::EditRecipe recipe_;
    quint64 revision_ = 0;
    QString cachedSourcePath_;
    greyroom::ImageEngine cachedEngine_;
};
