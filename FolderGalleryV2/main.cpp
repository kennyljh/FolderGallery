#include "gallerywindow.h"
#include "settingsdialog.h"

#include <QApplication>
#include <QSettings>

/**
 * @brief firstTimeInit - initializes settings to default on first time startup
 * @param settings - pointer to settings
 */
void firstTimeInit() {

    QSettings settings;

    settings.beginGroup("galleryWindow");
    settings.setValue("width", 1280);
    settings.setValue("height", 720);
    settings.endGroup();

    SettingsDialog dialog(nullptr);
    dialog.reset();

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

    return app.exec();
}