#include "fileworker.h"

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

FileWorker::FileWorker(QSet<QPersistentModelIndex> indeces, QWidget *parent) : QObject(parent) {

    renderSet = indeces;
    setAutoDelete(false);
    readSettings();
}

void FileWorker::run() {

    qDebug() << "Rendering item count:" << renderSet.size();

    for (QPersistentModelIndex index : renderSet) {

        if (!index.isValid()) continue;

        QFileInfoList list = index.data(Qt::UserRole + 1).value<QFileInfoList>();

        if (list.isEmpty()) continue;

        // scale down image to comform with height
        QImageReader reader(list.first().absoluteFilePath());
        reader.setAllocationLimit(512);

        QSize conformSize;
        conformSize.setHeight(cardWidth * cardRatio);

        // scale the image to the size defined by preferences
        reader.setScaledSize(conformSize);

        QImage image = reader.read();

        if (image.isNull()) continue;

        QMetaObject::invokeMethod(this, [this, index, image](){
            emit submitRenderedItem(index, QPixmap::fromImage(image));
            qDebug() << "Render complete for item (row):" << index.row();
        }, Qt::QueuedConnection);
    }
    QMetaObject::invokeMethod(this, [this](){
        emit canDelete();
        qDebug() << "Deleting worker";
    }, Qt::QueuedConnection);
}

void FileWorker::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    cardWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    settings.endGroup();
}
