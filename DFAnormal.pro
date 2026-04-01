QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    nfa.cpp \
    dfa.cpp \
    lexergenerator.cpp \
    grammar.cpp \
    lr0.cpp \
    slr1.cpp \
    module_p1.cpp \
    parser.cpp \
    syntaxtree.cpp

HEADERS += \
    mainwindow.h \
    nfa.h \
    dfa.h \
    lexergenerator.h \
    grammar.h \
    lr0.h \
    slr1.h \
    lr1.h \
    module_p1.h \
    parser.h \
    syntaxtree.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
