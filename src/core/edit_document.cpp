// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/edit_document.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>

#include <cmath>

namespace {

constexpr auto schemaVersion = 1;
constexpr auto sidecarSuffix = ".greyroom.json";

void setError(QString* error, const QString& message)
{
    if (error != nullptr) {
        *error = message;
    }
}

bool isNumberInRange(
    const QJsonValue& value,
    double minimum,
    double maximum
)
{
    if (!value.isDouble()) {
        return false;
    }

    const auto number = value.toDouble();
    return std::isfinite(number)
        && number >= minimum
        && number <= maximum;
}

bool isValidRecipe(
    const QJsonObject& root,
    const QString& expectedOriginalFile
)
{
    if (
        root.value(QStringLiteral("originalFile")).toString()
        != expectedOriginalFile
        || !root.value(QStringLiteral("edits")).isObject()
    ) {
        return false;
    }

    const auto edits = root.value(QStringLiteral("edits")).toObject();
    return isNumberInRange(
        edits.value(QStringLiteral("exposureEv")),
        -10.0,
        10.0
    );
}

} // namespace

namespace greyroom {

EditDocument EditDocument::load(
    const QString& originalPath,
    QString* error
)
{
    setError(error, {});

    EditDocument document;
    const QFileInfo original(originalPath);
    if (!original.exists() || !original.isFile()) {
        setError(
            error,
            QStringLiteral("The original image does not exist: %1")
                .arg(originalPath)
        );
        return document;
    }

    document.originalPath_ = original.absoluteFilePath();
    document.valid_ = true;

    QFile sidecar(document.sidecarPath());
    if (!sidecar.exists()) {
        return document;
    }

    if (!sidecar.open(QIODevice::ReadOnly)) {
        setError(
            error,
            QStringLiteral("Could not read the edit sidecar: %1")
                .arg(sidecar.errorString())
        );
        document.valid_ = false;
        return document;
    }

    QJsonParseError parseError;
    const auto json = QJsonDocument::fromJson(sidecar.readAll(), &parseError);
    const auto root = json.object();
    if (
        parseError.error != QJsonParseError::NoError
        || !json.isObject()
        || root.value(QStringLiteral("schemaVersion")).toInt() != schemaVersion
        || !isValidRecipe(root, original.fileName())
    ) {
        setError(
            error,
            QStringLiteral("The edit sidecar is corrupt or unsupported.")
        );
        document.preserveCorruptSidecar_ = true;
        return document;
    }

    const auto edits = root.value(QStringLiteral("edits")).toObject();
    document.recipe_.exposureEv =
        edits.value(QStringLiteral("exposureEv")).toDouble();

    return document;
}

bool EditDocument::isValid() const
{
    return valid_;
}

QString EditDocument::originalPath() const
{
    return originalPath_;
}

QString EditDocument::sidecarPath() const
{
    return originalPath_ + QString::fromLatin1(sidecarSuffix);
}

const EditRecipe& EditDocument::recipe() const
{
    return recipe_;
}

void EditDocument::setRecipe(const EditRecipe& recipe)
{
    recipe_ = recipe;
}

bool EditDocument::save(QString* error)
{
    setError(error, {});
    if (!valid_) {
        setError(error, QStringLiteral("Cannot save an invalid edit document."));
        return false;
    }

    const QJsonObject edits {
        {QStringLiteral("exposureEv"), recipe_.exposureEv},
    };
    const QJsonObject root {
        {QStringLiteral("schemaVersion"), schemaVersion},
        {
            QStringLiteral("originalFile"),
            QFileInfo(originalPath_).fileName()
        },
        {QStringLiteral("edits"), edits},
    };

    if (!isValidRecipe(root, QFileInfo(originalPath_).fileName())) {
        setError(error, QStringLiteral("The edit recipe is invalid."));
        return false;
    }

    if (preserveCorruptSidecar_) {
        const auto backupPath =
            sidecarPath() + QStringLiteral(".corrupt");
        if (QFileInfo::exists(backupPath)) {
            setError(
                error,
                QStringLiteral(
                    "A corrupt-sidecar backup already exists; "
                    "the current corrupt sidecar was not replaced."
                )
            );
            return false;
        }
        if (!QFile::copy(sidecarPath(), backupPath)) {
            setError(
                error,
                QStringLiteral("Could not preserve the corrupt edit sidecar.")
            );
            return false;
        }
    }

    QSaveFile sidecar(sidecarPath());
    if (!sidecar.open(QIODevice::WriteOnly)) {
        setError(
            error,
            QStringLiteral("Could not open the edit sidecar: %1")
                .arg(sidecar.errorString())
        );
        return false;
    }

    const auto bytes = QJsonDocument(root).toJson(QJsonDocument::Indented);
    if (sidecar.write(bytes) != bytes.size()) {
        sidecar.cancelWriting();
        setError(
            error,
            QStringLiteral("Could not write the complete edit sidecar.")
        );
        return false;
    }

    if (!sidecar.commit()) {
        setError(
            error,
            QStringLiteral("Could not commit the edit sidecar: %1")
                .arg(sidecar.errorString())
        );
        return false;
    }

    preserveCorruptSidecar_ = false;
    return true;
}

} // namespace greyroom
