#ifndef GALLERYWINDOW_H
#define GALLERYWINDOW_H

#include "folderprocessor.h"
#include "foldercarddelegate.h"
#include "rendermanager.h"
#include "adaptivescrollbar.h"
#include "filterdialog.h"

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QResizeEvent>
#include <QCloseEvent>
#include <QEvent>
#include <QListView>
#include <QStandardItemModel>
#include <QModelIndex>
#include <QSortFilterProxyModel>
#include <QTimer>

/**
 * @brief The GalleryWindow class - home window of FolderGallery
 */
class GalleryWindow : public QMainWindow {
    Q_OBJECT
    public:
        explicit GalleryWindow(QWidget *parent = 0);

        bool eventFilter(QObject *watched, QEvent *event) override;

    private:
        QPushButton *browseFolderBtn;
        QLineEdit *currentDirLnEdt;
        QPushButton *searchBtn;
        QPushButton *filterBtn;
        QPushButton *viewChangeBtn;
        QPushButton *settingsBtn;

        QListView *foldersLstView;
        AdaptiveScrollbar *scrollbar;
        QStandardItemModel *model;
        QSortFilterProxyModel *proxy;
        FolderCardDelegate *delegate;

        RenderManager *manager;

        FilterDialog *filterDialog;

        /**
         * @brief nameFilterTimer - timer for deciding when to start
         * a rendering after filter input
         */
        QTimer *nameFilterTimer;

        /**
         * @brief initProxy - initializes the proxy for the view. Should
         * only be called after the model has been initiated
         */
        void initProxy();

        /**
         * @brief isModelEmpty - checks if the model has items in its rows
         * @return - true if empty, otherwise false
         */
        bool isModelEmpty();

        /**
         * @brief resetModels - resets the source and proxy models
         */
        void resetModels();

    signals:
        /**
         * @brief modelDataModified - emitted when model data is changed
         */
        void modelDataModified();

        /**
         * @brief leftCard - emitted when mouse leaves a card
         */
        void leftCard();

        /**
         * @brief cardClicked - emitted when a card is clicked
         * @param index - clicked model index
         */
        void cardClicked(QModelIndex index);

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
         * @param folderNamesToMetadata - given folder metadata
         */
        void initModelDataAsync(
            const QMap<QString, FolderProcessor::folderMetadata> folderNamesToMetadata);

        /**
         * @brief openViewChange - opens the view change dialog
         */
        void openViewChange();

        /**
         * @brief openFilter - called to open the filter dialog
         */
        void openFilter();

        /**
         * @brief startSortByName - called to sort by name
         * @param nameAscend - ascend or descend
         */
        void startSortByName(bool nameAscend);

        /**
         * @brief startSortByDate - called to sort by date
         * @param dateAscend - ascend or descend
         */
        void startSortByDate(bool dateAscend);

        /**
         * @brief startFilterByName - called to filter by name
         * @param name - given name
         */
        void startFilterByName(QString name);

    protected:
        /**
         * @brief resizeEvent - saves window size preferences on resize
         * @param event - observed resize event
         */
        void resizeEvent(QResizeEvent *event) override;

        /**
         * @brief closeEvent - saves last directory accessed according to
         * preferences
         * @param event - observed close event
         */
        void closeEvent(QCloseEvent *event) override;

        /**
         * @brief changeEvent - detects if window is maximized
         * @param event - observed event
         */
        void changeEvent(QEvent *event) override;
};

#endif // GALLERYWINDOW_H
