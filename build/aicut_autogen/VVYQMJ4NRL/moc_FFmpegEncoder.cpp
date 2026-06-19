/****************************************************************************
** Meta object code from reading C++ file 'FFmpegEncoder.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/export/FFmpegEncoder.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FFmpegEncoder.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.1. It"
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
struct qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t {};
} // unnamed namespace

template <> constexpr inline auto aicut::exporter::FFmpegEncoder::qt_create_metaobjectdata<qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "aicut::exporter::FFmpegEncoder",
        "startExport",
        "aicut::exporter::ExportJob*",
        "",
        "outputPath",
        "width",
        "height",
        "fps",
        "cancelExport",
        "job"
    };

    QtMocHelpers::UintData qt_methods {
        // Method 'startExport'
        QtMocHelpers::MethodData<aicut::exporter::ExportJob *(const QString &, int, int, int)>(1, 3, QMC::AccessPublic, 0x80000000 | 2, {{
            { QMetaType::QString, 4 }, { QMetaType::Int, 5 }, { QMetaType::Int, 6 }, { QMetaType::Int, 7 },
        }}),
        // Method 'cancelExport'
        QtMocHelpers::MethodData<void(aicut::exporter::ExportJob *)>(8, 3, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 2, 9 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<FFmpegEncoder, qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject aicut::exporter::FFmpegEncoder::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t>.metaTypes,
    nullptr
} };

void aicut::exporter::FFmpegEncoder::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<FFmpegEncoder *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { aicut::exporter::ExportJob* _r = _t->startExport((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[4])));
            if (_a[0]) *reinterpret_cast<aicut::exporter::ExportJob**>(_a[0]) = std::move(_r); }  break;
        case 1: _t->cancelExport((*reinterpret_cast<std::add_pointer_t<aicut::exporter::ExportJob*>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< aicut::exporter::ExportJob* >(); break;
            }
            break;
        }
    }
}

const QMetaObject *aicut::exporter::FFmpegEncoder::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *aicut::exporter::FFmpegEncoder::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN5aicut8exporter13FFmpegEncoderE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int aicut::exporter::FFmpegEncoder::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    return _id;
}
QT_WARNING_POP
