// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/image_engine.h"

#include <QColorSpace>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QImageWriter>
#include <QTemporaryFile>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstring>
#include <unistd.h>

namespace {

void setError(QString* error, const QString& message)
{
    if (error != nullptr) {
        *error = message;
    }
}

bool isValidExposure(double exposureEv)
{
    return std::isfinite(exposureEv)
        && exposureEv >= -10.0
        && exposureEv <= 10.0;
}

bool validateRenderRequest(
    const QImage& sourceImage,
    const greyroom::EditRecipe& recipe,
    QString* error
)
{
    if (sourceImage.isNull()) {
        setError(error, QStringLiteral("No source image is open."));
        return false;
    }
    if (!isValidExposure(recipe.exposureEv)) {
        setError(error, QStringLiteral("The exposure recipe is invalid."));
        return false;
    }

    return true;
}

double srgbToLinear(double value)
{
    if (value <= 0.04045) {
        return value / 12.92;
    }

    return std::pow((value + 0.055) / 1.055, 2.4);
}

double linearToSrgb(double value)
{
    if (value <= 0.0031308) {
        return value * 12.92;
    }

    return 1.055 * std::pow(value, 1.0 / 2.4) - 0.055;
}

int adjustedChannel(int channel, double factor)
{
    const auto encoded = static_cast<double>(channel) / 255.0;
    const auto adjusted =
        std::clamp(srgbToLinear(encoded) * factor, 0.0, 1.0);
    return std::clamp(
        qRound(linearToSrgb(adjusted) * 255.0),
        0,
        255
    );
}

QImage applyExposure(const QImage& source, double exposureEv)
{
    auto image = source.convertToFormat(QImage::Format_RGBA8888);
    const auto boundedExposure = std::clamp(exposureEv, -10.0, 10.0);
    const auto factor = std::exp2(boundedExposure);

    for (auto y = 0; y < image.height(); ++y) {
        auto* pixels = image.scanLine(y);
        for (auto x = 0; x < image.width(); ++x) {
            const auto offset = x * 4;
            pixels[offset] = static_cast<uchar>(
                adjustedChannel(pixels[offset], factor)
            );
            pixels[offset + 1] = static_cast<uchar>(
                adjustedChannel(pixels[offset + 1], factor)
            );
            pixels[offset + 2] = static_cast<uchar>(
                adjustedChannel(pixels[offset + 2], factor)
            );
        }
    }

    image.setColorSpace(QColorSpace::SRgb);
    return image;
}

QByteArray formatForPath(const QString& path)
{
    const auto suffix = QFileInfo(path).suffix().toLower();
    if (suffix == QStringLiteral("jpg") || suffix == QStringLiteral("jpeg")) {
        return QByteArrayLiteral("JPEG");
    }
    if (suffix == QStringLiteral("png")) {
        return QByteArrayLiteral("PNG");
    }
    if (suffix == QStringLiteral("tif") || suffix == QStringLiteral("tiff")) {
        return QByteArrayLiteral("TIFF");
    }

    return {};
}

QString resolvedPath(const QString& path)
{
    const QFileInfo file(path);
    const auto canonicalPath = file.canonicalFilePath();
    if (!canonicalPath.isEmpty()) {
        return canonicalPath;
    }

    return file.absoluteFilePath();
}

} // namespace

