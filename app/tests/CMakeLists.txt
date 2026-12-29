# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

find_package(Qt6 6.10.0 REQUIRED COMPONENTS Test)

add_executable(tst_kdownloadmanager
    tst_kdownloadmanager.cpp
    ../src/Aria2Manager.cpp
    ../src/BrowserIntegration.cpp
    ../src/BrowserIntegration.h
    ../src/Aria2Manager.h
    ../src/Database.cpp
    ../src/Database.h
    ../src/DbusAdaptor.cpp
    ../src/DbusAdaptor.h
    ../src/DownloadFilterModel.cpp
    ../src/DownloadFilterModel.h
    ../src/DownloadItem.h
    ../src/DownloadModel.cpp
    ../src/DownloadModel.h
    ../src/Formatter.cpp
    ../src/Formatter.h
    ../src/NativeHost.cpp
    ../src/NativeHost.h
    ../src/SessionFile.cpp
    ../src/SessionFile.h
    ../src/TrayIcon.cpp
    ../src/TrayIcon.h
)

kconfig_target_kcfg_file(tst_kdownloadmanager
    FILE ${CMAKE_SOURCE_DIR}/data/kdownloadmanager.kcfg
    CLASS_NAME Settings
    NAME_SPACE KDownloadManager
    MUTATORS
    SINGLETON
    NOTIFIERS
    GENERATE_PROPERTIES
    GENERATE_MOC
    SOURCE_INCLUDE_FILES QStandardPaths
)

target_include_directories(tst_kdownloadmanager PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(tst_kdownloadmanager PRIVATE
    Qt6::Test
    Qt6::Core
    Qt6::DBus
    Qt6::Gui
    Qt6::Network
    Qt6::Qml
    Qt6::Sql
    Qt6::WebSockets
    Qt6::Widgets
    KF6::ConfigCore
    KF6::ConfigGui
    KF6::CoreAddons
    KF6::I18n
    KF6::KIOCore
    KF6::KIOGui
    KF6::KIOWidgets
    KF6::StatusNotifierItem
    KF6::WindowSystem
)

add_test(NAME tst_kdownloadmanager COMMAND tst_kdownloadmanager)
set_tests_properties(tst_kdownloadmanager PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")
