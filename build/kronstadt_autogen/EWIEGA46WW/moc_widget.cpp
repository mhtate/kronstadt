/****************************************************************************
** Meta object code from reading C++ file 'widget.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.17)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../../widget.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'widget.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.17. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Kronstadt__Visual__Widget_t {
    QByteArrayData data[16];
    char stringdata0[176];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Kronstadt__Visual__Widget_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Kronstadt__Visual__Widget_t qt_meta_stringdata_Kronstadt__Visual__Widget = {
    {
QT_MOC_LITERAL(0, 0, 25), // "Kronstadt::Visual::Widget"
QT_MOC_LITERAL(1, 26, 11), // "visibleShip"
QT_MOC_LITERAL(2, 38, 11), // "visibleSize"
QT_MOC_LITERAL(3, 50, 17), // "visibleSpectators"
QT_MOC_LITERAL(4, 68, 16), // "visibleWaterLine"
QT_MOC_LITERAL(5, 85, 12), // "visibleScale"
QT_MOC_LITERAL(6, 98, 11), // "WidgetScale"
QT_MOC_LITERAL(7, 110, 9), // "mainColor"
QT_MOC_LITERAL(8, 120, 11), // "WidgetColor"
QT_MOC_LITERAL(9, 132, 4), // "Half"
QT_MOC_LITERAL(10, 137, 6), // "Normal"
QT_MOC_LITERAL(11, 144, 6), // "Double"
QT_MOC_LITERAL(12, 151, 5), // "Forth"
QT_MOC_LITERAL(13, 157, 6), // "Eighth"
QT_MOC_LITERAL(14, 164, 5), // "White"
QT_MOC_LITERAL(15, 170, 5) // "Black"

    },
    "Kronstadt::Visual::Widget\0visibleShip\0"
    "visibleSize\0visibleSpectators\0"
    "visibleWaterLine\0visibleScale\0WidgetScale\0"
    "mainColor\0WidgetColor\0Half\0Normal\0"
    "Double\0Forth\0Eighth\0White\0Black"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Kronstadt__Visual__Widget[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       0,    0, // methods
       6,   14, // properties
       2,   32, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // properties: name, type, flags
       1, QMetaType::Bool, 0x00095003,
       2, QMetaType::Bool, 0x00095003,
       3, QMetaType::Bool, 0x00095003,
       4, QMetaType::Bool, 0x00095003,
       5, 0x80000000 | 6, 0x0009500a,
       7, 0x80000000 | 8, 0x0009500a,

 // enums: name, alias, flags, count, data
       6,    6, 0x2,    5,   42,
       8,    8, 0x2,    2,   52,

 // enum data: key, value
       9, uint(Kronstadt::Visual::Widget::WidgetScale::Half),
      10, uint(Kronstadt::Visual::Widget::WidgetScale::Normal),
      11, uint(Kronstadt::Visual::Widget::WidgetScale::Double),
      12, uint(Kronstadt::Visual::Widget::WidgetScale::Forth),
      13, uint(Kronstadt::Visual::Widget::WidgetScale::Eighth),
      14, uint(Kronstadt::Visual::Widget::WidgetColor::White),
      15, uint(Kronstadt::Visual::Widget::WidgetColor::Black),

       0        // eod
};

void Kronstadt::Visual::Widget::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{

#ifndef QT_NO_PROPERTIES
    if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<Widget *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< bool*>(_v) = _t->_visibleShip; break;
        case 1: *reinterpret_cast< bool*>(_v) = _t->_visibleSize; break;
        case 2: *reinterpret_cast< bool*>(_v) = _t->_visibleSpectators; break;
        case 3: *reinterpret_cast< bool*>(_v) = _t->_visibleWaterLine; break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<Widget *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0:
            if (_t->_visibleShip != *reinterpret_cast< bool*>(_v)) {
                _t->_visibleShip = *reinterpret_cast< bool*>(_v);
            }
            break;
        case 1:
            if (_t->_visibleSize != *reinterpret_cast< bool*>(_v)) {
                _t->_visibleSize = *reinterpret_cast< bool*>(_v);
            }
            break;
        case 2:
            if (_t->_visibleSpectators != *reinterpret_cast< bool*>(_v)) {
                _t->_visibleSpectators = *reinterpret_cast< bool*>(_v);
            }
            break;
        case 3:
            if (_t->_visibleWaterLine != *reinterpret_cast< bool*>(_v)) {
                _t->_visibleWaterLine = *reinterpret_cast< bool*>(_v);
            }
            break;
        case 4: _t->setScale(*reinterpret_cast< WidgetScale*>(_v)); break;
        case 5: _t->setColor(*reinterpret_cast< WidgetColor*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
    (void)_o;
    (void)_id;
    (void)_c;
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject Kronstadt::Visual::Widget::staticMetaObject = { {
    QMetaObject::SuperData::link<QQuickPaintedItem::staticMetaObject>(),
    qt_meta_stringdata_Kronstadt__Visual__Widget.data,
    qt_meta_data_Kronstadt__Visual__Widget,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *Kronstadt::Visual::Widget::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Kronstadt::Visual::Widget::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Kronstadt__Visual__Widget.stringdata0))
        return static_cast<void*>(this);
    return QQuickPaintedItem::qt_metacast(_clname);
}

int Kronstadt::Visual::Widget::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QQuickPaintedItem::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    
#ifndef QT_NO_PROPERTIES
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 6;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 6;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
