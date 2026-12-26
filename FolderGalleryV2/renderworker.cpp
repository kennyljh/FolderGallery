#include "renderworker.h"

#include <QPersistentModelIndex>
#include <QSet>
#include <QMetaObject>
#include <QFileInfoList>
#include <QPixmap>
#include <QImageReader>
#include <QImage>
#include <QSettings>

RenderWorker::RenderWorker(QSet<QPersistentModelIndex> indeces) {

    for (QPersistentModelIndex pIndex : indeces) renderQueue.enqueue(pIndex);
    readSettings();
    setAutoDelete(true);
}

void RenderWorker::run() {

    while (!renderQueue.isEmpty()) {

        QPersistentModelIndex index = renderQueue.dequeue();
        QFileInfoList list = index.data(Qt::UserRole + 1).value<QFileInfoList>();

        QImageReader reader(list[0].filePath());

        reader.setScaledSize(QSize(imageWidth, imageWidth * cardRatio));

        int imageWidth = reader.size().width();
        int imageHeight = reader.size().height();

        int cropWidth, cropHeight;

        if (imageWidth > imageHeight) {

            cropHeight = imageHeight;
            cropWidth = imageHeight / cardRatio;
        }
        else {

            cropWidth = imageWidth;
            cropHeight = imageWidth * cardRatio;
        }

        reader.setClipRect(QRect(0, 0, cropWidth, cropHeight));

        emit renderItemReady(index, QPixmap::fromImage(reader.read()));
    }
}

void RenderWorker::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    imageWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    settings.endGroup();
}





