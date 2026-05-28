QT       += core gui multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++20

INCLUDEPATH += . ./utility

SOURCES += \
    characters.cpp \
    loaders.cpp \
    main.cpp \
    mainwindow.cpp \
    screen.cpp \

HEADERS += \
    character.h \
    characters.h \
    context.h \
    controller.h \
    field.h \
    field_elements.h \
    game.h \
    inventory.h \
    level_loader.h \
    mainwindow.h \
    object.h \
    objects.h \
    player.h \
    screen.h \
    utility/animation.h \
    utility/assets.h \
    utility/darkener.h \
    utility/darkeners.h \
    utility/geometry.h \
    utility/painter.h \
    utility/random.h \
    utility/timer.h \
    utility/utility.h

FORMS += \
    mainwindow.ui

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    game.qrc \
    levels.qrc
