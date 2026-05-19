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
#include "guiutil.h"

class DirectoryCard : public QFrame{
    Q_OBJECT
    public:
        explicit DirectoryCard(QFileInfo &folderInfo, QFileInfoList &filesInfos,
                                int &width, QPixmap &pix, QWidget *parent);

        QFileInfo getFolderInfo();

        QFileInfoList getFilesInfo();

    private:
        QTimer *hoverTimer;

        QTimer *rotateTimer;

        GUIUtil guiUtil;

        bool mouseWithinCard;

        bool hoverCardViewLoaded = false;

        void enterEvent(QEnterEvent *event) override;

        void leaveEvent(QEvent *event) override;

        void processCardsAsync();

        void hideHoverCardView();

        void stopTimers();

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

    private slots:
        void cardEntered();

        void showHoverCardView();

        void cardViewRoundRobin();

        void cardViewSwap(QLabel &leftLabel, QLabel &middleLabel,
                            QLabel &rightLabel);

    signals:
        void hoverCardViewProcessed();
};

#endif // DIRECTORYCARD_H
