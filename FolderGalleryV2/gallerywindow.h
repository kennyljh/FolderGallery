#ifndef GALLERYWINDOW_H
#define GALLERYWINDOW_H

#include "folderprocessor.h"
#include "foldercarddelegate.h"
#include "rendermanager.h"

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QResizeEvent>
#include <QCloseEvent>
#include <QEvent>
#include <QListView>
#include <QStandardItemModel>

class GalleryWindow : public QMainWindow {
    Q_OBJECT
    public:
        explicit GalleryWindow(QWidget *parent = 0);

    private:
        QPushButton *browseFolderBtn;
        QLineEdit *currentDirLnEdt;
        QPushButton *searchBtn;
        QPushButton *filterBtn;
        QPushButton *viewChangeBtn;
        QPushButton *settingsBtn;

        QListView *foldersLstView;
        QStandardItemModel *model;
        FolderCardDelegate *delegate;

        RenderManager *manager;

        /**
         * @brief eventFilter - increase scrollbar step size if
         * mouse is hovered over it
         * @param object - given QObject
         * @param event - given QEvent
         * @return
         */
        bool eventFilter(QObject *object, QEvent *event) override;

        int SMALLSCROLLSTEP = 25;

        int BIGSCROLLSTEP = 110;

    signals:
        /**
         * @brief modelDataModified - emitted when model data is changed
         */
        void modelDataModified();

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

        /**
         * @brief initModelDataAsync - populates model with folder metadata
         * @param folderNamesToMetadata
         */
        void initModelDataAsync(
            const QMap<QString, FolderProcessor::folderMetadata> folderNamesToMetadata);

        /**
         * @brief openViewChange - opens the view change dialog
         */
        void openViewChange();

    protected:
        /**
         * @brief resizeEvent - saves window size preferences on resize
         * @param event
         */
        void resizeEvent(QResizeEvent *event) override;

        /**
         * @brief closeEvent - saves last directory accessed according to
         * preferences
         * @param event
         */
        void closeEvent(QCloseEvent *event) override;

        /**
         * @brief changeEvent - detects if window is maximized
         * @param event
         */
        void changeEvent(QEvent *event) override;

};

#endif // GALLERYWINDOW_H
