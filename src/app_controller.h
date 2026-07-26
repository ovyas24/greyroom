// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QString>
#include <QUrl>

class AppController final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString currentFolder READ currentFolder NOTIFY currentFolderChanged)
    Q_PROPERTY(QString version READ version CONSTANT)

public:
    explicit AppController(QObject* parent = nullptr);

    [[nodiscard]] QString currentFolder() const;
    [[nodiscard]] QString version() const;

    Q_INVOKABLE void openFolder(const QUrl& folder);

signals:
    void currentFolderChanged();

private:
    QString currentFolder_;
};

