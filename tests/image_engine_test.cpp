// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/image_engine.h"

#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QTemporaryDir>
#include <QtTest>

#include <limits>

namespace {

QByteArray readFile(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }

    return file.readAll();
}

} // namespace

class ImageEngineTest final : public QObject
{
    Q_OBJECT

private slots:
    void previewAndExportShareOneExposureDefinition();
    void exportRefusesAPathThatResolvesToTheOriginal();
    void opensConfiguredRawSample();
    void failedOpenCannotReuseThePreviousImage();
    void rejectsANonFiniteExposureRecipe();
    void discoversOnlyReadableImagesByContent();
    void undecodableInputFailsWithoutCreatingOutput();
    void exportRefusesToReplaceAnotherExistingImage();
    void exportDoesNotReplaceADanglingDestinationLink();
};

void ImageEngineTest::previewAndExportShareOneExposureDefinition()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage fixture(2, 1, QImage::Format_ARGB32);
    fixture.fill(QColor(64, 64, 64));
    const auto originalPath =
        directory.filePath(QStringLiteral("original.png"));
    QVERIFY(fixture.save(originalPath, "PNG"));
    const auto originalBytes = readFile(originalPath);

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(originalPath, &error), qPrintable(error));

    greyroom::EditRecipe recipe;
    recipe.exposureEv = 1.0;
    const auto preview = engine.renderPreview(recipe, QSize(2, 1), &error);
    QVERIFY2(!preview.isNull(), qPrintable(error));
    QCOMPARE(preview.pixelColor(0, 0), QColor(90, 90, 90));

    const auto exportPath =
        directory.filePath(QStringLiteral("rendered.png"));
    QVERIFY2(
        engine.exportImage(recipe, exportPath, &error),
        qPrintable(error)
    );

    const QImage exported(exportPath);
    QVERIFY(!exported.isNull());
    QCOMPARE(exported.pixelColor(0, 0), preview.pixelColor(0, 0));
    QCOMPARE(exported.pixelColor(1, 0), preview.pixelColor(1, 0));
    QCOMPARE(readFile(originalPath), originalBytes);
}

void ImageEngineTest::exportRefusesAPathThatResolvesToTheOriginal()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage fixture(1, 1, QImage::Format_ARGB32);
    fixture.fill(Qt::gray);
    const auto originalPath =
        directory.filePath(QStringLiteral("original.png"));
    QVERIFY(fixture.save(originalPath, "PNG"));
    const auto originalBytes = readFile(originalPath);

    const auto aliasPath =
        directory.filePath(QStringLiteral("original-alias.png"));
    QVERIFY(QFile::link(originalPath, aliasPath));

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(originalPath, &error), qPrintable(error));
    QVERIFY(!engine.exportImage({}, aliasPath, &error));
    QVERIFY(error.contains(QStringLiteral("original"), Qt::CaseInsensitive));
    QCOMPARE(readFile(originalPath), originalBytes);
}

void ImageEngineTest::opensConfiguredRawSample()
{
    const auto rawPath =
        qEnvironmentVariable("GREYROOM_RAW_SAMPLE");
    if (rawPath.isEmpty()) {
        QSKIP("Set GREYROOM_RAW_SAMPLE to exercise an external camera file.");
    }

    const auto originalBytes = readFile(rawPath);
    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(rawPath, &error), qPrintable(error));

    greyroom::EditRecipe recipe;
    recipe.exposureEv = 0.5;
    const auto preview =
        engine.renderPreview(recipe, QSize(640, 480), &error);
    QVERIFY2(!preview.isNull(), qPrintable(error));
    QVERIFY(preview.width() <= 640);
    QVERIFY(preview.height() <= 480);
    QVERIFY(preview.width() > 0);
    QVERIFY(preview.height() > 0);

    QTemporaryDir exportDirectory;
    QVERIFY(exportDirectory.isValid());
    const auto exportPath =
        exportDirectory.filePath(QStringLiteral("raw-render.png"));
    QVERIFY2(
        engine.exportImage(recipe, exportPath, &error),
        qPrintable(error)
    );
    QVERIFY(!QImage(exportPath).isNull());
    QCOMPARE(readFile(rawPath), originalBytes);
}

void ImageEngineTest::failedOpenCannotReuseThePreviousImage()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage fixture(1, 1, QImage::Format_ARGB32);
    fixture.fill(Qt::white);
    const auto validPath =
        directory.filePath(QStringLiteral("valid.png"));
    QVERIFY(fixture.save(validPath, "PNG"));

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(validPath, &error), qPrintable(error));
    QVERIFY(
        !engine.open(
            directory.filePath(QStringLiteral("missing.png")),
            &error
        )
    );

    const auto preview = engine.renderPreview({}, QSize(1, 1), &error);
    QVERIFY(preview.isNull());
    QVERIFY(!error.isEmpty());
}

