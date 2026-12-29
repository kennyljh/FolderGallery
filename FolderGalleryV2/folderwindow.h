#ifndef FOLDERWINDOW_H
#define FOLDERWINDOW_H

#include "adaptivescrollbar.h"
#include "rendermanager.h"
#include "filecarddelegate.h"

#include <QMainWindow>
#include <QModelIndex>
#include <QPushButton>
#include <QLabel>
#include <QListView>
#include <QStandardItemModel>
#include <QResizeEvent>
#include <QEvent>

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
        FileCardDelegate *delegate;

        RenderManager *manager;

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
         * @brief initModelDataAsync - populates model with files metadata
         * @param index
         */
        void initModelDataAsync(const QModelIndex index);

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
         * @brief changeEvent - detects if window is maximized
         * @param event
         */
        void changeEvent(QEvent *event) override;
};

#endif // FOLDERWINDOW_H
