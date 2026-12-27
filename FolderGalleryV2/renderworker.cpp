#include "renderworker.h"

#include <QPersistentModelIndex>
#include <QSet>
#include <QMetaObject>
#include <QFileInfoList>
#include <QPixmap>
#include <QImageReader>
#include <QImage>
#include <QSettings>
#include <QWidget>
#include <QRect>
#include <QSize>

RenderWorker::RenderWorker(QSet<QPersistentModelIndex> indeces, QWidget *parent) : QObject(parent) {

    renderSet = indeces;
    readSettings();
}

void RenderWorker::run() {

    for (QPersistentModelIndex index : renderSet) {

        QFileInfoList list = index.data(Qt::UserRole + 1).value<QFileInfoList>();

        if (list.isEmpty()) return;

        // scale down image with QImageReader to prevent exceeding buffer
        // when scaling with QImage
        QImageReader reader(list.first().absoluteFilePath());

        int imageWidth = reader.size().width();
        int imageHeight = reader.size().height();

        int cropWidth, cropHeight;

        // ensures that images which are too small are not stretched
        if (imageWidth > imageHeight) {

            cropHeight = imageHeight;
            cropWidth = imageHeight / cardRatio;
        }
        else {

            cropWidth = imageWidth;
            cropHeight = imageWidth * cardRatio;
        }

        // defines the area of interest as starting from the top left
        reader.setClipRect(QRect(0, 0, cropWidth, cropHeight));

        // scale the image to the size defined by preferences
        reader.setScaledSize(QSize(cardWidth, cardWidth * cardRatio));

        QImage image = reader.read();

        if (image.isNull()) continue;

        image = image.scaled(
            cropWidth,
            cropHeight,
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
        );

        QMetaObject::invokeMethod(this, [this, index, image](){
            emit submitRenderedItem(index, QPixmap::fromImage(image));
        }, Qt::QueuedConnection);
    }
    QMetaObject::invokeMethod(this, [this](){
        emit canDelete();
    }, Qt::QueuedConnection);
}

void RenderWorker::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    cardWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    settings.endGroup();
}





