#include "foldercarddelegate.h"

#include <QStyledItemDelegate>
#include <QWidget>
#include <QSize>
#include <QPainter>
#include <QPixmap>
#include <QFileInfo>
#include <QRect>
#include <QFontMetrics>

FolderCardDelegate::FolderCardDelegate(QWidget *parent) : QStyledItemDelegate(parent) {}

QSize FolderCardDelegate::sizeHint(const QStyleOptionViewItem &option,
                                    const QModelIndex &index) const{

    QSettings settings;
    settings.beginGroup("settings");
    float ratio = settings.value("cardRatio").toFloat();
    settings.endGroup();

    ratio = std::round(ratio * 1000.0) / 1000.0;

    QFontMetrics metrics(option.font);

    int totalHeight =
        PADDING +
        IMAGEWIDTH * ratio +
        PIXMAPNAMEPADDING +
        metrics.height() +
        PADDING;

    return QSize(IMAGEWIDTH + PADDING * 2, totalHeight);
}

void FolderCardDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                const QModelIndex &index) const {

    QStyledItemDelegate::paint(painter, option, index);

    QSettings settings;
    settings.beginGroup("settings");
    float ratio = settings.value("cardRatio").toFloat();
    settings.endGroup();

    painter->save();

    QRect itemRect = option.rect;

    // adding pixmap for future render
    QPixmap pixmap(IMAGEWIDTH, IMAGEWIDTH * ratio);
    pixmap.fill(QColor(74, 74, 74, 50));

    QRect imageRect(
        itemRect.left() + (itemRect.width() - pixmap.width()) / 2,
        itemRect.top() + PADDING,
        pixmap.width(),
        pixmap.height());

    painter->drawPixmap(imageRect, pixmap);

    // adding placeholder image before pixmap render
    QRect placeholderRect(
        imageRect.left() + (imageRect.width() - placeholder.width()) / 2,
        imageRect.top() + (imageRect.height() - placeholder.height()) / 2,
        placeholder.width(),
        placeholder.height()
    );

    painter->drawPixmap(placeholderRect, placeholder);

    // adding item name
    QFileInfo folderMetadata = index.data(Qt::UserRole).value<QFileInfo>();
    QFontMetrics metrics(option.font);
    QString elided = metrics.elidedText(folderMetadata.fileName(), Qt::ElideMiddle, itemRect.width() - PADDING * 2);

    QRect nameRect(
        itemRect.left() + PADDING,
        imageRect.bottom() + PIXMAPNAMEPADDING,
        itemRect.width() - PADDING * 2,
        metrics.height()
    );

    painter->drawText(nameRect, Qt::AlignCenter, elided);

    painter->restore();
}