namespace greyroom {

QStringList ImageEngine::discoverReadableImages(const QString& folderPath)
{
    QStringList files;
    QDirIterator iterator(
        folderPath,
        QDir::Files | QDir::Readable | QDir::NoDotAndDotDot
    );
    while (iterator.hasNext()) {
        const QFileInfo file(iterator.next());
        QImageReader reader(file.absoluteFilePath());
        if (reader.canRead()) {
            files.append(file.absoluteFilePath());
        }
    }
    files.sort(Qt::CaseInsensitive);
    return files;
}

bool ImageEngine::open(const QString& sourcePath, QString* error)
{
    setError(error, {});
    sourcePath_.clear();
    sourceImage_ = {};

    const QFileInfo source(sourcePath);
    if (!source.exists() || !source.isFile()) {
        setError(
            error,
            QStringLiteral("The source image does not exist: %1")
                .arg(sourcePath)
        );
        return false;
    }

    QImageReader reader(source.absoluteFilePath());
    reader.setAutoTransform(true);
    auto image = reader.read();
    if (image.isNull()) {
        setError(
            error,
            QStringLiteral("Could not decode %1: %2")
                .arg(source.fileName(), reader.errorString())
        );
        return false;
    }

    if (image.colorSpace().isValid()) {
        image.convertToColorSpace(QColorSpace::SRgb);
    } else {
        image.setColorSpace(QColorSpace::SRgb);
    }

    sourcePath_ = source.absoluteFilePath();
    sourceImage_ = std::move(image);
    return true;
}

QImage ImageEngine::renderPreview(
    const EditRecipe& recipe,
    const QSize& maximumSize,
    QString* error
) const
{
    setError(error, {});
    if (!validateRenderRequest(sourceImage_, recipe, error)) {
        return {};
    }

    return render(recipe, maximumSize);
}

bool ImageEngine::exportImage(
    const EditRecipe& recipe,
    const QString& destinationPath,
    QString* error
) const
{
    setError(error, {});
    if (!validateRenderRequest(sourceImage_, recipe, error)) {
        return false;
    }

    const auto destination = QFileInfo(destinationPath).absoluteFilePath();
    if (resolvedPath(destination) == resolvedPath(sourcePath_)) {
        setError(
            error,
            QStringLiteral("Export cannot overwrite the original image.")
        );
        return false;
    }
    if (QFileInfo::exists(destination)) {
        setError(
            error,
            QStringLiteral(
                "The export destination already exists; choose a new filename."
            )
        );
        return false;
    }

    const auto format = formatForPath(destination);
    if (format.isEmpty()) {
        setError(
            error,
            QStringLiteral("Export supports JPEG, PNG, and TIFF destinations.")
        );
        return false;
    }

    const auto destinationDirectory =
        QFileInfo(destination).absoluteDir();
    QTemporaryFile output(
        destinationDirectory.filePath(
            QStringLiteral(".greyroom-export-XXXXXX.partial")
        )
    );
    output.setAutoRemove(true);
    if (!output.open()) {
        setError(
            error,
            QStringLiteral("Could not open the export destination: %1")
                .arg(output.errorString())
        );
        return false;
    }

    const auto rendered = render(recipe, {});
    QImageWriter writer(&output, format);
    if (format == QByteArrayLiteral("JPEG")) {
        writer.setQuality(92);
    }
    if (!writer.write(rendered)) {
        setError(
            error,
            QStringLiteral("Could not encode the export: %1")
                .arg(writer.errorString())
        );
        return false;
    }

    if (!output.flush()) {
        setError(
            error,
            QStringLiteral("Could not flush the export: %1")
                .arg(output.errorString())
        );
        return false;
    }
    if (::fsync(static_cast<int>(output.handle())) != 0) {
        const auto syncError = errno;
        setError(
            error,
            QStringLiteral("Could not sync the export: %1")
                .arg(QString::fromLocal8Bit(std::strerror(syncError)))
        );
        return false;
    }
    if (
        !output.setPermissions(
            QFileDevice::ReadOwner
            | QFileDevice::WriteOwner
            | QFileDevice::ReadGroup
            | QFileDevice::ReadOther
        )
    ) {
        setError(
            error,
            QStringLiteral("Could not set export file permissions.")
        );
        return false;
    }

    const auto temporaryName = QFile::encodeName(output.fileName());
    const auto destinationName = QFile::encodeName(destination);
    if (
        ::link(temporaryName.constData(), destinationName.constData()) != 0
    ) {
        const auto linkError = errno;
        if (linkError == EEXIST) {
            setError(
                error,
                QStringLiteral(
                    "The export destination already exists; "
                    "choose a new filename."
                )
            );
        } else {
            setError(
                error,
                QStringLiteral("Could not publish the export: %1")
                    .arg(QString::fromLocal8Bit(std::strerror(linkError)))
            );
        }
        return false;
    }

    return true;
}

QImage ImageEngine::render(
    const EditRecipe& recipe,
    const QSize& maximumSize
) const
{
    auto image = sourceImage_;
    if (
        maximumSize.isValid()
        && (
            image.width() > maximumSize.width()
            || image.height() > maximumSize.height()
        )
    ) {
        image = image.scaled(
            maximumSize,
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        );
    }

    return applyExposure(image, recipe.exposureEv);
}

} // namespace greyroom
