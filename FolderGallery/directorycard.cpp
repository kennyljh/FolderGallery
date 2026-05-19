#include "directorycard.h"

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QLabel>
#include <QIcon>
#include <QPixmap>
#include <QFontMetrics>
#include <QTimer>
#include <QThreadPool>
#include <QImageReader>
#include <QImage>
#include <QList>
#include <QFileInfoList>
#include <QFileInfo>

DirectoryCard::DirectoryCard(QFileInfo &folderInfo, QFileInfoList &filesInfos,
                                int &width, QPixmap &pix, QWidget *parent)
              : QFrame(parent){

    hoverTimer = new QTimer(this);
    hoverTimer->setSingleShot(true);

    rotateTimer = new QTimer(this);

    connect(hoverTimer, &QTimer::timeout,
                this, &DirectoryCard::cardEntered);
    connect(rotateTimer, &QTimer::timeout,
                this, &DirectoryCard::cardViewRoundRobin);
    connect(this, &DirectoryCard::hoverCardViewProcessed,
                this, &DirectoryCard::showHoverCardView);

    this->folderInfo = folderInfo;
    this->filesInfos = filesInfos;

    mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignHCenter);

        imageLabel = new QLabel(this);
        imageLabel->setPixmap(pix.scaledToWidth(width, Qt::SmoothTransformation));
        hline = new QFrame(this);
        hline->setFrameStyle(QFrame::HLine | QFrame::Sunken);
        nameLabel = new QLabel(this);
        QFontMetrics metrics(imageLabel->font());
        nameLabel->setText(
            metrics.elidedText(folderInfo.baseName(),
                                Qt::ElideMiddle,
                                width)
        );
        nameLabel->setAlignment(Qt::AlignHCenter);

    mainLayout->addWidget(imageLabel);
    mainLayout->addWidget(hline);
    mainLayout->addWidget(nameLabel);

        stackContainer = new QWidget(this);
        stackContainer->setFixedWidth(width);

            leftImageLabel = new QLabel(stackContainer);
            leftImageLabel->setHidden(true);

            middleImageLabel = new QLabel(stackContainer);
            middleImageLabel->setHidden(true);

            rightImageLabel = new QLabel(stackContainer);
            rightImageLabel->setHidden(true);

    mainLayout->addWidget(stackContainer);
}

QFileInfo DirectoryCard::getFolderInfo(){
    return folderInfo;
}

QFileInfoList DirectoryCard::getFilesInfo(){
    return filesInfos;
}

void DirectoryCard::enterEvent(QEnterEvent *event){

    hoverTimer->start(500);
    QFrame::enterEvent(event);
}

void DirectoryCard::leaveEvent(QEvent *event){

    qDebug() << "Left card: " + getFolderInfo().baseName();

    QMetaObject::invokeMethod(this, [this](){

        stopTimers();
        mouseWithinCard = false;
        hideHoverCardView();
    }, Qt::QueuedConnection);

    QFrame::leaveEvent(event);
}

