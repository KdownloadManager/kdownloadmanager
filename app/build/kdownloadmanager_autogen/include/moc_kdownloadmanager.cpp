/****************************************************************************
** Meta object code from reading C++ file 'kdownloadmanager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../kdownloadmanager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'kdownloadmanager.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16KDownloadManager8SettingsE_t {};
} // unnamed namespace

template <> constexpr inline auto KDownloadManager::Settings::qt_create_metaobjectdata<qt_meta_tag_ZN16KDownloadManager8SettingsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "KDownloadManager::Settings",
        "QML.Element",
        "auto",
        "QML.Singleton",
        "true",
        "downloadDirChanged",
        "",
        "closeToTrayChanged",
        "startMinimizedChanged",
        "maxConcurrentChanged",
        "connectionsPerServerChanged",
        "speedLimitKiBpsChanged",
        "notifyOnFinishChanged",
        "notifyOnErrorChanged",
        "downloadDir",
        "isDownloadDirImmutable",
        "closeToTray",
        "isCloseToTrayImmutable",
        "startMinimized",
        "isStartMinimizedImmutable",
        "maxConcurrent",
        "isMaxConcurrentImmutable",
        "connectionsPerServer",
        "isConnectionsPerServerImmutable",
        "speedLimitKiBps",
        "isSpeedLimitKiBpsImmutable",
        "notifyOnFinish",
        "isNotifyOnFinishImmutable",
        "notifyOnError",
        "isNotifyOnErrorImmutable"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'downloadDirChanged'
        QtMocHelpers::SignalData<void()>(5, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'closeToTrayChanged'
        QtMocHelpers::SignalData<void()>(7, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'startMinimizedChanged'
        QtMocHelpers::SignalData<void()>(8, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'maxConcurrentChanged'
        QtMocHelpers::SignalData<void()>(9, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'connectionsPerServerChanged'
        QtMocHelpers::SignalData<void()>(10, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'speedLimitKiBpsChanged'
        QtMocHelpers::SignalData<void()>(11, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'notifyOnFinishChanged'
        QtMocHelpers::SignalData<void()>(12, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'notifyOnErrorChanged'
        QtMocHelpers::SignalData<void()>(13, 6, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'downloadDir'
        QtMocHelpers::PropertyData<QString>(14, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'isDownloadDirImmutable'
        QtMocHelpers::PropertyData<bool>(15, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'closeToTray'
        QtMocHelpers::PropertyData<bool>(16, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'isCloseToTrayImmutable'
        QtMocHelpers::PropertyData<bool>(17, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'startMinimized'
        QtMocHelpers::PropertyData<bool>(18, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'isStartMinimizedImmutable'
        QtMocHelpers::PropertyData<bool>(19, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'maxConcurrent'
        QtMocHelpers::PropertyData<int>(20, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 3),
        // property 'isMaxConcurrentImmutable'
        QtMocHelpers::PropertyData<bool>(21, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'connectionsPerServer'
        QtMocHelpers::PropertyData<int>(22, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 4),
        // property 'isConnectionsPerServerImmutable'
        QtMocHelpers::PropertyData<bool>(23, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'speedLimitKiBps'
        QtMocHelpers::PropertyData<int>(24, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 5),
        // property 'isSpeedLimitKiBpsImmutable'
        QtMocHelpers::PropertyData<bool>(25, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'notifyOnFinish'
        QtMocHelpers::PropertyData<bool>(26, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 6),
        // property 'isNotifyOnFinishImmutable'
        QtMocHelpers::PropertyData<bool>(27, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'notifyOnError'
        QtMocHelpers::PropertyData<bool>(28, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 7),
        // property 'isNotifyOnErrorImmutable'
        QtMocHelpers::PropertyData<bool>(29, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
            {    3,    4 },
    });
    return QtMocHelpers::metaObjectData<Settings, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject KDownloadManager::Settings::staticMetaObject = { {
    QMetaObject::SuperData::link<KConfigSkeleton::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager8SettingsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager8SettingsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16KDownloadManager8SettingsE_t>.metaTypes,
    nullptr
} };

void KDownloadManager::Settings::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Settings *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->downloadDirChanged(); break;
        case 1: _t->closeToTrayChanged(); break;
        case 2: _t->startMinimizedChanged(); break;
        case 3: _t->maxConcurrentChanged(); break;
        case 4: _t->connectionsPerServerChanged(); break;
        case 5: _t->speedLimitKiBpsChanged(); break;
        case 6: _t->notifyOnFinishChanged(); break;
        case 7: _t->notifyOnErrorChanged(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::downloadDirChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::closeToTrayChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::startMinimizedChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::maxConcurrentChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::connectionsPerServerChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::speedLimitKiBpsChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::notifyOnFinishChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (Settings::*)()>(_a, &Settings::notifyOnErrorChanged, 7))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<QString*>(_v) = _t->downloadDir(); break;
        case 1: *reinterpret_cast<bool*>(_v) = _t->isDownloadDirImmutable(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->closeToTray(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->isCloseToTrayImmutable(); break;
        case 4: *reinterpret_cast<bool*>(_v) = _t->startMinimized(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->isStartMinimizedImmutable(); break;
        case 6: *reinterpret_cast<int*>(_v) = _t->maxConcurrent(); break;
        case 7: *reinterpret_cast<bool*>(_v) = _t->isMaxConcurrentImmutable(); break;
        case 8: *reinterpret_cast<int*>(_v) = _t->connectionsPerServer(); break;
        case 9: *reinterpret_cast<bool*>(_v) = _t->isConnectionsPerServerImmutable(); break;
        case 10: *reinterpret_cast<int*>(_v) = _t->speedLimitKiBps(); break;
        case 11: *reinterpret_cast<bool*>(_v) = _t->isSpeedLimitKiBpsImmutable(); break;
        case 12: *reinterpret_cast<bool*>(_v) = _t->notifyOnFinish(); break;
        case 13: *reinterpret_cast<bool*>(_v) = _t->isNotifyOnFinishImmutable(); break;
        case 14: *reinterpret_cast<bool*>(_v) = _t->notifyOnError(); break;
        case 15: *reinterpret_cast<bool*>(_v) = _t->isNotifyOnErrorImmutable(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setDownloadDir(*reinterpret_cast<QString*>(_v)); break;
        case 2: _t->setCloseToTray(*reinterpret_cast<bool*>(_v)); break;
        case 4: _t->setStartMinimized(*reinterpret_cast<bool*>(_v)); break;
        case 6: _t->setMaxConcurrent(*reinterpret_cast<int*>(_v)); break;
        case 8: _t->setConnectionsPerServer(*reinterpret_cast<int*>(_v)); break;
        case 10: _t->setSpeedLimitKiBps(*reinterpret_cast<int*>(_v)); break;
        case 12: _t->setNotifyOnFinish(*reinterpret_cast<bool*>(_v)); break;
        case 14: _t->setNotifyOnError(*reinterpret_cast<bool*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *KDownloadManager::Settings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *KDownloadManager::Settings::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager8SettingsE_t>.strings))
        return static_cast<void*>(this);
    return KConfigSkeleton::qt_metacast(_clname);
}

int KDownloadManager::Settings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = KConfigSkeleton::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    return _id;
}

// SIGNAL 0
void KDownloadManager::Settings::downloadDirChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void KDownloadManager::Settings::closeToTrayChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void KDownloadManager::Settings::startMinimizedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void KDownloadManager::Settings::maxConcurrentChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void KDownloadManager::Settings::connectionsPerServerChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void KDownloadManager::Settings::speedLimitKiBpsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void KDownloadManager::Settings::notifyOnFinishChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void KDownloadManager::Settings::notifyOnErrorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}
QT_WARNING_POP
