#ifndef FOLDERWINDOW_H
#define FOLDERWINDOW_H

#include "adaptivescrollbar.h"
#include "rendermanager.h"

#include <QMainWindow>
#include <QModelIndex>
#include <QPushButton>
#include <QLabel>
#include <QListView>
#include <QStandardItemModel>

class FolderWindow : public QMainWindow {
    Q_OBJECT
    public:
        explicit FolderWindow(QModelIndex index, QWidget *parent = 0);

    private:
        QPushButton *openFolderBtn;
        QLabel *currentDirLabel;
        QPushButton *filterBtn;
        QPushButton *viewChangeBtn;
        QPushButton *settingsBtn;

        QListView *filesLstView;
        AdaptiveScrollbar *scrollbar;
        QStandardItemModel *model;
        // add delegate

        RenderManager *manager;
};

#endif // FOLDERWINDOW_H