void DirectoryCard::processCardsAsync(){

    QThreadPool::globalInstance()->start([this](){

        int firstQuarter = getFilesInfo().count() * (0.25);
        int secondQuarter = getFilesInfo().count() / 2;
        int thirdQuarter = getFilesInfo().count() * (0.75);

        QList<QFileInfo> filesToProcess;
        filesToProcess.append(getFilesInfo().at(firstQuarter));
        filesToProcess.append(getFilesInfo().at(secondQuarter));
        filesToProcess.append(getFilesInfo().at(thirdQuarter));

        QSize size;
        size.setWidth(imageLabel->size().width() / 1.25);

        QList<QPixmap> pixmapList;

        for (int i = 0; i < filesToProcess.size(); i++){

            QImageReader reader(filesToProcess.at(i).absoluteFilePath());
            reader.setScaledSize(size);

            QImage image = reader.read();
            if (image.isNull()){
                qDebug() << "File contains invalid image: " + filesToProcess.at(i).baseName();
                continue;
            }

            QPixmap pix = QPixmap::fromImage(image);
            pixmapList.append(pix);
            qDebug() << "Processed image: " + filesToProcess.at(i).baseName();
        }

        if (pixmapList.size() < 3){
            qDebug() << "Pixmap list does not have at least 3 images";
            return;
        }

        int width = imageLabel->size().width() / 1.25;

        QMetaObject::invokeMethod(this, [this, pixmapList, width](){

            if (!mouseWithinCard) return;

            middleImageLabel->setPixmap(pixmapList.at(0).scaledToWidth(width, Qt::SmoothTransformation));
            middleImageLabel->adjustSize();

            rightImageLabel->setPixmap(pixmapList.at(1).scaledToWidth(width, Qt::SmoothTransformation));
            rightImageLabel->adjustSize();
            rightImageLabel->stackUnder(middleImageLabel);

            leftImageLabel->setPixmap(pixmapList.at(2).scaledToWidth(width, Qt::SmoothTransformation));
            leftImageLabel->adjustSize();
            leftImageLabel->stackUnder(rightImageLabel);

            int fullWidth = mainLayout->contentsRect().width();
            int fullHeight = mainLayout->contentsRect().height();

            int scaledWidth = leftImageLabel->contentsRect().width();
            int scaledHeight = leftImageLabel->contentsRect().height();

            leftImageLabel->move(0, 0);
            middleImageLabel->move((fullWidth / 2 - scaledWidth / 2),
                                   (fullHeight / 2 - scaledHeight / 2));
            rightImageLabel->move(fullWidth - scaledWidth,
                                  fullHeight - scaledHeight);

            emit hoverCardViewProcessed();
        }, Qt::QueuedConnection);
    });
}

void DirectoryCard::hideHoverCardView(){

    imageLabel->setHidden(false);
    hline->setHidden(false);
    nameLabel->setHidden(false);

    if (hoverCardViewLoaded){
        guiUtil.applyWidgetFade(*imageLabel, 300);
        guiUtil.applyWidgetFade(*hline, 300);
        guiUtil.applyWidgetFade(*nameLabel, 300);
    }

    leftImageLabel->setHidden(true);
    middleImageLabel->setHidden(true);
    rightImageLabel->setHidden(true);

    hoverCardViewLoaded = false;
}

void DirectoryCard::stopTimers(){
    hoverTimer->stop();
    rotateTimer->stop();
}

void DirectoryCard::cardEntered(){

    qDebug() << "Entered card: " + getFolderInfo().baseName();
    mouseWithinCard = true;
    processCardsAsync();
}

void DirectoryCard::showHoverCardView(){

    imageLabel->setHidden(true);
    guiUtil.applyPermanentWidgetFade(*leftImageLabel, 200, 0.5);

    hline->setHidden(true);
    guiUtil.applyWidgetFade(*middleImageLabel, 300);

    nameLabel->setHidden(true);
    guiUtil.applyPermanentWidgetFade(*rightImageLabel, 200, 0.5);

    leftImageLabel->setHidden(false);
    middleImageLabel->setHidden(false);
    rightImageLabel->setHidden(false);

    hoverCardViewLoaded = true;
    rotateTimer->start(3000);
}

void DirectoryCard::cardViewRoundRobin(){

    qDebug() << "Card round robin started";
    cardViewSwap(*leftImageLabel, *middleImageLabel, *rightImageLabel);
}

void DirectoryCard::cardViewSwap(QLabel &leftLabel, QLabel &middleLabel,
                                    QLabel &rightLabel){

    QPixmap tempPix = leftLabel.pixmap();
    leftLabel.setPixmap(middleLabel.pixmap());
    guiUtil.applyPermanentWidgetFade(*leftImageLabel, 0, 0.5);

    middleLabel.setPixmap(rightLabel.pixmap());

    rightLabel.setPixmap(tempPix);
    guiUtil.applyPermanentWidgetFade(*rightImageLabel, 0, 0.5);
}























