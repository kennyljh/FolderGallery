#include "gallerywindow.h"
#include "settingsdialog.h"
#include "viewchangedialog.h"
#include "folderwindow.h"

#include <QApplication>
#include <QSettings>
#include <QObject>
#include <QIcon>
#include <QModelIndex>

/**
 * @brief firstTimeInit - initializes settings to default on first time startup
 */
void firstTimeInit() {

    QSettings settings;

    settings.beginGroup("galleryWindow");
    settings.setValue("width", 1280);
    settings.setValue("height", 720);
    settings.endGroup();

    SettingsDialog settingsDialog(nullptr);
    settingsDialog.reset();

    ViewChangeDialog viewDialog(nullptr);
    viewDialog.reset();

    settings.setValue("commons/initialization", true);
}

int main (int argc, char *argv[]) {

    QApplication app(argc, argv);
    app.setOrganizationName("UseSoft");
    app.setApplicationName("FolderGallery");
    app.setWindowIcon(QIcon(":/icons/logo.png"));
    app.setApplicationVersion("2.0");

    QSettings settings;
    if (!settings.contains("commons/initialization")) firstTimeInit();

    GalleryWindow galleryWindow;
    galleryWindow.show();

    QObject::connect(&galleryWindow, &GalleryWindow::cardClicked, [](QModelIndex index){
        qDebug() << "Clicked card" << index.row();

        FolderWindow *window = new FolderWindow(index);
        window->show();
        window->setAttribute(Qt::WA_DeleteOnClose);
    });

    return app.exec();
}











