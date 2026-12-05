# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.22)

project(KDownloadManager VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(ECM 6.0.0 REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

include(KDEInstallDirs)
include(KDECMakeSettings)
include(KDECompilerSettings NO_POLICY_SCOPE)
include(ECMQmlModule)
include(ECMFindQmlModule)

find_package(Qt6 6.10.0 REQUIRED COMPONENTS
    Core
    Gui
    Network
    Qml
    Quick
    QuickControls2
    WebSockets
    Widgets
)

find_package(KF6 6.10.0 REQUIRED COMPONENTS
    CoreAddons
    I18n
    DBusAddons
    KIO
    Kirigami
    WindowSystem
)

ecm_find_qmlmodule(QtQuick.Dialogs REQUIRED)
ecm_find_qmlmodule(org.kde.ki18n REQUIRED)
ecm_find_qmlmodule(org.kde.kirigami REQUIRED)
ecm_find_qmlmodule(org.kde.kirigamiaddons.formcard REQUIRED)

qt_policy(SET QTP0001 NEW)

add_executable(kdownloadmanager
    src/main.cpp
    src/Aria2Manager.cpp
    src/Aria2Manager.h
    src/DownloadItem.h
    src/DownloadModel.cpp
    src/DownloadModel.h
    src/Formatter.cpp
    src/Formatter.h
)

ecm_add_qml_module(kdownloadmanager
    URI "io.github.kdownloadmanager"
    QT_NO_PLUGIN
)

ecm_target_qml_sources(kdownloadmanager SOURCES
    qml/Main.qml
    qml/DownloadsPage.qml
    qml/DownloadDelegate.qml
    qml/AddDownloadDialog.qml
)

target_include_directories(kdownloadmanager PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(kdownloadmanager PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Network
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::WebSockets
    Qt6::Widgets
    KF6::CoreAddons
    KF6::I18n
    KF6::I18nQml
    KF6::DBusAddons
    KF6::KIOCore
    KF6::KIOGui
    KF6::KIOWidgets
    KF6::Kirigami
    KF6::WindowSystem
)

install(TARGETS kdownloadmanager ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
