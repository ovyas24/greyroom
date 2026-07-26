// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_controller.h"

#include <QGuiApplication>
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

    AppController controller;
    QQmlApplicationEngine engine;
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
