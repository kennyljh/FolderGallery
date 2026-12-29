#include "folderwindow.h"

#include <QModelIndex>
#include <QPushButton>
#include <QLabel>
#include <QListView>
#include <QStandardItemModel>
#include <QSettings>

FolderWindow::FolderWindow(QModelIndex index, QWidget *parent) : QMainWindow (parent) {

    QSettings settings;
    settings.beginGroup("galleryWindow");

    resize(
        settings.value("width").toInt(),
        settings.value("height").toInt()
    );


}
