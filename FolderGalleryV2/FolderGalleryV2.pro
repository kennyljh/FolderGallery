TEMPLATE = app
TARGET = FolderGalleryV2

QT = core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

HEADERS += \
    adaptivescrollbar.h \
    filecarddelegate.h \
    fileworker.h \
    filterdialog.h \
    foldercarddelegate.h \
    folderprocessor.h \
    folderwindow.h \
    gallerywindow.h \
    previewworker.h \
    rendermanager.h \
    renderworker.h \
    settingsdialog.h \
    sortingmanager.h \
    viewchangedialog.h

SOURCES += \
    adaptivescrollbar.cpp \
    filecarddelegate.cpp \
    fileworker.cpp \
    filterdialog.cpp \
    foldercarddelegate.cpp \
    folderprocessor.cpp \
    folderwindow.cpp \
    gallerywindow.cpp \
    main.cpp \
    previewworker.cpp \
    rendermanager.cpp \
    renderworker.cpp \
    settingsdialog.cpp \
    sortingmanager.cpp \
    viewchangedialog.cpp

RESOURCES += \
    resources.qrc

RC_ICONS = fgicon-32.ico