#ifndef FOLDERWINDOW_H
#define FOLDERWINDOW_H

#include "adaptivescrollbar.h"
#include "rendermanager.h"
#include "filecarddelegate.h"
#include "filterdialog.h"

#include <QMainWindow>
#include <QModelIndex>
#include <QPushButton>
#include <QLabel>
#include <QListView>
#include <QStandardItemModel>
#include <QModelIndex>
#include <QSortFilterProxyModel>
#include <QTimer>

/**
 * @brief The FolderWindow class - window of selected folders
 */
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
        QSortFilterProxyModel *proxy;
        FileCardDelegate *delegate;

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

    private slots:
        /**
         * @brief showMessage - called when a message is to be shown on
         * the status bar
         * @param msg - given msg
         */
        void showMessage(const QString msg);

        /**
         * @brief openFolder - called to open the folder in local
         * file explorer
         */
        void openFolder();

        /**
         * @brief openSettings - opens the settings dialog
         */
        void openSettings();

        /**
         * @brief initModelDataAsync - populates model with files metadata from
         * model index
         * @param index - given model index
         */
        void initModelDataAsync(const QModelIndex index);

        /**
         * @brief openViewChange - opens the view change dialog
         */
        void openViewChange();

        /**
         * @brief openFile - called to open image in local
         * file explorer
         * @param index - given model index
         */
        void openFile(const QModelIndex &index);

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
};

#endif // FOLDERWINDOW_H
