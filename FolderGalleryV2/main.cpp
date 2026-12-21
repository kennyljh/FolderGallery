#include <QApplication>

#include "gallerywindow.h"

int main (int argc, char *argv[]) {

    QApplication app(argc, argv);
    app.setApplicationName("FolderGallery");

    GalleryWindow galleryWindow;
    galleryWindow.show();

    return app.exec();
}