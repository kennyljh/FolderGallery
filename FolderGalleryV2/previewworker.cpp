#include "previewworker.h"

#include <QObject>
#include <QWidget>
#include <QSettings>
#include <QFileInfo>
#include <QFileInfoList>
#include <QPixmap>
#include <QImageReader>
#include <QImage>
#include <QMetaObject>

PreviewWorker::PreviewWorker(QPersistentModelIndex index, QWidget *parent) : QObject (parent) {

    previewIndex = index;
    setAutoDelete(false);
    readSettings();
}

void PreviewWorker::run() {

    if (!previewIndex.isValid()) return;

    QFileInfoList files = previewIndex.data(Qt::UserRole + 1).value<QFileInfoList>();

    if (files.size() < cardRenderAmount) cardRenderAmount = files.size();

    QList<int> indeces = calculateIndeces(files.size());

    if (indeces.isEmpty()) return;

    QList<QPixmap> pixmaps;

    for (int index : indeces) {

        QFileInfo file = files[index];

        // scale down image with QImageReader to prevent exceeding buffer
        QImageReader reader(file.absoluteFilePath());\
        reader.setAllocationLimit(512);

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

        pixmaps.append(QPixmap::fromImage(image));
    }

    QMetaObject::invokeMethod(this, [this, pixmaps](){

        emit previewRendered(previewIndex, pixmaps);
        emit canDelete();
    });
}

QList<int> PreviewWorker::calculateIndeces(int listLength) {

    QList<int> indeces;

    if (cardRenderAmount == 1) {
        indeces.append(0);
    }
    else if (cardRenderAmount == 2) {
        indeces.append(0);
        indeces.append(listLength - 1);
    }
    else {

        for (int i = 0; i < cardRenderAmount; i++) {

            int index = std::round(i * ((listLength - 1.0) / (cardRenderAmount - 1)));
            indeces.append(index);
        }
    }
    return indeces;
}

void PreviewWorker::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    cardWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    cardRenderAmount = settings.value("cardPreviewAmount").toInt();
    settings.endGroup();
}
