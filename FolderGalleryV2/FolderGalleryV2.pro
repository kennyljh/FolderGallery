TEMPLATE = app
TARGET = FolderGalleryV2

QT = core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

HEADERS += \
    filecarddelegate.h \
    filterdialog.h \
    foldercarddelegate.h \
    folderprocessor.h \
    folderwindow.h \
    gallerywindow.h \
    rendermanager.h \
    renderworker.h \
    settingsdialog.h \
    viewchangedialog.h

SOURCES += \
    filecarddelegate.cpp \
    filterdialog.cpp \
    foldercarddelegate.cpp \
    folderprocessor.cpp \
    folderwindow.cpp \
    gallerywindow.cpp \
    main.cpp \
    rendermanager.cpp \
    renderworker.cpp \
    settingsdialog.cpp \
    viewchangedialog.cpp

RESOURCES += \
    resources.qrc

RC_ICONS = fgicon-32.ico