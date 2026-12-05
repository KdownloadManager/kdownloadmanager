/****************************************************************************
** Generated QML type registration code
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <QtQml/qqml.h>
#include <QtQml/qqmlmoduleregistration.h>

#if __has_include(<Aria2Manager.h>)
#  include <Aria2Manager.h>
#endif
#if __has_include(<DownloadFilterModel.h>)
#  include <DownloadFilterModel.h>
#endif
#if __has_include(<DownloadModel.h>)
#  include <DownloadModel.h>
#endif
#if __has_include(<Formatter.h>)
#  include <Formatter.h>
#endif
#if __has_include(<TrayIcon.h>)
#  include <TrayIcon.h>
#endif
#if __has_include(<kdownloadmanager.h>)
#  include <kdownloadmanager.h>
#endif


#if !defined(QT_STATIC)
#define Q_QMLTYPE_EXPORT Q_DECL_EXPORT
#else
#define Q_QMLTYPE_EXPORT
#endif
Q_QMLTYPE_EXPORT void qml_register_types_io_github_kdownloadmanager()
{
    qmlRegisterModule("io.github.kdownloadmanager", 254, 0);
    QT_WARNING_PUSH QT_WARNING_DISABLE_DEPRECATED
    QMetaType::fromType<KConfigSkeleton *>().id();
    QMetaType::fromType<KCoreConfigSkeleton *>().id();
    qmlRegisterEnum<KCoreConfigSkeleton::DisambiguateConstructor>("KCoreConfigSkeleton::DisambiguateConstructor");
    qmlRegisterTypesAndRevisions<KDownloadManager::Aria2Manager>("io.github.kdownloadmanager", 254);
    qmlRegisterTypesAndRevisions<KDownloadManager::DownloadFilterModel>("io.github.kdownloadmanager", 254);
    qmlRegisterTypesAndRevisions<KDownloadManager::DownloadModel>("io.github.kdownloadmanager", 254);
    qmlRegisterEnum<KDownloadManager::DownloadModel::Roles>("KDownloadManager::DownloadModel::Roles");
    qmlRegisterTypesAndRevisions<KDownloadManager::Formatter>("io.github.kdownloadmanager", 254);
    qmlRegisterTypesAndRevisions<KDownloadManager::Settings>("io.github.kdownloadmanager", 254);
    qmlRegisterTypesAndRevisions<KDownloadManager::TrayIcon>("io.github.kdownloadmanager", 254);
    QMetaType::fromType<QAbstractItemModel *>().id();
    qmlRegisterEnum<QAbstractItemModel::LayoutChangeHint>("QAbstractItemModel::LayoutChangeHint");
    qmlRegisterEnum<QAbstractItemModel::CheckIndexOption>("QAbstractItemModel::CheckIndexOption");
    QMetaType::fromType<QAbstractListModel *>().id();
    QMetaType::fromType<QAbstractProxyModel *>().id();
    QMetaType::fromType<QSortFilterProxyModel *>().id();
    QT_WARNING_POP
    qmlRegisterModule("io.github.kdownloadmanager", 254, 254);
}

static const QQmlModuleRegistration iogithubkdownloadmanagerRegistration("io.github.kdownloadmanager", qml_register_types_io_github_kdownloadmanager);
