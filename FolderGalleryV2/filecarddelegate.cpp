#include "filecarddelegate.h"

#include <QFontMetrics>
#include <QPainter>
#include <QFileInfo>
#include <QLinearGradient>
#include <QVariantAnimation>
#include <QSettings>

FileCardDelegate::FileCardDelegate(QWidget *parent) : QStyledItemDelegate(parent) {

    connect(this, &FileCardDelegate::pixmapCached,
                this, &FileCardDelegate::applyOrSkipFade);
    readSettings();
}

QSize FileCardDelegate::sizeHint(const QStyleOptionViewItem &option,
                                    const QModelIndex &index) const {

    QFontMetrics metrics(option.font);

    int totalHeight =
        PADDING +
        cardWidth * cardRatio +
        PIXMAPNAMEPADDING +
        metrics.height() +
        PADDING;

    // files comform to height but not width
    QFileInfo fileMetadata = index.data(Qt::UserRole + 1).value<QFileInfoList>().first();

    if (fileNameToPixmapCache.contains(fileMetadata.fileName())) {
        return QSize(fileNameToPixmapCache.value(fileMetadata.fileName()).width() + PADDING * 2, totalHeight);
    }
    else {
        return QSize(cardWidth + PADDING * 2, totalHeight);
    }
}

void FileCardDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                const QModelIndex &index) const {

    QStyledItemDelegate::paint(painter, option, index);

    painter->save();

    painter->setRenderHint(QPainter::SmoothPixmapTransform, true);

    QRect itemRect = option.rect;

    // calculating image rectangle
    QRect imageRect(
        itemRect.left() + (itemRect.width() - cardWidth) / 2,
        itemRect.top() + PADDING,
        cardWidth,
        cardWidth * cardRatio
    );

    // shadow effect for images
    QLinearGradient gradient(
        imageRect.topLeft(),
        QPoint(imageRect.x() + imageRect.width(), imageRect.y() + imageRect.height())
    );

    gradient.setColorAt(0.0, QColor(0, 0, 0, 150));
    gradient.setColorAt(1.0, QColor(0, 0, 0, 40));

    // file image rendering
    QFileInfo fileMetadata = index.data(Qt::UserRole + 1).value<QFileInfoList>().first();

    // add rendered image from cache
    if (fileNameToPixmapCache.contains(fileMetadata.fileName())) {

        QPixmap pixmap(fileNameToPixmapCache.value(fileMetadata.fileName()));
        imageRect.setX(
            itemRect.left() + (itemRect.width() - pixmap.width()) / 2
        );
        imageRect.setWidth(pixmap.width());

        painter->setBrush(gradient);
        painter->setPen(Qt::NoPen);

        QRect shadowRect = imageRect;
        shadowRect.translate(PADDING / 2, PADDING / 2);

        painter->setOpacity(opacityStore.value(QPersistentModelIndex(index), 1.0));

        painter->fillRect(shadowRect, gradient);

        painter->drawPixmap(imageRect, pixmap);
    }
    // add placeholder pixmap and image if not in cache
    else {

        QPixmap pixmap(cardWidth, cardWidth * cardRatio);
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
        fileMetadata.fileName(),
        Qt::ElideMiddle,
        itemRect.width() - PADDING * 2
    );

    QRect nameRect(
        itemRect.left() + PADDING,
        imageRect.bottom() + PIXMAPNAMEPADDING,
        itemRect.width() - PADDING * 2,
        metrics.height()
    );

    painter->setOpacity(1.0);
    painter->setPen(option.palette.color(QPalette::Text));
    painter->drawText(nameRect, Qt::AlignCenter, elided);

    painter->restore();
}

void FileCardDelegate::createFadeAnimation(QPersistentModelIndex index, int duration) {

    QVariantAnimation *fade = new QVariantAnimation(this);
    fade->setDuration(duration);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::InOutQuad);

    connect(fade, &QVariantAnimation::valueChanged,
                this, [this, index](const QVariant &value){
                    opacityStore[index] = value.toDouble();
                    emit indexUpdated(index);
                }
    );

    fade->start(QVariantAnimation::DeleteWhenStopped);
}

void FileCardDelegate::applyOrSkipFade(QPersistentModelIndex index, bool previouslyEmpty) {

    if (previouslyEmpty) {
        createFadeAnimation(index, FADEDURATION);
    }
    else {
        QMetaObject::invokeMethod(this, [this, index](){
            opacityStore[index] = 1.0;
            emit indexUpdated(index);
        }, Qt::QueuedConnection);
    }
}

void FileCardDelegate::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    cardWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    settings.endGroup();

    QMetaObject::invokeMethod(this, [this](){
        emit sizeHintChanged(QModelIndex{});
    }, Qt::QueuedConnection);
}

void FileCardDelegate::indecesToVerify(QSet<QPersistentModelIndex> indeces) {

    QSet<QPersistentModelIndex> verifiedIndices;

    for (QPersistentModelIndex pIndex : indeces) {

        QFileInfo fileMetadata = pIndex.data(Qt::UserRole + 1).value<QFileInfoList>().first();

        if (fileNameToPixmapCache.contains(fileMetadata.fileName()) &&
            fileNameToPixmapCache.value(fileMetadata.fileName()).height() == std::trunc(cardWidth * cardRatio)) {

            continue;
        }
        verifiedIndices.insert(pIndex);
    }

    QMetaObject::invokeMethod(this, [this, verifiedIndices](){
        emit indecesToRender(verifiedIndices);
    }, Qt::QueuedConnection);
}

void FileCardDelegate::cacheRenderedItem(QPersistentModelIndex index, QPixmap pixmap){

    QFileInfo fileMetadata = index.data(Qt::UserRole + 1).value<QFileInfoList>().first();
    bool isEmpty = fileNameToPixmapCache.value(fileMetadata.fileName()).isNull() ? true : false;
    fileNameToPixmapCache.insert(fileMetadata.fileName(), pixmap);

    QMetaObject::invokeMethod(this, [this, index, isEmpty]() {

        opacityStore[index] = 0.0;
        emit sizeHintChanged(index);
        emit pixmapCached(index, isEmpty);
    }, Qt::QueuedConnection);
}














