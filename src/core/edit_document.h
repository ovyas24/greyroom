// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "core/edit_recipe.h"

#include <QString>

namespace greyroom {

class EditDocument final
{
public:
    static EditDocument load(
        const QString& originalPath,
        QString* error = nullptr
    );

    [[nodiscard]] bool isValid() const;
    [[nodiscard]] QString originalPath() const;
    [[nodiscard]] QString sidecarPath() const;
    [[nodiscard]] const EditRecipe& recipe() const;

    void setRecipe(const EditRecipe& recipe);
    [[nodiscard]] bool save(QString* error = nullptr);

private:
    QString originalPath_;
    EditRecipe recipe_;
    bool valid_ = false;
    bool preserveCorruptSidecar_ = false;
};

} // namespace greyroom
