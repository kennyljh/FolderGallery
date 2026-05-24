#include <QApplication>
#include <QObject>
#include <QIcon>
#include "gallerywindow.h"
#include "folderwindow.h"
#include "iomanager.h"

int main (int argc, char *argv[]) {

    QApplication app(argc, argv);

    app.setApplicationName("FolderGallery");
    app.setDesktopFileName("foldergallery");
    app.setWindowIcon(QIcon(":/icons/logo.png"));
    app.setApplicationVersion("1.0");

    GalleryWindow galleryWindow;
    galleryWindow.show();

    /**
     * Creates a new instance of FolderWindow when a selected folder is chosen
     * for file rendering
     **/
    QObject::connect(&galleryWindow, &GalleryWindow::folderChosen,
                        [](const IOManager::folderBundle &bundle){

        FolderWindow *folderWindow = new FolderWindow(bundle);
        folderWindow->show();
    });

    return app.exec();
}