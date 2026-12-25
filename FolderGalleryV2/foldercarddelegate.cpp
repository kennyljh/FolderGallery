#include "foldercarddelegate.h"

#include <QStyledItemDelegate>
#include <QWidget>
#include <QSize>
#include <QPainter>
#include <QPixmap>
#include <QFileInfo>
#include <QRect>

FolderCardDelegate::FolderCardDelegate(QWidget *parent) : QStyledItemDelegate(parent) {}

QSize FolderCardDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const{

    QStyledItemDelegate::sizeHint(option, index);

    return QSize(155, 230);
}

void FolderCardDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                const QModelIndex &index) const {

    QStyledItemDelegate::paint(painter, option, index);

    QRect itemRect = option.rect;

    QRect imageRect(
        itemRect.left() + 5,
        itemRect.top() + 5,
        135,
        191);
    QPixmap pix(135, 191);
    pix.fill(Qt::gray);
    painter->drawPixmap(imageRect, pix);

    QRect nameRect(
        itemRect.left() + 1,
        imageRect.bottom() + 3,
        imageRect.width() - 5,
        10
    );

    QFileInfo folderMetadata = index.data(Qt::UserRole).value<QFileInfo>();

    painter->drawText(nameRect, Qt::AlignCenter, folderMetadata.fileName());
}