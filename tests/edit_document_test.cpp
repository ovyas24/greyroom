// SPDX-License-Identifier: GPL-3.0-or-later

#include "core/edit_document.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QtTest>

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

class EditDocumentTest final : public QObject
{
    Q_OBJECT

private slots:
    void savesAndReloadsEditsWithoutChangingTheOriginal();
    void recoversFromACorruptSidecarWithoutLosingItsBytes();
    void treatsAnInvalidRecipeAsCorrupt();
    void refusesToSaveAnInvalidRecipe();
    void refusesToDiscardASecondCorruptSidecar();
};

void EditDocumentTest::savesAndReloadsEditsWithoutChangingTheOriginal()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const auto originalPath = directory.filePath(QStringLiteral("photo.raw"));
    const QByteArray originalBytes("immutable camera data");
    QFile original(originalPath);
    QVERIFY(original.open(QIODevice::WriteOnly));
    QCOMPARE(original.write(originalBytes), originalBytes.size());
    original.close();

    QString error;
    auto document = greyroom::EditDocument::load(originalPath, &error);
    QVERIFY2(document.isValid(), qPrintable(error));
    QCOMPARE(document.recipe().exposureEv, 0.0);

    auto recipe = document.recipe();
    recipe.exposureEv = 1.25;
    document.setRecipe(recipe);

    QVERIFY2(document.save(&error), qPrintable(error));
    QCOMPARE(readFile(originalPath), originalBytes);

    const auto sidecarBytes = readFile(document.sidecarPath());
    const auto sidecar = QJsonDocument::fromJson(sidecarBytes).object();
    QCOMPARE(sidecar.value(QStringLiteral("schemaVersion")).toInt(), 1);
    QCOMPARE(
        sidecar.value(QStringLiteral("originalFile")).toString(),
        QStringLiteral("photo.raw")
    );

    auto reopened = greyroom::EditDocument::load(originalPath, &error);
    QVERIFY2(reopened.isValid(), qPrintable(error));
    QCOMPARE(reopened.recipe().exposureEv, 1.25);
    QCOMPARE(readFile(originalPath), originalBytes);
}

void EditDocumentTest::recoversFromACorruptSidecarWithoutLosingItsBytes()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const auto originalPath = directory.filePath(QStringLiteral("photo.dng"));
    QFile original(originalPath);
    QVERIFY(original.open(QIODevice::WriteOnly));
    QCOMPARE(original.write("original"), 8);
    original.close();

    const auto sidecarPath = originalPath + QStringLiteral(".greyroom.json");
    const QByteArray corruptBytes("{not valid json");
    QFile sidecar(sidecarPath);
    QVERIFY(sidecar.open(QIODevice::WriteOnly));
    QCOMPARE(sidecar.write(corruptBytes), corruptBytes.size());
    sidecar.close();

    QString warning;
    auto document = greyroom::EditDocument::load(originalPath, &warning);
    QVERIFY(document.isValid());
    QVERIFY(!warning.isEmpty());
    QCOMPARE(document.recipe().exposureEv, 0.0);

    auto recipe = document.recipe();
    recipe.exposureEv = -0.5;
    document.setRecipe(recipe);

    QString error;
    QVERIFY2(document.save(&error), qPrintable(error));
    QCOMPARE(
        readFile(sidecarPath + QStringLiteral(".corrupt")),
        corruptBytes
    );

    recipe.exposureEv = 0.75;
    document.setRecipe(recipe);
    QVERIFY2(document.save(&error), qPrintable(error));
    QCOMPARE(
        readFile(sidecarPath + QStringLiteral(".corrupt")),
        corruptBytes
    );

    auto reopened = greyroom::EditDocument::load(originalPath, &error);
    QVERIFY2(reopened.isValid(), qPrintable(error));
    QCOMPARE(reopened.recipe().exposureEv, 0.75);
}

void EditDocumentTest::treatsAnInvalidRecipeAsCorrupt()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const auto originalPath = directory.filePath(QStringLiteral("photo.nef"));
    QFile original(originalPath);
    QVERIFY(original.open(QIODevice::WriteOnly));
    QCOMPARE(original.write("original"), 8);
    original.close();

    const QJsonObject invalidEdits {
        {QStringLiteral("exposureEv"), QStringLiteral("very bright")},
    };
    const QJsonObject invalidRoot {
        {QStringLiteral("schemaVersion"), 1},
        {QStringLiteral("originalFile"), QStringLiteral("photo.nef")},
        {QStringLiteral("edits"), invalidEdits},
    };
    QFile sidecar(originalPath + QStringLiteral(".greyroom.json"));
    QVERIFY(sidecar.open(QIODevice::WriteOnly));
    const auto invalidBytes =
        QJsonDocument(invalidRoot).toJson(QJsonDocument::Compact);
    QCOMPARE(sidecar.write(invalidBytes), invalidBytes.size());
    sidecar.close();

    QString warning;
    const auto document =
        greyroom::EditDocument::load(originalPath, &warning);
    QVERIFY(document.isValid());
    QVERIFY(!warning.isEmpty());
    QCOMPARE(document.recipe().exposureEv, 0.0);
}

void EditDocumentTest::refusesToSaveAnInvalidRecipe()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const auto originalPath = directory.filePath(QStringLiteral("photo.arw"));
    const QByteArray originalBytes("original");
    QFile original(originalPath);
    QVERIFY(original.open(QIODevice::WriteOnly));
    QCOMPARE(original.write(originalBytes), originalBytes.size());
    original.close();

    QString error;
    auto document = greyroom::EditDocument::load(originalPath, &error);
    QVERIFY2(document.isValid(), qPrintable(error));
    auto recipe = document.recipe();
    recipe.exposureEv = 11.0;
    document.setRecipe(recipe);

    QVERIFY(!document.save(&error));
    QVERIFY(!error.isEmpty());
    QVERIFY(!QFileInfo::exists(document.sidecarPath()));
    QCOMPARE(readFile(originalPath), originalBytes);
}

void EditDocumentTest::refusesToDiscardASecondCorruptSidecar()
{
    QTemporaryDir directory;
    QVERIFY(directory.isValid());

    const auto originalPath = directory.filePath(QStringLiteral("photo.cr3"));
    QFile original(originalPath);
    QVERIFY(original.open(QIODevice::WriteOnly));
    QCOMPARE(original.write("original"), 8);
    original.close();

    const auto sidecarPath = originalPath + QStringLiteral(".greyroom.json");
    const auto backupPath = sidecarPath + QStringLiteral(".corrupt");
    QFile sidecar(sidecarPath);
    QVERIFY(sidecar.open(QIODevice::WriteOnly));
    QCOMPARE(sidecar.write("new corrupt bytes"), 17);
    sidecar.close();
    QFile backup(backupPath);
    QVERIFY(backup.open(QIODevice::WriteOnly));
    QCOMPARE(backup.write("older corrupt bytes"), 19);
    backup.close();

    QString warning;
    auto document = greyroom::EditDocument::load(originalPath, &warning);
    QVERIFY(document.isValid());
    QVERIFY(!warning.isEmpty());

    auto recipe = document.recipe();
    recipe.exposureEv = 0.5;
    document.setRecipe(recipe);

    QString error;
    QVERIFY(!document.save(&error));
    QVERIFY(!error.isEmpty());
    QCOMPARE(readFile(sidecarPath), QByteArray("new corrupt bytes"));
    QCOMPARE(readFile(backupPath), QByteArray("older corrupt bytes"));
}

QTEST_GUILESS_MAIN(EditDocumentTest)

#include "edit_document_test.moc"
