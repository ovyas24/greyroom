// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "core/edit_recipe.h"

#include <QImage>
#include <QSize>
#include <QString>
#include <QStringList>

namespace greyroom {

class ImageEngine final
{
public:
    [[nodiscard]] static QStringList discoverReadableImages(
        const QString& folderPath
    );

    [[nodiscard]] bool open(
        const QString& sourcePath,
        QString* error = nullptr
    );

    [[nodiscard]] QImage renderPreview(
        const EditRecipe& recipe,
        const QSize& maximumSize,
        QString* error = nullptr
    ) const;

    [[nodiscard]] bool exportImage(
        const EditRecipe& recipe,
        const QString& destinationPath,
        QString* error = nullptr
    ) const;

private:
    [[nodiscard]] QImage render(
        const EditRecipe& recipe,
        const QSize& maximumSize
    ) const;

    QString sourcePath_;
    QImage sourceImage_;
};

} // namespace greyroom