void ImageEngineTest::rejectsANonFiniteExposureRecipe()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage fixture(1, 1, QImage::Format_ARGB32);
    fixture.fill(Qt::white);
    const auto originalPath =
        directory.filePath(QStringLiteral("original.png"));
    QVERIFY(fixture.save(originalPath, "PNG"));

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(originalPath, &error), qPrintable(error));

    greyroom::EditRecipe recipe;
    recipe.exposureEv = std::numeric_limits<double>::quiet_NaN();
    QVERIFY(engine.renderPreview(recipe, QSize(1, 1), &error).isNull());
    QVERIFY(!error.isEmpty());

    const auto exportPath =
        directory.filePath(QStringLiteral("invalid.png"));
    QVERIFY(!engine.exportImage(recipe, exportPath, &error));
    QVERIFY(!error.isEmpty());
    QVERIFY(!QFileInfo::exists(exportPath));
}

void ImageEngineTest::discoversOnlyReadableImagesByContent()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage fixture(1, 1, QImage::Format_ARGB32);
    fixture.fill(Qt::white);
    const auto readablePath =
        directory.filePath(QStringLiteral("readable.camera"));
    QVERIFY(fixture.save(readablePath, "PNG"));

    const auto unreadablePath =
        directory.filePath(QStringLiteral("unreadable.png"));
    QFile unreadableFile(unreadablePath);
    QVERIFY(unreadableFile.open(QIODevice::WriteOnly));
    QCOMPARE(unreadableFile.write("not an image"), 12);
    unreadableFile.close();

    QCOMPARE(
        greyroom::ImageEngine::discoverReadableImages(directory.path()),
        QStringList {readablePath}
    );
}

void ImageEngineTest::undecodableInputFailsWithoutCreatingOutput()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const auto invalidPath =
        directory.filePath(QStringLiteral("broken.nef"));
    const QByteArray invalidBytes("not a camera image");
    QFile invalidFile(invalidPath);
    QVERIFY(invalidFile.open(QIODevice::WriteOnly));
    QCOMPARE(invalidFile.write(invalidBytes), invalidBytes.size());
    invalidFile.close();

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY(!engine.open(invalidPath, &error));
    QVERIFY(error.contains(QStringLiteral("decode"), Qt::CaseInsensitive));

    const auto exportPath =
        directory.filePath(QStringLiteral("must-not-exist.png"));
    QVERIFY(!engine.exportImage({}, exportPath, &error));
    QVERIFY(!error.isEmpty());
    QVERIFY(!QFileInfo::exists(exportPath));
    QCOMPARE(readFile(invalidPath), invalidBytes);
}

void ImageEngineTest::exportRefusesToReplaceAnotherExistingImage()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage sourceFixture(1, 1, QImage::Format_ARGB32);
    sourceFixture.fill(Qt::white);
    const auto sourcePath =
        directory.filePath(QStringLiteral("source.png"));
    QVERIFY(sourceFixture.save(sourcePath, "PNG"));

    QImage otherFixture(1, 1, QImage::Format_ARGB32);
    otherFixture.fill(Qt::black);
    const auto otherOriginalPath =
        directory.filePath(QStringLiteral("other-original.png"));
    QVERIFY(otherFixture.save(otherOriginalPath, "PNG"));
    const auto otherOriginalBytes = readFile(otherOriginalPath);

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(sourcePath, &error), qPrintable(error));
    QVERIFY(!engine.exportImage({}, otherOriginalPath, &error));
    QVERIFY(error.contains(QStringLiteral("exists"), Qt::CaseInsensitive));
    QCOMPARE(readFile(otherOriginalPath), otherOriginalBytes);
}

void ImageEngineTest::exportDoesNotReplaceADanglingDestinationLink()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    QImage fixture(1, 1, QImage::Format_ARGB32);
    fixture.fill(Qt::white);
    const auto sourcePath =
        directory.filePath(QStringLiteral("source.png"));
    QVERIFY(fixture.save(sourcePath, "PNG"));

    const auto missingTarget =
        directory.filePath(QStringLiteral("missing-target.png"));
    const auto danglingDestination =
        directory.filePath(QStringLiteral("dangling.png"));
    QVERIFY(QFile::link(missingTarget, danglingDestination));
    QVERIFY(QFileInfo(danglingDestination).isSymLink());

    greyroom::ImageEngine engine;
    QString error;
    QVERIFY2(engine.open(sourcePath, &error), qPrintable(error));
    QVERIFY(!engine.exportImage({}, danglingDestination, &error));
    QVERIFY(!error.isEmpty());
    QVERIFY(QFileInfo(danglingDestination).isSymLink());
    QCOMPARE(
        QFileInfo(danglingDestination).symLinkTarget(),
        missingTarget
    );
}

QTEST_GUILESS_MAIN(ImageEngineTest)

#include "image_engine_test.moc"
