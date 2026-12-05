/****************************************************************************
** Meta object code from reading C++ file 'DownloadModel.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/DownloadModel.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'DownloadModel.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN16KDownloadManager13DownloadModelE_t {};
} // unnamed namespace

template <> constexpr inline auto KDownloadManager::DownloadModel::qt_create_metaobjectdata<qt_meta_tag_ZN16KDownloadManager13DownloadModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "KDownloadManager::DownloadModel",
        "QML.Element",
        "auto",
        "QML.Singleton",
        "true",
        "countsChanged",
        "",
        "get",
        "QVariantMap",
        "row",
        "defaultDownloadDir",
        "clipboardHttpUrls",
        "localFileFromUrl",
        "QUrl",
        "url",
        "totalCount",
        "activeCount",
        "queuedCount",
        "pausedCount",
        "completedCount",
        "errorCount",
        "totalSpeed",
        "Roles",
        "IdRole",
        "GidRole",
        "UrlRole",
        "FilenameRole",
        "DirRole",
        "TotalBytesRole",
        "CompletedBytesRole",
        "SpeedRole",
        "StatusRole",
        "ErrorMessageRole",
        "ProgressRole",
        "EtaSecondsRole",
        "IconNameRole"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'countsChanged'
        QtMocHelpers::SignalData<void()>(5, 6, QMC::AccessPublic, QMetaType::Void),
        // Method 'get'
        QtMocHelpers::MethodData<QVariantMap(int) const>(7, 6, QMC::AccessPublic, 0x80000000 | 8, {{
            { QMetaType::Int, 9 },
        }}),
        // Method 'defaultDownloadDir'
        QtMocHelpers::MethodData<QString() const>(10, 6, QMC::AccessPublic, QMetaType::QString),
        // Method 'clipboardHttpUrls'
        QtMocHelpers::MethodData<QString() const>(11, 6, QMC::AccessPublic, QMetaType::QString),
        // Method 'localFileFromUrl'
        QtMocHelpers::MethodData<QString(const QUrl &) const>(12, 6, QMC::AccessPublic, QMetaType::QString, {{
            { 0x80000000 | 13, 14 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'totalCount'
        QtMocHelpers::PropertyData<int>(15, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'activeCount'
        QtMocHelpers::PropertyData<int>(16, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'queuedCount'
        QtMocHelpers::PropertyData<int>(17, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'pausedCount'
        QtMocHelpers::PropertyData<int>(18, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'completedCount'
        QtMocHelpers::PropertyData<int>(19, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'errorCount'
        QtMocHelpers::PropertyData<int>(20, QMetaType::Int, QMC::DefaultPropertyFlags, 0),
        // property 'totalSpeed'
        QtMocHelpers::PropertyData<qint64>(21, QMetaType::LongLong, QMC::DefaultPropertyFlags, 0),
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'Roles'
        QtMocHelpers::EnumData<enum Roles>(22, 22, QMC::EnumFlags{}).add({
            {   23, Roles::IdRole },
            {   24, Roles::GidRole },
            {   25, Roles::UrlRole },
            {   26, Roles::FilenameRole },
            {   27, Roles::DirRole },
            {   28, Roles::TotalBytesRole },
            {   29, Roles::CompletedBytesRole },
            {   30, Roles::SpeedRole },
            {   31, Roles::StatusRole },
            {   32, Roles::ErrorMessageRole },
            {   33, Roles::ProgressRole },
            {   34, Roles::EtaSecondsRole },
            {   35, Roles::IconNameRole },
        }),
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
            {    3,    4 },
    });
    return QtMocHelpers::metaObjectData<DownloadModel, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject KDownloadManager::DownloadModel::staticMetaObject = { {
    QMetaObject::SuperData::link<QAbstractListModel::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager13DownloadModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager13DownloadModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16KDownloadManager13DownloadModelE_t>.metaTypes,
    nullptr
} };

void KDownloadManager::DownloadModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<DownloadModel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->countsChanged(); break;
        case 1: { QVariantMap _r = _t->get((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QVariantMap*>(_a[0]) = std::move(_r); }  break;
        case 2: { QString _r = _t->defaultDownloadDir();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 3: { QString _r = _t->clipboardHttpUrls();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 4: { QString _r = _t->localFileFromUrl((*reinterpret_cast<std::add_pointer_t<QUrl>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (DownloadModel::*)()>(_a, &DownloadModel::countsChanged, 0))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<int*>(_v) = _t->totalCount(); break;
        case 1: *reinterpret_cast<int*>(_v) = _t->activeCount(); break;
        case 2: *reinterpret_cast<int*>(_v) = _t->queuedCount(); break;
        case 3: *reinterpret_cast<int*>(_v) = _t->pausedCount(); break;
        case 4: *reinterpret_cast<int*>(_v) = _t->completedCount(); break;
        case 5: *reinterpret_cast<int*>(_v) = _t->errorCount(); break;
        case 6: *reinterpret_cast<qint64*>(_v) = _t->totalSpeed(); break;
        default: break;
        }
    }
}

const QMetaObject *KDownloadManager::DownloadModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *KDownloadManager::DownloadModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager13DownloadModelE_t>.strings))
        return static_cast<void*>(this);
    return QAbstractListModel::qt_metacast(_clname);
}

int KDownloadManager::DownloadModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QAbstractListModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void KDownloadManager::DownloadModel::countsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
