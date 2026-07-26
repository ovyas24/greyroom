// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_controller.h"
#include "preview_image_provider.h"

#include <QGuiApplication>
#include <QFileInfo>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlError>

#include <cstdlib>
#include <cstdio>

int main(int argc, char* argv[])
{
    QGuiApplication application(argc, argv);
    QGuiApplication::setApplicationName(QStringLiteral("Greyroom"));
    QGuiApplication::setOrganizationName(QStringLiteral("Greyroom"));
    QGuiApplication::setApplicationVersion(QStringLiteral(GREYROOM_VERSION));

    QQmlApplicationEngine engine;
    auto* previewProvider = new PreviewImageProvider;
    engine.addImageProvider(
        QStringLiteral("greyroom-preview"),
        previewProvider
    );
    AppController controller(previewProvider);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::warnings,
        &application,
        [](const QList<QQmlError>& warnings) {
            for (const auto& warning : warnings) {
                const auto message = warning.toString().toLocal8Bit();
                std::fprintf(stderr, "%s\n", message.constData());
            }
        }
    );
    engine.rootContext()->setContextProperty(
        QStringLiteral("AppController"),
        &controller
    );

    if (argc > 1) {
        const QFileInfo startupFolder(
            QString::fromLocal8Bit(argv[1])
        );
        if (startupFolder.isDir()) {
            controller.openFolder(
                QUrl::fromLocalFile(startupFolder.absoluteFilePath())
            );
        }
    }

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &application,
        [] {
            std::fprintf(
                stderr,
                "Greyroom failed to create its QML root object.\n"
            );
            QCoreApplication::exit(EXIT_FAILURE);
        },
        Qt::QueuedConnection
    );

    engine.loadFromModule(QStringLiteral("Greyroom"), QStringLiteral("Main"));

    return application.exec();
}
