#ifndef DIRECTORYCARD_H
#define DIRECTORYCARD_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QLabel>
#include <QIcon>
#include <QFileInfo>
#include <QFileInfoList>
#include <QEnterEvent>
#include <QEvent>
#include <QTimer>
#include <QList>
#include <QPixmap>
#include <QProgressBar>
#include "guiutil.h"

class DirectoryCard : public QFrame{
    Q_OBJECT
    public:
        explicit DirectoryCard(QFileInfo &folderInfo, QFileInfoList &filesInfos,
                                int &width, QPixmap &pix, QWidget *parent);

        /**
         * @brief getFolderInfo - retrieves QFileInfo for folder
         * @return
         */
        QFileInfo getFolderInfo();

        /**
         * @brief getFilesInfo - retrieves QFileInfoList for
         * files
         * @return
         */
        QFileInfoList getFilesInfo();

    private:
        /**
         * @brief downsizeScale - scale of the image on hover
         * view
         */
        float downsizeScale = 0.90;

        /**
         * @brief cardSwapTiming - time interval between each
         * card swap in ms
         */
        int cardSwapTiming;

        /**
         * @brief hoverTimer - timer for detecting if mouse
         * is within card for long enough to initiate
         * hover view
         */
        QTimer *hoverTimer;

        /**
         * @brief rotateTimer - timer for hover card
         * view round robin
         */
        QTimer *rotateTimer;

        GUIUtil guiUtil;

        /**
         * @brief mouseWithinCard - used to decide if async
         * hover card processing should proceed depending on
         * if mouse if still within card
         */
        bool mouseWithinCard;

        /**
         * @brief hoverCardViewLoaded - used to decide if
         * post-hover view widget fade should be applied
         * depending on if hover cards were loaded
         */
        bool hoverCardViewLoaded = false;

        void enterEvent(QEnterEvent *event) override;

        void leaveEvent(QEvent *event) override;

        /**
         * @brief processCardsAsync - asynchronous, processes
         * hover cards to be displayed
         */
        void processCardsAsync();

        /**
         * @brief hideHoverCardView - reset hidden attribute of
         * all widgets involved in applying hover card view
         */
        void hideHoverCardView();

        /**
         * @brief stopTimers - stops all timers in
         * DirectoryCard
         */
        void stopTimers();

        /**
         * @brief readSettings - reads application settings
         */
        void readSettings();

        QFileInfo folderInfo;
        QFileInfoList filesInfos;

        QVBoxLayout *mainLayout;
        QLabel *imageLabel;
        QFrame *hline;
        QLabel *nameLabel;

        QWidget *stackContainer;
        QLabel *leftImageLabel;
        QLabel *middleImageLabel;
        QLabel *rightImageLabel;
        QProgressBar *imageSwapPrgBar;


    private slots:
        /**
         * @brief cardEntered - called when hoverTimer has timed
         * out to confirm showing hover card view
         */
        void cardEntered();

        /**
         * @brief showHoverCardView - sets hidden attribute of
         * involved widgets in hover card view and starts
         * RR timer
         */
        void showHoverCardView();

        /**
         * @brief cardViewRoundRobin - called when rotateTimer
         * has timed out to confirm pixmap swap
         */
        void cardViewRoundRobin();

        /**
         * @brief cardViewSwap - swaps all cards views in RR fashion
         * @param leftLabel
         * @param middleLabel
         * @param rightLabel
         */
        void cardViewSwap(QLabel &leftLabel, QLabel &middleLabel,
                            QLabel &rightLabel);

    signals:
        /**
         * @brief hoverCardViewProcessed - signals when
         */
        void hoverCardViewProcessed();
};

#endif // DIRECTORYCARD_H
