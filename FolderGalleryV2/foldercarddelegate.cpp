#include "foldercarddelegate.h"
#include "previewworker.h"

#include <QStyledItemDelegate>
#include <QWidget>
#include <QSize>
#include <QPainter>
#include <QPixmap>
#include <QFileInfo>
#include <QRect>
#include <QFontMetrics>
#include <QMetaObject>
#include <QTimer>
#include <QThreadPool>
#include <QPersistentModelIndex>
#include <QElapsedTimer>
#include <QLinearGradient>
#include <QRectF>
#include <QVariantAnimation>

FolderCardDelegate::FolderCardDelegate(QWidget *parent) : QStyledItemDelegate(parent) {

    previewTimer = new QTimer(this);
    previewTimer->setSingleShot(true);
    connect(previewTimer, &QTimer::timeout,
                this, [this](){
                    //qDebug() << "Preview threshold reached for" << previewCache.index.row();
                    PreviewWorker *worker = new PreviewWorker(previewCache.index);
                    connect(worker, &PreviewWorker::previewRendered,
                                this, &FolderCardDelegate::receiveRenderedPreviews);
                    connect(worker, &PreviewWorker::canDelete,
                                worker, &PreviewWorker::deleteLater);

                    QThreadPool::globalInstance()->start(worker);
                }
    );

    swapTimingTimer = new QTimer(this);
    swapTimingTimer->setSingleShot(true);
    connect(swapTimingTimer, &QTimer::timeout,
                this, [this](){
                    prepareNextPreview();
                }
    );

    connect(this, &FolderCardDelegate::pixmapCached,
                this, &FolderCardDelegate::applyOrSkipFade);
    connect(this, &FolderCardDelegate::previewChanged,
                this, &FolderCardDelegate::createProgressAnimation);

    readSettings();
}

QSize FolderCardDelegate::sizeHint(const QStyleOptionViewItem &option,
                                    const QModelIndex &index) const{

    QFontMetrics metrics(option.font);

    int totalHeight =
        PADDING +
        cardWidth * cardRatio +
        PIXMAPNAMEPADDING +
        metrics.height() +
        PADDING;

    return QSize(cardWidth + PADDING * 2, totalHeight);
}

void FolderCardDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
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

    // folder image preview confirmed
    if (index == QModelIndex(previewCache.index) && !previewCache.pixmaps.isEmpty()) {

        painter->setBrush(gradient);
        painter->setPen(Qt::NoPen);

        QRect shadowRect = imageRect;
        shadowRect.translate(PADDING / 2, PADDING / 2);

        // draw shadow
        painter->fillRect(shadowRect, gradient);

        // draw image
        painter->drawPixmap(imageRect, previewCache.pixmaps[previewCache.previewIndex]);
        //qDebug() << "Rendering preview (index, previewIndex):" << previewCache.index.row() << previewCache.previewIndex;

        QList<QRectF> rects = getProgressRects(
            itemRect, QFontMetrics(option.font).height(), previewCache.pixmaps.size()
        );

        // draw progress bars
        for (int i = 0; i < rects.size(); i++) {

            QRectF rect = rects[i];

            painter->setPen(Qt::SolidLine);
            painter->setPen(Qt::black);
            painter->setBrush(QColor(0, 0, 0, 150));
            painter->drawRect(rect);

            QRectF fillRect = rect;
            double fillRatio = 0.0;

            if (i < previewCache.previewIndex) {
                fillRatio = 1.0;
            }
            else if (i == previewCache.previewIndex) {
                fillRatio = progressBarVal;
            }

            fillRect.setWidth(rect.width() * fillRatio);

            if (fillRect.width() > 0) {

                painter->setBrush(QColor(Qt::white));
                painter->drawRect(fillRect);
            }
        }
    }
    // normal folder image render
    else {

        QFileInfo folderMetadata = index.data(Qt::UserRole).value<QFileInfo>();

        // add rendered image from cache
        if (folderNameToPixmapCache.contains(folderMetadata.fileName())) {

            painter->setBrush(gradient);
            painter->setPen(Qt::NoPen);

            QRect shadowRect = imageRect;
            shadowRect.translate(PADDING / 2, PADDING / 2);

            painter->setOpacity(opacityStore.value(QPersistentModelIndex(index), 1.0));

            painter->fillRect(shadowRect, gradient);

            painter->drawPixmap(imageRect, folderNameToPixmapCache.value(folderMetadata.fileName()));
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

        painter->setOpacity(1.0);
        painter->setPen(option.palette.color(QPalette::Text));
        painter->drawText(nameRect, Qt::AlignCenter, elided);
    }
    painter->restore();
}

void FolderCardDelegate::resetPreviewCache() {

    previewCache.index = QPersistentModelIndex();
    previewCache.pixmaps.clear();
    previewCache.previewIndex = 0;
}

