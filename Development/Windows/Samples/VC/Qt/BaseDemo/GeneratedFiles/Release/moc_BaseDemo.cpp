/****************************************************************************
** Meta object code from reading C++ file 'BaseDemo.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../BaseDemo.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'BaseDemo.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_BaseDemo_t {
    QByteArrayData data[13];
    char stringdata0[316];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_BaseDemo_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_BaseDemo_t qt_meta_stringdata_BaseDemo = {
    {
QT_MOC_LITERAL(0, 0, 8), // "BaseDemo"
QT_MOC_LITERAL(1, 9, 28), // "on_pushButton_Search_clicked"
QT_MOC_LITERAL(2, 38, 0), // ""
QT_MOC_LITERAL(3, 39, 26), // "on_pushButton_Open_clicked"
QT_MOC_LITERAL(4, 66, 27), // "on_pushButton_Close_clicked"
QT_MOC_LITERAL(5, 94, 35), // "on_pushButton_StartGrabbing_c..."
QT_MOC_LITERAL(6, 130, 34), // "on_pushButton_StopGrabbing_cl..."
QT_MOC_LITERAL(7, 165, 35), // "on_pushButton_GetParameters_c..."
QT_MOC_LITERAL(8, 201, 35), // "on_pushButton_SetParameters_c..."
QT_MOC_LITERAL(9, 237, 13), // "on_displayImg"
QT_MOC_LITERAL(10, 251, 3), // "img"
QT_MOC_LITERAL(11, 255, 29), // "on_pushButton_SaveImg_clicked"
QT_MOC_LITERAL(12, 285, 30) // "on_pushButton_IPConfig_clicked"

    },
    "BaseDemo\0on_pushButton_Search_clicked\0"
    "\0on_pushButton_Open_clicked\0"
    "on_pushButton_Close_clicked\0"
    "on_pushButton_StartGrabbing_clicked\0"
    "on_pushButton_StopGrabbing_clicked\0"
    "on_pushButton_GetParameters_clicked\0"
    "on_pushButton_SetParameters_clicked\0"
    "on_displayImg\0img\0on_pushButton_SaveImg_clicked\0"
    "on_pushButton_IPConfig_clicked"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_BaseDemo[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   64,    2, 0x08 /* Private */,
       3,    0,   65,    2, 0x08 /* Private */,
       4,    0,   66,    2, 0x08 /* Private */,
       5,    0,   67,    2, 0x08 /* Private */,
       6,    0,   68,    2, 0x08 /* Private */,
       7,    0,   69,    2, 0x08 /* Private */,
       8,    0,   70,    2, 0x08 /* Private */,
       9,    1,   71,    2, 0x08 /* Private */,
      11,    0,   74,    2, 0x08 /* Private */,
      12,    0,   75,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QImage,   10,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void BaseDemo::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        BaseDemo *_t = static_cast<BaseDemo *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_pushButton_Search_clicked(); break;
        case 1: _t->on_pushButton_Open_clicked(); break;
        case 2: _t->on_pushButton_Close_clicked(); break;
        case 3: _t->on_pushButton_StartGrabbing_clicked(); break;
        case 4: _t->on_pushButton_StopGrabbing_clicked(); break;
        case 5: _t->on_pushButton_GetParameters_clicked(); break;
        case 6: _t->on_pushButton_SetParameters_clicked(); break;
        case 7: _t->on_displayImg((*reinterpret_cast< QImage(*)>(_a[1]))); break;
        case 8: _t->on_pushButton_SaveImg_clicked(); break;
        case 9: _t->on_pushButton_IPConfig_clicked(); break;
        default: ;
        }
    }
}

const QMetaObject BaseDemo::staticMetaObject = {
    { &QMainWindow::staticMetaObject, qt_meta_stringdata_BaseDemo.data,
      qt_meta_data_BaseDemo,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *BaseDemo::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BaseDemo::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_BaseDemo.stringdata0))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "IDCallback"))
        return static_cast< IDCallback*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int BaseDemo::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
