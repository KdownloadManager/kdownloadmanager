# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

cmake_minimum_required(VERSION 3.22)

project(KDownloadManager VERSION 0.1.3 LANGUAGES CXX)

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
include(ECMInstallIcons)

find_package(Qt6 6.10.0 REQUIRED COMPONENTS
    Core
    DBus
    Gui
    Network
    Qml
    Quick
    QuickControls2
    Sql
    WebSockets
    Widgets
)

find_package(KF6 6.10.0 REQUIRED COMPONENTS
    Config
    CoreAddons
    I18n
    DBusAddons
    KIO
    Kirigami
    Notifications
    StatusNotifierItem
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
    src/BrowserIntegration.cpp
    src/BrowserIntegration.h
    src/Aria2Manager.h
    src/Database.cpp
    src/Database.h
    src/DbusAdaptor.cpp
    src/DbusAdaptor.h
    src/DownloadFilterModel.cpp
    src/DownloadFilterModel.h
    src/DownloadItem.h
    src/DownloadModel.cpp
    src/DownloadModel.h
    src/Formatter.cpp
    src/Formatter.h
    src/NativeHost.cpp
    src/NativeHost.h
    src/SessionFile.cpp
    src/SessionFile.h
    src/Notifier.cpp
    src/Notifier.h
    src/SettingsQml.h
    src/TrayIcon.cpp
    src/TrayIcon.h
    src/Updater.cpp
    src/Updater.h
)

kconfig_target_kcfg_file(kdownloadmanager
    FILE ${CMAKE_CURRENT_SOURCE_DIR}/data/kdownloadmanager.kcfg
    CLASS_NAME Settings
    NAME_SPACE KDownloadManager
    MUTATORS
    SINGLETON
    NOTIFIERS
    GENERATE_PROPERTIES
    GENERATE_MOC
    SOURCE_INCLUDE_FILES QStandardPaths
)

qt_add_resources(kdownloadmanager "kdownloadmanager_resources"
    PREFIX "/kdownloadmanager"
    BASE "data"
    FILES
        data/kdownloadmanager.notifyrc
        data/author-avatar.png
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
    qml/UpdateLinkDialog.qml
    qml/SettingsPage.qml
    qml/AboutPage.qml
)

target_include_directories(kdownloadmanager PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(kdownloadmanager PRIVATE
    Qt6::Core
    Qt6::DBus
    Qt6::Gui
    Qt6::Network
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Sql
    Qt6::WebSockets
    Qt6::Widgets
    KF6::ConfigCore
    KF6::ConfigGui
    KF6::CoreAddons
    KF6::I18n
    KF6::I18nQml
    KF6::DBusAddons
    KF6::KIOCore
    KF6::KIOGui
    KF6::KIOWidgets
    KF6::Kirigami
    KF6::Notifications
    KF6::StatusNotifierItem
    KF6::WindowSystem
)

configure_file(
    data/io.github.kdownloadmanager.KDownloadManager.service.in
    ${CMAKE_CURRENT_BINARY_DIR}/io.github.kdownloadmanager.KDownloadManager.service
    @ONLY
)

configure_file(
    data/io.github.kdownloadmanager.host.firefox.json.in
    ${CMAKE_CURRENT_BINARY_DIR}/io.github.kdownloadmanager.host.json
    @ONLY
)

install(TARGETS kdownloadmanager ${KDE_INSTALL_TARGETS_DEFAULT_ARGS})
install(PROGRAMS data/kdownloadmanager-native-host DESTINATION ${KDE_INSTALL_BINDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/io.github.kdownloadmanager.KDownloadManager.service DESTINATION ${KDE_INSTALL_DBUSSERVICEDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/io.github.kdownloadmanager.host.json DESTINATION ${KDE_INSTALL_LIBDIR}/mozilla/native-messaging-hosts)
install(FILES data/io.github.kdownloadmanager.KDownloadManager.desktop DESTINATION ${KDE_INSTALL_APPDIR})
install(FILES data/io.github.kdownloadmanager.KDownloadManager.metainfo.xml DESTINATION ${KDE_INSTALL_METAINFODIR})
install(FILES data/kdownloadmanager.kcfg DESTINATION ${KDE_INSTALL_KCFGDIR})
install(FILES data/kdownloadmanager.notifyrc DESTINATION ${KDE_INSTALL_KNOTIFYRCDIR})

ecm_install_icons(ICONS
    data/icons/16-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/22-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/24-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/32-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/48-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/64-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/128-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/256-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/512-apps-io.github.kdownloadmanager.KDownloadManager.png
    data/icons/sc-apps-io.github.kdownloadmanager.KDownloadManager.svg
    data/icons/sc-status-io.github.kdownloadmanager.KDownloadManager-symbolic.svg
    DESTINATION ${KDE_INSTALL_ICONDIR}
    THEME hicolor
)

# Chrome/Chromium/Edge solo leen manifiestos del sistema desde /etc.
if(CMAKE_INSTALL_PREFIX STREQUAL "/usr")
    configure_file(
        data/io.github.kdownloadmanager.host.chromium.json.in
        ${CMAKE_CURRENT_BINARY_DIR}/chromium/io.github.kdownloadmanager.host.json
        @ONLY
    )
    foreach(host_dir /etc/chromium /etc/opt/chrome /etc/opt/edge)
        install(FILES ${CMAKE_CURRENT_BINARY_DIR}/chromium/io.github.kdownloadmanager.host.json
                DESTINATION ${host_dir}/native-messaging-hosts)
    endforeach()
endif()

enable_testing()
add_subdirectory(tests)
