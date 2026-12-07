// SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include "kdownloadmanager.h"

#include <QJSEngine>
#include <QQmlEngine>

namespace KDownloadManager
{

struct SettingsForeign
{
    Q_GADGET
    QML_FOREIGN(KDownloadManager::Settings)
    QML_NAMED_ELEMENT(Settings)
    QML_SINGLETON

public:
    static Settings *create(::QQmlEngine *qmlEngine, ::QJSEngine *jsEngine)
    {
        Q_UNUSED(qmlEngine)
        Q_UNUSED(jsEngine)
        auto *inst = Settings::self();
        ::QQmlEngine::setObjectOwnership(inst, ::QQmlEngine::CppOwnership);
        return inst;
    }
};

} // namespace KDownloadManager
