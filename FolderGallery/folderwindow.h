#ifndef FOLDERWINDOW_H
#define FOLDERWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QComboBox>
#include <QStringList>
#include <QString>
#include <QFileInfoList>
#include <QList>
#include <QResizeEvent>
#include <QTimer>
#include <QLabel>
#include "iomanager.h"
#include "guiutil.h"
#include "sessionmanager.h"

class FolderWindow : public QMainWindow {
    Q_OBJECT
    public:
        explicit FolderWindow(IOManager::folderBundle bundle,
                                QWidget *parent = 0);
    private:
        /**
         * @brief viewTypes - available sizes of cards for combo box
         */
        QStringList viewTypes = {"Small", "Medium", "Large", "V. Large"};

        /**
         * @brief iconSizeToVal - maps card sizes to their
         * widths
         */
        QMap<QString, int> iconSizeToVal = {
            {viewTypes[0], 90},
            {viewTypes[1], 135},
            {viewTypes[2], 210},
            {viewTypes[3], 340}
        };

        /**
         * @brief sortTypes - available card sort types
         */
        QStringList sortTypes = {"Name (Ascend)",
                                 "Name (Descend)",
                                 "Date (Ascend)",
                                 "Date (Descend)"};

        /**
         * @brief The renderMode enum - types of rendering modes
         * for folders
         */
        enum renderMode{
            resetRender,
            resizeRender,
            continueRender
        };

        /**
         * @brief The sortMode enum - types of sorting modes
         * to render folders
         */
        enum sortMode{
            sortByNameAscend,
            sortByNameDescend,
            sortByDateAscend,
            sortByDateDescend
        };

        /**
         * @brief namesToFileInfos - maps file names to fileInfos
         */
        QMap<QString, QFileInfo> namesToFileInfos;

        /**
         * @brief datesToFileInfos - maps file birthdates to fileInfos
         */
        QMap<QString, QFileInfo> datesToFileInfos;

        /**
         * @brief resizeTimer - timer used to ensure that resize
         * value collection only happens every 0.5s
         */
        QTimer *resizeTimer;

        /**
         * @brief cardRenderTimer - times used to ensure that
         * addition to maxCards can only happen when cards
         * have stopped rendering
         */
        QTimer *cardRenderTimer;

        GUIUtil guiUtil;

        SessionManager *session = new SessionManager("Folder View");

        /**
         * @brief resizeEvent - will trigger at every instance
         * of resize, a QTimer is connected to ensure that
         * size is only processed every 500ms
         * @param event
         */
        void resizeEvent(QResizeEvent *event) override;

        /**
         * @brief getBundleToProcess - used to identify which file bundle to
         * process, e.g. names or dates bundle
         * @return
         */
        QMap<QString, QFileInfo> getBundleToProcess();

        /**
         * @brief cardReset - clears all widget cards and currentCards value
         */
        void cardReset();

        /**
         * @brief processBundleAsync - asynchronous, processes given folderBundle
         * into mapping of names to fileInfos
         * @param bundle
         */
        void processBundleAsync(const IOManager::folderBundle &bundle);

        /**
         * @brief processBundleFinished - makes a call to process bundle
         * according to sortType preference
         */
        void processBundleFinished();

        /**
         * @brief readSettings - reads application settings
         */
        void readSettings();

        /**
         * @brief filterLWidgetByName - filters rendered QListWidget
         * items by name filter
         * @param name
         */
        void filterLWidgetByName(const QString &name);

        QFrame *centralFrame;
        QVBoxLayout *centralLayout;

        QFrame *topFrame;
        QHBoxLayout *topLayout;
        QPushButton *openFolderBtn;
        QLabel *dirLabel;
        QPushButton *refreshBtn;
        QLineEdit *filterLnEdt;
        QPushButton *filterBtn;
        QComboBox *viewTypeCBox;
        QComboBox *sortCBox;

        QFrame *galleryFrame;
        QVBoxLayout *galleryLayout;
        QListWidget *galleryLWidget;

    private slots:
        /**
         * @brief updateStatusBar - updates status bar with desired
         * message
         * @param msg
         */
        void updateStatusBar(const QString &msg);

        /**
         * @brief processFilesAsync - asynchronous, processes file bundle into
         * appropriate widget. Rendering differs depending on renderMode
         * and sortMode
         * @param rMode
         */
        void processFilesAsync(int rMode);

        /**
         * @brief cardInsert - inserts processed card information into
         * widget.
         *
         * If the card to be inserted belongs to a stale sessionID, reject
         * @param fileInfo
         * @param pix
         * @param cardNum
         * @param cardWidth
         * @param cardName
         * @param sessionID
         */
        void cardInsert(QFileInfo fileInfo, QPixmap pix,
                        int cardNum, int cardWidth, QString cardName,
                        int sessionID);

        /**
         * @brief cardRenderComplete - updates cardRenderStatus
         * on render completion. If scroll bar is maxed out, add
         * more cards
         */
        void cardRenderComplete();

        /**
         * @brief sortTypeChanged - called when the selected sort type
         * is changed
         * @param mode
         */
        void sortTypeChanged(int mode);

         /**
         * @brief viewTypeChanged - card sizes have changed in combo box
         * and need to be updated
         */
        void viewTypeChanged();

        /**
         * @brief windowResized - current window resized, number of cards
         * rendered needs updating. Cannot proceed if previous render still
         * ongoing
         */
        void windowResized();

        /**
         * @brief scrollBarValueChanged - called when scrollbar value
         * changes. Only add more cards if several conditions satisfied.
         * @param value
         */
        void scrollBarValueChanged(int value);

        /**
         * @brief cardClicked - opens selected picture in
         * QListWidgetItem with default photo viewer
         * @param item
         */
        void cardClicked(QListWidgetItem *item);

        /**
         * @brief folderButtonClicked - opens folder for
         * current files in OS's file system GUI
         */
        void folderButtonClicked();

        /**
         * @brief nameFilterStarted - retrieves current name
         * filter for processing
         */
        void nameFilterStarted();

        /**
         * @brief refreshButtonClicked - card re-render triggered
         */
        void refreshButtonClicked();

    signals:
        /**
         * @brief bundleProcessed - signals when folder bundle has been
         * processed
         */
        void bundleProcessed();

        /**
         * @brief cardReady - signals when a card is ready to be created
         * with accompanying information
         * @param fileInfo
         * @param pix
         * @param cardNum
         * @param cardWidth
         * @param cardName
         * @param sessionID
         */
        void cardReady(QFileInfo fileInfo, QPixmap pix,
                        int cardNum, int cardWidth, QString cardName,
                        int sessionID);

        /**
         * @brief sortReady - signals when folders are sorted and ready
         * for rendering
         * @param rMode
         */
        void sortReady(int rMode);
};

#endif // FOLDERWINDOW_H