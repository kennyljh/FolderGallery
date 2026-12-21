#ifndef GALLERYWINDOW_H
#define GALLERYWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>

class GalleryWindow : public QMainWindow {
    public:
        explicit GalleryWindow(QWidget *parent = 0);

        QPushButton *browseFolderBtn;
        QLineEdit *currentDirLnEdt;
        QPushButton *searchBtn;
        QPushButton *filterBtn;
        QPushButton *viewChangeBtn;
        QPushButton *settingsBtn;

        QListWidget *foldersLstWdgt;
};

#endif // GALLERYWINDOW_H
