# Install script for directory: /home/alejandro/Personal/Proyectos/KDownloadManager/app

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "0")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/kdownloadmanager" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/kdownloadmanager")
    file(RPATH_CHECK
         FILE "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/kdownloadmanager"
         RPATH "")
  endif()
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE EXECUTABLE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/build/bin/kdownloadmanager")
  if(EXISTS "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/kdownloadmanager" AND
     NOT IS_SYMLINK "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/kdownloadmanager")
    if(CMAKE_INSTALL_DO_STRIP)
      execute_process(COMMAND "/usr/bin/strip" "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/bin/kdownloadmanager")
    endif()
  endif()
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/bin" TYPE PROGRAM FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/kdownloadmanager-native-host")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/dbus-1/services" TYPE FILE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/build/io.github.kdownloadmanager.KDownloadManager.service")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/lib64/mozilla/native-messaging-hosts" TYPE FILE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/build/io.github.kdownloadmanager.host.json")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/applications" TYPE FILE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/io.github.kdownloadmanager.KDownloadManager.desktop")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/metainfo" TYPE FILE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/io.github.kdownloadmanager.KDownloadManager.metainfo.xml")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/config.kcfg" TYPE FILE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/kdownloadmanager.kcfg")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/knotifications6" TYPE FILE FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/kdownloadmanager.notifyrc")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/16x16/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/16-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/22x22/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/22-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/24x24/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/24-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/32x32/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/32-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/48x48/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/48-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/64x64/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/64-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/128x128/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/128-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/256x256/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/256-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/512x512/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.png" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/512-apps-io.github.kdownloadmanager.KDownloadManager.png")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/scalable/apps" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager.svg" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/sc-apps-io.github.kdownloadmanager.KDownloadManager.svg")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/share/icons/hicolor/scalable/status" TYPE FILE RENAME "io.github.kdownloadmanager.KDownloadManager-symbolic.svg" FILES "/home/alejandro/Personal/Proyectos/KDownloadManager/app/data/icons/sc-status-io.github.kdownloadmanager.KDownloadManager-symbolic.svg")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "KDownloadManager" OR NOT CMAKE_INSTALL_COMPONENT)
  
    set(DESTDIR_VALUE "$ENV{DESTDIR}")
    if (NOT DESTDIR_VALUE)
        execute_process(COMMAND "/usr/bin/cmake" -E touch "/usr/share/icons/hicolor")
        set(HAVE_GTK_UPDATE_ICON_CACHE_EXEC /usr/bin/gtk-update-icon-cache)
        if (HAVE_GTK_UPDATE_ICON_CACHE_EXEC)
            execute_process(COMMAND /usr/bin/gtk-update-icon-cache -q -t -i . WORKING_DIRECTORY "/usr/share/icons/hicolor")
        endif ()
    endif (NOT DESTDIR_VALUE)
    
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  # Include the install script for the subdirectory.
  include("/home/alejandro/Personal/Proyectos/KDownloadManager/app/build/tests/cmake_install.cmake")
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/alejandro/Personal/Proyectos/KDownloadManager/app/build/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
if(CMAKE_INSTALL_COMPONENT)
  if(CMAKE_INSTALL_COMPONENT MATCHES "^[a-zA-Z0-9_.+-]+$")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INSTALL_COMPONENT}.txt")
  else()
    string(MD5 CMAKE_INST_COMP_HASH "${CMAKE_INSTALL_COMPONENT}")
    set(CMAKE_INSTALL_MANIFEST "install_manifest_${CMAKE_INST_COMP_HASH}.txt")
    unset(CMAKE_INST_COMP_HASH)
  endif()
else()
  set(CMAKE_INSTALL_MANIFEST "install_manifest.txt")
endif()

if(NOT CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/alejandro/Personal/Proyectos/KDownloadManager/app/build/${CMAKE_INSTALL_MANIFEST}"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