QList<QRectF> FolderCardDelegate::getProgressRects(QRect itemRect, int height, int previewSize) const {

    int rectLimit = previewSize < cardPreviewAmount ? previewSize : cardPreviewAmount;

    QList<QRectF> rects;

    double totalWidth = itemRect.width() - PADDING * 2;
    double segmentWidth = totalWidth / rectLimit * 1.0;

    for (int i = 0; i < rectLimit; i++) {

        QRectF rect(
            itemRect.x() + i * segmentWidth + PADDING,
            itemRect.y() + itemRect.height() - PADDING - height + height / 4,
            segmentWidth,
            height / 2
        );
        rects.append(rect);
    }
    return rects;
}

void FolderCardDelegate::createFadeAnimation(QPersistentModelIndex index, int duration) {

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

void FolderCardDelegate::createProgressAnimation(QPersistentModelIndex index) {

    // prevents new progress bar from "popping" with 1.0 value
    progressBarVal = 0.0;

    QVariantAnimation *progress = new QVariantAnimation(this);
    progress->setDuration(swapTiming);
    progress->setStartValue(0.0);
    progress->setEndValue(1.0);

    connect(progress, &QVariantAnimation::valueChanged,
                this, [this, index](const QVariant &value){
                    progressBarVal = value.toDouble();
                    emit indexUpdated(index);
                }
    );

    progress->start(QVariantAnimation::DeleteWhenStopped);
}

void FolderCardDelegate::prepareNextPreview() {

    if (previewCache.pixmaps.isEmpty()) return;

    previewCache.previewIndex++;
    if (previewCache.previewIndex > previewCache.pixmaps.size() - 1) previewCache.previewIndex = 0;

    QMetaObject::invokeMethod(this, [this](){
        emit previewChanged(previewCache.index);
    }, Qt::QueuedConnection);

    swapTimingTimer->start(swapTiming);
}

void FolderCardDelegate::applyOrSkipFade(QPersistentModelIndex index, bool previouslyEmpty) {

    if (previouslyEmpty) {
        createFadeAnimation(index, FADEDURATION);
    }
    else {
        QMetaObject::invokeMethod(this, [this, index](){
            emit indexUpdated(index);
        }, Qt::QueuedConnection);
    }
}

void FolderCardDelegate::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    cardWidth = settings.value("selectedSizeVal").toInt();
    cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    swapTiming = settings.value("cardSwapTiming").toInt();
    cardPreviewAmount = settings.value("cardPreviewAmount").toInt();
    settings.endGroup();

    QMetaObject::invokeMethod(this, [this](){
        emit sizeHintChanged(QModelIndex{});
    }, Qt::QueuedConnection);
}

void FolderCardDelegate::indecesToVerify(QSet<QPersistentModelIndex> indeces) {

    QSet<QPersistentModelIndex> verifiedIndices;

    for (QPersistentModelIndex pIndex : indeces) {

        QFileInfo folderMetadata = pIndex.data(Qt::UserRole).value<QFileInfo>();

        if (folderNameToPixmapCache.contains(folderMetadata.fileName()) &&
            folderNameToPixmapCache.value(folderMetadata.fileName()).width() == cardWidth) {

            continue;
        }
        verifiedIndices.insert(pIndex);
    }

    QMetaObject::invokeMethod(this, [this, verifiedIndices](){
        emit indecesToRender(verifiedIndices);
    }, Qt::QueuedConnection);
}

void FolderCardDelegate::cacheRenderedItem(QPersistentModelIndex index, QPixmap pixmap){

    QFileInfo folderMetadata = index.data(Qt::UserRole).value<QFileInfo>();
    bool isEmpty = folderNameToPixmapCache.value(folderMetadata.fileName()).isNull() ? true : false;
    folderNameToPixmapCache.insert(folderMetadata.fileName(), pixmap);

    QMetaObject::invokeMethod(this, [this, index, isEmpty]() {
        emit pixmapCached(index, isEmpty);
    }, Qt::QueuedConnection);
}

void FolderCardDelegate::cardEntered(QPersistentModelIndex index) {

    //qDebug() << "Entered card" << index.row();
    emit indexUpdated(previewCache.index);
    resetPreviewCache();
    previewCache.index = index;
    previewTimer->start(PREVIEWTHRESHOLD);
}

void FolderCardDelegate::cardLeft() {

    //qDebug() << "Left card";
    QMetaObject::invokeMethod(this, [this](){
        emit indexUpdated(previewCache.index);
        resetPreviewCache();
    }, Qt::QueuedConnection);
}

void FolderCardDelegate::receiveRenderedPreviews(QPersistentModelIndex index, QList<QPixmap> pixmaps) {

    // check for stale preview renders
    if (previewCache.index == index) {

        previewCache.pixmaps = pixmaps;
        //qDebug() << "Rendered pixmaps" << previewCache.pixmaps.size();

        QMetaObject::invokeMethod(this, [this, index](){
            emit previewChanged(index);
            swapTimingTimer->start(swapTiming);
        }, Qt::QueuedConnection);
    }
}






