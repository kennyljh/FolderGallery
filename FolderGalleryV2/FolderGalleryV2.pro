TEMPLATE = app
TARGET = FolderGalleryV2

QT = core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

HEADERS += \
    filecard.h \
    filterdialog.h \
    foldercard.h \
    foldercarddelegate.h \
    folderprocessor.h \
    folderwindow.h \
    gallerywindow.h \
    settingsdialog.h \
    viewchangedialog.h

SOURCES += \
    filecard.cpp \
    filterdialog.cpp \
    foldercard.cpp \
    foldercarddelegate.cpp \
    folderprocessor.cpp \
    folderwindow.cpp \
    gallerywindow.cpp \
    main.cpp \
    settingsdialog.cpp \
    viewchangedialog.cpp

RESOURCES += \
    resources.qrc