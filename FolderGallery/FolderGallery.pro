TEMPLATE = app
TARGET = FolderGallery

QT = core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

SOURCES += \
    Main.cpp \
    directorycard.cpp \
    filecard.cpp \
    folderwindow.cpp \
    gallerywindow.cpp \
    guiutil.cpp \
    iomanager.cpp \
    sessionmanager.cpp \
    settingsdialog.cpp

HEADERS += \
    directorycard.h \
    filecard.h \
    folderwindow.h \
    gallerywindow.h \
    guiutil.h \
    iomanager.h \
    sessionmanager.h \
    settingsdialog.h

RESOURCES += \
    resources.qrc

RC_ICONS = fgicon-32.ico