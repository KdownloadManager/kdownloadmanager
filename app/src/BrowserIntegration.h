// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QObject>
#include <QStringList>
#include <qqmlregistration.h>

namespace KDownloadManager
{

// Comprueba y repara el registro del host nativo en los navegadores.
class BrowserIntegration : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(QStringList problems READ problems NOTIFY changed)
    Q_PROPERTY(QString repairError READ repairError NOTIFY changed)

public:
    explicit BrowserIntegration(QObject *parent = nullptr);
    BrowserIntegration(const QString &home, const QString &binDir, const QString &root, QObject *parent = nullptr);

    QStringList problems() const;
    QString repairError() const;

    Q_INVOKABLE void check();
    Q_INVOKABLE bool repair();

Q_SIGNALS:
    void changed();

private:
    struct Browser {
        QString name;
        QString profileDir;
        QString userHostDir;
        QStringList systemHostDirs;
        bool firefox;
    };
    QList<Browser> browsers() const;
    bool manifestIsValid(const QString &file, bool firefox) const;
    QString wrapperPath() const;

    QString m_home;
    QString m_binDir;
    QString m_root; // prefijo de las rutas del sistema; vacío salvo en tests
    QStringList m_problems;
    QString m_repairError;
};

} // namespace KDownloadManager
