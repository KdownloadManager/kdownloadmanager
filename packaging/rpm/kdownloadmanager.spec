# SPDX-FileCopyrightText: 2026 KDownloadManager Contributors
# SPDX-License-Identifier: GPL-3.0-or-later

%global _vpath_srcdir app

Name:           kdownloadmanager
Version:        0.1.2
Release:        1%{?dist}
Summary:        Native download manager for KDE Plasma

License:        GPL-3.0-or-later
URL:            https://github.com/kdownloadmanager/kdownloadmanager
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  appstream
BuildRequires:  cmake >= 3.22
BuildRequires:  cmake-rpm-macros
BuildRequires:  desktop-file-utils
BuildRequires:  extra-cmake-modules >= 6.0.0
BuildRequires:  gcc-c++
BuildRequires:  kf6-kirigami-addons-devel
BuildRequires:  kf6-rpm-macros
BuildRequires:  ninja-build
BuildRequires:  cmake(KF6Config) >= 6.10.0
BuildRequires:  cmake(KF6CoreAddons) >= 6.10.0
BuildRequires:  cmake(KF6DBusAddons) >= 6.10.0
BuildRequires:  cmake(KF6I18n) >= 6.10.0
BuildRequires:  cmake(KF6KIO) >= 6.10.0
BuildRequires:  cmake(KF6Kirigami) >= 6.10.0
BuildRequires:  cmake(KF6Notifications) >= 6.10.0
BuildRequires:  cmake(KF6StatusNotifierItem) >= 6.10.0
BuildRequires:  cmake(KF6WindowSystem) >= 6.10.0
BuildRequires:  cmake(Qt6Core) >= 6.10.0
BuildRequires:  cmake(Qt6DBus) >= 6.10.0
BuildRequires:  cmake(Qt6Gui) >= 6.10.0
BuildRequires:  cmake(Qt6Network) >= 6.10.0
BuildRequires:  cmake(Qt6Qml) >= 6.10.0
BuildRequires:  cmake(Qt6Quick) >= 6.10.0
BuildRequires:  cmake(Qt6QuickControls2) >= 6.10.0
BuildRequires:  cmake(Qt6Sql) >= 6.10.0
BuildRequires:  cmake(Qt6Test) >= 6.10.0
BuildRequires:  cmake(Qt6WebSockets) >= 6.10.0
BuildRequires:  cmake(Qt6Widgets) >= 6.10.0

Requires:       aria2
Requires:       hicolor-icon-theme
Requires:       kf6-breeze-icons
Requires:       kf6-kirigami
Requires:       kf6-kirigami-addons
Requires:       kf6-qqc2-desktop-style
Requires:       mozilla-filesystem
Requires:       qt6-qtsvg

%description
KDownloadManager is a native download manager for KDE Plasma powered by aria2c,
featuring pause/resume support, persistent SQLite history, system tray
integration, Plasma notifications, and a Manifest V3 browser extension for
Firefox and Chromium-based browsers.

%prep
%autosetup -n %{name}-%{version}

%build
%cmake_kf6 -G Ninja -DBUILD_TESTING:BOOL=ON
%cmake_build

%install
%cmake_install

%check
desktop-file-validate %{buildroot}%{_kf6_datadir}/applications/io.github.kdownloadmanager.KDownloadManager.desktop
appstreamcli validate --no-net %{buildroot}%{_kf6_metainfodir}/io.github.kdownloadmanager.KDownloadManager.metainfo.xml
%ctest --output-on-failure

%files
%license LICENSE
%doc README.md
%{_kf6_bindir}/kdownloadmanager
%{_kf6_bindir}/kdownloadmanager-native-host
%{_kf6_datadir}/applications/io.github.kdownloadmanager.KDownloadManager.desktop
%{_kf6_datadir}/config.kcfg/kdownloadmanager.kcfg
%{_kf6_datadir}/dbus-1/services/io.github.kdownloadmanager.KDownloadManager.service
%{_kf6_datadir}/icons/hicolor/*/apps/io.github.kdownloadmanager.KDownloadManager.*
%{_kf6_datadir}/icons/hicolor/scalable/status/io.github.kdownloadmanager.KDownloadManager-symbolic.svg
%{_kf6_datadir}/knotifications6/kdownloadmanager.notifyrc
%{_kf6_metainfodir}/io.github.kdownloadmanager.KDownloadManager.metainfo.xml
%{_kf6_libdir}/mozilla/native-messaging-hosts/io.github.kdownloadmanager.host.json
%{_sysconfdir}/chromium/native-messaging-hosts/io.github.kdownloadmanager.host.json
%{_sysconfdir}/opt/chrome/native-messaging-hosts/io.github.kdownloadmanager.host.json
%{_sysconfdir}/opt/edge/native-messaging-hosts/io.github.kdownloadmanager.host.json

%changelog
* Mon Dec 28 2026 KDownloadManager Contributors <noreply@github.com> - 0.1.2-1
- Fix browser integration and startup on Ubuntu 26.04

* Sun Dec 13 2026 KDownloadManager Contributors <noreply@github.com> - 0.1.1-1
- Add expired-link detection and link refresh resume, plus Kirigami and shutdown fixes

* Sat Dec 05 2026 KDownloadManager Contributors <noreply@github.com> - 0.1.0-1
- Initial RPM package for Fedora KDE Plasma
