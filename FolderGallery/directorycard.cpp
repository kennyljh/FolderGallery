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

    connect(hoverTimer, &QTimer::timeout,
                this, &DirectoryCard::cardEntered);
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
            leftImageLabel->move(0, 0);
            leftImageLabel->setHidden(true);

            middleImageLabel = new QLabel(stackContainer);
            middleImageLabel->move(20, 20);
            middleImageLabel->stackUnder(leftImageLabel);
            middleImageLabel->setHidden(true);

            rightImageLabel = new QLabel(stackContainer);
            rightImageLabel->move(40, 40);
            rightImageLabel->stackUnder(middleImageLabel);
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
        hoverTimer->stop();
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
        size.setWidth(imageLabel->size().width() / 2);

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

        QMetaObject::invokeMethod(this, [this, pixmapList](){

            if (!mouseWithinCard) return;

            leftImageLabel->setPixmap(pixmapList.at(0));
            middleImageLabel->setPixmap(pixmapList.at(1));
            rightImageLabel->setPixmap(pixmapList.at(2));

            emit hoverCardViewProcessed();
        }, Qt::QueuedConnection);
    });
}

void DirectoryCard::hideHoverCardView(){

    imageLabel->setHidden(false);
    hline->setHidden(false);
    nameLabel->setHidden(false);

    leftImageLabel->setHidden(true);
    middleImageLabel->setHidden(true);
    rightImageLabel->setHidden(true);
}

void DirectoryCard::cardEntered(){

    qDebug() << "Entered card: " + getFolderInfo().baseName();
    mouseWithinCard = true;
    processCardsAsync();
}

void DirectoryCard::showHoverCardView(){

    imageLabel->setHidden(true);
    hline->setHidden(true);
    nameLabel->setHidden(true);

    leftImageLabel->setHidden(false);
    middleImageLabel->setHidden(false);
    rightImageLabel->setHidden(false);
}

























