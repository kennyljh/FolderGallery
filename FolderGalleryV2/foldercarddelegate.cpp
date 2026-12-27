#include "foldercarddelegate.h"

#include <QStyledItemDelegate>
#include <QWidget>
#include <QSize>
#include <QPainter>
#include <QPixmap>
#include <QFileInfo>
#include <QRect>
#include <QFontMetrics>
#include <QMetaObject>

FolderCardDelegate::FolderCardDelegate(QWidget *parent) : QStyledItemDelegate(parent) {

    readSettings();
}

QSize FolderCardDelegate::sizeHint(const QStyleOptionViewItem &option,
                                    const QModelIndex &index) const{

    QFontMetrics metrics(option.font);

    int totalHeight =
        PADDING +
        imageWidth * cardRatio +
        PIXMAPNAMEPADDING +
        metrics.height() +
        PADDING;

    return QSize(imageWidth + PADDING * 2, totalHeight);
}

void FolderCardDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                const QModelIndex &index) const {

    QStyledItemDelegate::paint(painter, option, index);

    painter->save();

    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    QRect itemRect = option.rect;

    // calculating image rectangle
    QRect imageRect(
        itemRect.left() + (itemRect.width() - imageWidth) / 2,
        itemRect.top() + PADDING,
        imageWidth,
        imageWidth * cardRatio
    );

    QFileInfo folderMetadata = index.data(Qt::UserRole).value<QFileInfo>();

    // add rendered image from cache
    if (folderNameToPixmapCache.contains(folderMetadata.fileName())) {

        painter->drawPixmap(imageRect, folderNameToPixmapCache.value(folderMetadata.fileName()));
    }
    // add placeholder pixmap and image if not in cache
    else {

        QPixmap pixmap(imageWidth, imageWidth * cardRatio);
        pixmap.fill(QColor(74, 74, 74, 50));

        painter->drawPixmap(imageRect, pixmap);

        QRect placeholderRect(
            imageRect.left() + (imageRect.width() - placeholder.width()) / 2,
            imageRect.top() + (imageRect.height() - placeholder.height()) / 2,
            placeholder.width(),
            placeholder.height()
        );

        painter->drawPixmap(placeholderRect, placeholder);
    }

    // adding item name
    QFontMetrics metrics(option.font);
    QString elided = metrics.elidedText(
        folderMetadata.fileName(),
        Qt::ElideMiddle,
        itemRect.width() - PADDING * 2
    );

    QRect nameRect(
        itemRect.left() + PADDING,
        imageRect.bottom() + PIXMAPNAMEPADDING,
        itemRect.width() - PADDING * 2,
        metrics.height()
    );

    painter->drawText(nameRect, Qt::AlignCenter, elided);

    painter->restore();
}

void FolderCardDelegate::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    imageWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    settings.endGroup();

    emit sizeHintChanged(QModelIndex{});
}

void FolderCardDelegate::indecesToVerify(QSet<QPersistentModelIndex> indeces) {

    QSet<QPersistentModelIndex> verifiedIndices;

    for (QPersistentModelIndex pIndex : indeces) {

        QFileInfo folderMetadata = pIndex.data(Qt::UserRole).value<QFileInfo>();

        if (folderNameToPixmapCache.contains(folderMetadata.fileName()) &&
            folderNameToPixmapCache.value(folderMetadata.fileName()).width() == imageWidth) {

            continue;
        }
        verifiedIndices.insert(pIndex);
    }

    QMetaObject::invokeMethod(this, [this, verifiedIndices](){
        emit indecesToRender(verifiedIndices);
    });
}

void FolderCardDelegate::cacheRenderedItem(QPersistentModelIndex index, QPixmap pixmap){

    QFileInfo folderMetadata = index.data(Qt::UserRole).value<QFileInfo>();
    folderNameToPixmapCache.insert(folderMetadata.fileName(), pixmap);

    QMetaObject::invokeMethod(this, [this, index](){
        emit indexUpdated(index);
    }, Qt::QueuedConnection);
}
















