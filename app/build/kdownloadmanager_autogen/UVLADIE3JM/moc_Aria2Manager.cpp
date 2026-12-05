/****************************************************************************
** Meta object code from reading C++ file 'Aria2Manager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/Aria2Manager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Aria2Manager.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16KDownloadManager12Aria2ManagerE_t {};
} // unnamed namespace

template <> constexpr inline auto KDownloadManager::Aria2Manager::qt_create_metaobjectdata<qt_meta_tag_ZN16KDownloadManager12Aria2ManagerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "KDownloadManager::Aria2Manager",
        "QML.Element",
        "auto",
        "QML.Singleton",
        "true",
        "rpcConnectedChanged",
        "",
        "aria2ErrorChanged",
        "downloadStarted",
        "id",
        "downloadCompleted",
        "downloadFailed",
        "onSocketConnected",
        "onSocketDisconnected",
        "onSocketTextMessageReceived",
        "message",
        "onSocketError",
        "QAbstractSocket::SocketError",
        "error",
        "onProcessError",
        "QProcess::ProcessError",
        "onProcessFinished",
        "exitCode",
        "QProcess::ExitStatus",
        "exitStatus",
        "pollStatus",
        "setWindowVisible",
        "visible",
        "addDownloads",
        "urls",
        "dir",
        "filename",
        "pauseDownload",
        "resumeDownload",
        "cancelDownload",
        "retryDownload",
        "removeFromList",
        "deleteFileFromDisk",
        "pauseAll",
        "resumeAll",
        "pauseAllAndQuit",
        "clearCompleted",
        "openFile",
        "showInFolder",
        "copyUrl",
        "rpcConnected",
        "aria2Error"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'rpcConnectedChanged'
        QtMocHelpers::SignalData<void()>(5, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'aria2ErrorChanged'
        QtMocHelpers::SignalData<void()>(7, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'downloadStarted'
        QtMocHelpers::SignalData<void(qint64)>(8, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Signal 'downloadCompleted'
        QtMocHelpers::SignalData<void(qint64)>(10, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Signal 'downloadFailed'
        QtMocHelpers::SignalData<void(qint64)>(11, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Slot 'onSocketConnected'
        QtMocHelpers::SlotData<void()>(12, 6, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSocketDisconnected'
        QtMocHelpers::SlotData<void()>(13, 6, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSocketTextMessageReceived'
        QtMocHelpers::SlotData<void(const QString &)>(14, 6, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 15 },
        }}),
        // Slot 'onSocketError'
        QtMocHelpers::SlotData<void(QAbstractSocket::SocketError)>(16, 6, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 17, 18 },
        }}),
        // Slot 'onProcessError'
        QtMocHelpers::SlotData<void(QProcess::ProcessError)>(19, 6, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 20, 18 },
        }}),
        // Slot 'onProcessFinished'
        QtMocHelpers::SlotData<void(int, QProcess::ExitStatus)>(21, 6, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 22 }, { 0x80000000 | 23, 24 },
        }}),
        // Slot 'pollStatus'
        QtMocHelpers::SlotData<void()>(25, 6, QMC::AccessPrivate, QMetaType::Void),
        // Method 'setWindowVisible'
        QtMocHelpers::MethodData<void(bool)>(26, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 27 },
        }}),
        // Method 'addDownloads'
        QtMocHelpers::MethodData<void(const QStringList &, const QString &, const QString &)>(28, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QStringList, 29 }, { QMetaType::QString, 30 }, { QMetaType::QString, 31 },
        }}),
        // Method 'addDownloads'
        QtMocHelpers::MethodData<void(const QStringList &, const QString &)>(28, 6, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::QStringList, 29 }, { QMetaType::QString, 30 },
        }}),
        // Method 'pauseDownload'
        QtMocHelpers::MethodData<void(qint64)>(32, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'resumeDownload'
        QtMocHelpers::MethodData<void(qint64)>(33, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'cancelDownload'
        QtMocHelpers::MethodData<void(qint64)>(34, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'retryDownload'
        QtMocHelpers::MethodData<void(qint64)>(35, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'removeFromList'
        QtMocHelpers::MethodData<void(qint64)>(36, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'deleteFileFromDisk'
        QtMocHelpers::MethodData<void(qint64)>(37, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'pauseAll'
        QtMocHelpers::MethodData<void()>(38, 6, QMC::AccessPublic, QMetaType::Void),
        // Method 'resumeAll'
        QtMocHelpers::MethodData<void()>(39, 6, QMC::AccessPublic, QMetaType::Void),
        // Method 'pauseAllAndQuit'
        QtMocHelpers::MethodData<void()>(40, 6, QMC::AccessPublic, QMetaType::Void),
        // Method 'clearCompleted'
        QtMocHelpers::MethodData<void()>(41, 6, QMC::AccessPublic, QMetaType::Void),
        // Method 'openFile'
        QtMocHelpers::MethodData<void(qint64)>(42, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'showInFolder'
        QtMocHelpers::MethodData<void(qint64)>(43, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
        // Method 'copyUrl'
        QtMocHelpers::MethodData<void(qint64)>(44, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::LongLong, 9 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'rpcConnected'
        QtMocHelpers::PropertyData<bool>(45, QMetaType::Bool, QMC::DefaultPropertyFlags, 0),
        // property 'aria2Error'
        QtMocHelpers::PropertyData<QString>(46, QMetaType::QString, QMC::DefaultPropertyFlags, 1),
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
            {    3,    4 },
    });
    return QtMocHelpers::metaObjectData<Aria2Manager, void>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject KDownloadManager::Aria2Manager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager12Aria2ManagerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager12Aria2ManagerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16KDownloadManager12Aria2ManagerE_t>.metaTypes,
    nullptr
} };

void KDownloadManager::Aria2Manager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Aria2Manager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->rpcConnectedChanged(); break;
        case 1: _t->aria2ErrorChanged(); break;
        case 2: _t->downloadStarted((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 3: _t->downloadCompleted((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 4: _t->downloadFailed((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 5: _t->onSocketConnected(); break;
        case 6: _t->onSocketDisconnected(); break;
        case 7: _t->onSocketTextMessageReceived((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 8: _t->onSocketError((*reinterpret_cast<std::add_pointer_t<QAbstractSocket::SocketError>>(_a[1]))); break;
        case 9: _t->onProcessError((*reinterpret_cast<std::add_pointer_t<QProcess::ProcessError>>(_a[1]))); break;
        case 10: _t->onProcessFinished((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QProcess::ExitStatus>>(_a[2]))); break;
        case 11: _t->pollStatus(); break;
        case 12: _t->setWindowVisible((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 13: _t->addDownloads((*reinterpret_cast<std::add_pointer_t<QStringList>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 14: _t->addDownloads((*reinterpret_cast<std::add_pointer_t<QStringList>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 15: _t->pauseDownload((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 16: _t->resumeDownload((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 17: _t->cancelDownload((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 18: _t->retryDownload((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 19: _t->removeFromList((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 20: _t->deleteFileFromDisk((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 21: _t->pauseAll(); break;
        case 22: _t->resumeAll(); break;
        case 23: _t->pauseAllAndQuit(); break;
        case 24: _t->clearCompleted(); break;
        case 25: _t->openFile((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 26: _t->showInFolder((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        case 27: _t->copyUrl((*reinterpret_cast<std::add_pointer_t<qint64>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 8:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QAbstractSocket::SocketError >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Aria2Manager::*)()>(_a, &Aria2Manager::rpcConnectedChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Aria2Manager::*)()>(_a, &Aria2Manager::aria2ErrorChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Aria2Manager::*)(qint64 )>(_a, &Aria2Manager::downloadStarted, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Aria2Manager::*)(qint64 )>(_a, &Aria2Manager::downloadCompleted, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Aria2Manager::*)(qint64 )>(_a, &Aria2Manager::downloadFailed, 4))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->rpcConnected(); break;
        case 1: *reinterpret_cast<QString*>(_v) = _t->aria2Error(); break;
        default: break;
        }
    }
}

const QMetaObject *KDownloadManager::Aria2Manager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *KDownloadManager::Aria2Manager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16KDownloadManager12Aria2ManagerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int KDownloadManager::Aria2Manager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 28)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 28)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 28;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}

// SIGNAL 0
void KDownloadManager::Aria2Manager::rpcConnectedChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void KDownloadManager::Aria2Manager::aria2ErrorChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void KDownloadManager::Aria2Manager::downloadStarted(qint64 _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void KDownloadManager::Aria2Manager::downloadCompleted(qint64 _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void KDownloadManager::Aria2Manager::downloadFailed(qint64 _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}
QT_WARNING_POP
