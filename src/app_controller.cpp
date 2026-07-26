// SPDX-License-Identifier: GPL-3.0-or-later

#include "app_controller.h"

#include <QDir>

AppController::AppController(QObject* parent)
    : QObject(parent)
{
}

QString AppController::currentFolder() const
{
    return currentFolder_;
}

QString AppController::version() const
{
    return QStringLiteral(GREYROOM_VERSION);
}

void AppController::openFolder(const QUrl& folder)
{
    const auto selectedPath = folder.toLocalFile();
    if (selectedPath.isEmpty()) {
        return;
    }

    const auto localPath = QDir::cleanPath(selectedPath);
    if (localPath == currentFolder_) {
        return;
    }

    currentFolder_ = localPath;
    emit currentFolderChanged();
}
