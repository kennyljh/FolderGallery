#ifndef GALLERYWINDOW_H
#define GALLERYWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QResizeEvent>
#include <QCloseEvent>

class GalleryWindow : public QMainWindow {
    public:
        explicit GalleryWindow(QWidget *parent = 0);

    private:
        QPushButton *browseFolderBtn;
        QLineEdit *currentDirLnEdt;
        QPushButton *searchBtn;
        QPushButton *filterBtn;
        QPushButton *viewChangeBtn;
        QPushButton *settingsBtn;

        QListWidget *foldersLstWdgt;

    private slots:
        /**
         * @brief searchDir - called when directory search is initiated. Starts folder
         * processing
         */
        void searchDir();

        /**
         * @brief showMessage - called when a message is to be shown on
         * the status bar
         * @param msg - given msg
         */
        void showMessage(const QString msg);

        /**
         * @brief browseFolder - opens a QFileDialog for folder selection,
         * starts at root if QLineEdit is empty, otherwise start at the
         * selected dir
         */
        void browseFolder();

        /**
         * @brief openSettings - opens the settings dialog
         */
        void openSettings();

    protected:
        void resizeEvent(QResizeEvent *event) override;

        void closeEvent(QCloseEvent *event) override;

};

#endif // GALLERYWINDOW_H
