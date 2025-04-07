/****************************************************************************
** Meta object code from reading C++ file 'secondwindow.h'
**
<<<<<<< HEAD
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.11.3)
=======
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.8)
>>>>>>> main
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

<<<<<<< HEAD
=======
#include <memory>
>>>>>>> main
#include "secondwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'secondwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
<<<<<<< HEAD
#error "This file was generated using the moc from 5.11.3. It"
=======
#error "This file was generated using the moc from 5.15.8. It"
>>>>>>> main
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_SecondWindow_t {
<<<<<<< HEAD
    QByteArrayData data[9];
    char stringdata0[149];
=======
    QByteArrayData data[3];
    char stringdata0[36];
>>>>>>> main
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_SecondWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_SecondWindow_t qt_meta_stringdata_SecondWindow = {
    {
QT_MOC_LITERAL(0, 0, 12), // "SecondWindow"
QT_MOC_LITERAL(1, 13, 21), // "on_pushButton_clicked"
<<<<<<< HEAD
QT_MOC_LITERAL(2, 35, 0), // ""
QT_MOC_LITERAL(3, 36, 22), // "onApproveAndRunClicked"
QT_MOC_LITERAL(4, 59, 15), // "onEndRunClicked"
QT_MOC_LITERAL(5, 75, 21), // "onCheckNetworkClicked"
QT_MOC_LITERAL(6, 97, 14), // "onMergeClicked"
QT_MOC_LITERAL(7, 112, 15), // "onUploadClicked"
QT_MOC_LITERAL(8, 128, 20) // "onDriveUploadClicked"

    },
    "SecondWindow\0on_pushButton_clicked\0\0"
    "onApproveAndRunClicked\0onEndRunClicked\0"
    "onCheckNetworkClicked\0onMergeClicked\0"
    "onUploadClicked\0onDriveUploadClicked"
=======
QT_MOC_LITERAL(2, 35, 0) // ""

    },
    "SecondWindow\0on_pushButton_clicked\0"
>>>>>>> main
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_SecondWindow[] = {

 // content:
<<<<<<< HEAD
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
=======
       8,       // revision
       0,       // classname
       0,    0, // classinfo
       1,   14, // methods
>>>>>>> main
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
<<<<<<< HEAD
       1,    0,   49,    2, 0x08 /* Private */,
       3,    0,   50,    2, 0x08 /* Private */,
       4,    0,   51,    2, 0x08 /* Private */,
       5,    0,   52,    2, 0x08 /* Private */,
       6,    0,   53,    2, 0x08 /* Private */,
       7,    0,   54,    2, 0x08 /* Private */,
       8,    0,   55,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
=======
       1,    0,   19,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
>>>>>>> main

       0        // eod
};

void SecondWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
<<<<<<< HEAD
        SecondWindow *_t = static_cast<SecondWindow *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->on_pushButton_clicked(); break;
        case 1: _t->onApproveAndRunClicked(); break;
        case 2: _t->onEndRunClicked(); break;
        case 3: _t->onCheckNetworkClicked(); break;
        case 4: _t->onMergeClicked(); break;
        case 5: _t->onUploadClicked(); break;
        case 6: _t->onDriveUploadClicked(); break;
        default: ;
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject SecondWindow::staticMetaObject = {
    { &QDialog::staticMetaObject, qt_meta_stringdata_SecondWindow.data,
      qt_meta_data_SecondWindow,  qt_static_metacall, nullptr, nullptr}
};
=======
        auto *_t = static_cast<SecondWindow *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->on_pushButton_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

QT_INIT_METAOBJECT const QMetaObject SecondWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QDialog::staticMetaObject>(),
    qt_meta_stringdata_SecondWindow.data,
    qt_meta_data_SecondWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };
>>>>>>> main


const QMetaObject *SecondWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SecondWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_SecondWindow.stringdata0))
        return static_cast<void*>(this);
    return QDialog::qt_metacast(_clname);
}

int SecondWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDialog::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
<<<<<<< HEAD
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
=======
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 1;
>>>>>>> main
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
