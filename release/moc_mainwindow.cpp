/****************************************************************************
** Meta object code from reading C++ file 'mainwindow.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.14.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../mainwindow.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'mainwindow.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.14.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_MainWindow_t {
    QByteArrayData data[20];
    char stringdata0[267];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_MainWindow_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_MainWindow_t qt_meta_stringdata_MainWindow = {
    {
QT_MOC_LITERAL(0, 0, 10), // "MainWindow"
QT_MOC_LITERAL(1, 11, 10), // "onBuildNFA"
QT_MOC_LITERAL(2, 22, 0), // ""
QT_MOC_LITERAL(3, 23, 15), // "onLoadTinyRules"
QT_MOC_LITERAL(4, 39, 7), // "onClear"
QT_MOC_LITERAL(5, 47, 10), // "onOpenFile"
QT_MOC_LITERAL(6, 58, 10), // "onSaveFile"
QT_MOC_LITERAL(7, 69, 11), // "onSaveLexer"
QT_MOC_LITERAL(8, 81, 13), // "onViewLexFile"
QT_MOC_LITERAL(9, 95, 17), // "onOpenGrammarFile"
QT_MOC_LITERAL(10, 113, 17), // "onSaveGrammarFile"
QT_MOC_LITERAL(11, 131, 22), // "onCalculateFirstFollow"
QT_MOC_LITERAL(12, 154, 14), // "onClearGrammar"
QT_MOC_LITERAL(13, 169, 10), // "onBuildLR0"
QT_MOC_LITERAL(14, 180, 13), // "onAnalyzeSLR1"
QT_MOC_LITERAL(15, 194, 10), // "onBuildLR1"
QT_MOC_LITERAL(16, 205, 16), // "onOpenSourceFile"
QT_MOC_LITERAL(17, 222, 16), // "onSaveSourceFile"
QT_MOC_LITERAL(18, 239, 13), // "onParseSource"
QT_MOC_LITERAL(19, 253, 13) // "onClearSource"

    },
    "MainWindow\0onBuildNFA\0\0onLoadTinyRules\0"
    "onClear\0onOpenFile\0onSaveFile\0onSaveLexer\0"
    "onViewLexFile\0onOpenGrammarFile\0"
    "onSaveGrammarFile\0onCalculateFirstFollow\0"
    "onClearGrammar\0onBuildLR0\0onAnalyzeSLR1\0"
    "onBuildLR1\0onOpenSourceFile\0"
    "onSaveSourceFile\0onParseSource\0"
    "onClearSource"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_MainWindow[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      18,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,  104,    2, 0x08 /* Private */,
       3,    0,  105,    2, 0x08 /* Private */,
       4,    0,  106,    2, 0x08 /* Private */,
       5,    0,  107,    2, 0x08 /* Private */,
       6,    0,  108,    2, 0x08 /* Private */,
       7,    0,  109,    2, 0x08 /* Private */,
       8,    0,  110,    2, 0x08 /* Private */,
       9,    0,  111,    2, 0x08 /* Private */,
      10,    0,  112,    2, 0x08 /* Private */,
      11,    0,  113,    2, 0x08 /* Private */,
      12,    0,  114,    2, 0x08 /* Private */,
      13,    0,  115,    2, 0x08 /* Private */,
      14,    0,  116,    2, 0x08 /* Private */,
      15,    0,  117,    2, 0x08 /* Private */,
      16,    0,  118,    2, 0x08 /* Private */,
      17,    0,  119,    2, 0x08 /* Private */,
      18,    0,  120,    2, 0x08 /* Private */,
      19,    0,  121,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<MainWindow *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->onBuildNFA(); break;
        case 1: _t->onLoadTinyRules(); break;
        case 2: _t->onClear(); break;
        case 3: _t->onOpenFile(); break;
        case 4: _t->onSaveFile(); break;
        case 5: _t->onSaveLexer(); break;
        case 6: _t->onViewLexFile(); break;
        case 7: _t->onOpenGrammarFile(); break;
        case 8: _t->onSaveGrammarFile(); break;
        case 9: _t->onCalculateFirstFollow(); break;
        case 10: _t->onClearGrammar(); break;
        case 11: _t->onBuildLR0(); break;
        case 12: _t->onAnalyzeSLR1(); break;
        case 13: _t->onBuildLR1(); break;
        case 14: _t->onOpenSourceFile(); break;
        case 15: _t->onSaveSourceFile(); break;
        case 16: _t->onParseSource(); break;
        case 17: _t->onClearSource(); break;
        default: ;
        }
    }
    Q_UNUSED(_a);
}

QT_INIT_METAOBJECT const QMetaObject MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_MainWindow.data,
    qt_meta_data_MainWindow,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_MainWindow.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 18)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 18;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 18)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 18;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
