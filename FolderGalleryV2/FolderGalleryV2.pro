TEMPLATE = app
TARGET = FolderGalleryV2

QT = core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

HEADERS += \
    folderprocessor.h

SOURCES += \
    folderprocessor.cpp \
    main.cpp