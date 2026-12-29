#ifndef FOLDERCARDDELEGATE_H
#define FOLDERCARDDELEGATE_H

#include <QStyledItemDelegate>
#include <QSettings>
#include <QPixmap>
#include <QHash>
#include <QPersistentModelIndex>
#include <QTimer>
#include <QElapsedTimer>

/**
 * @brief The FolderCardDelegate class - responsible for deciding the appearance
 * of folder items in the view
 */
class FolderCardDelegate : public QStyledItemDelegate {
    Q_OBJECT
    public:
        explicit FolderCardDelegate(QWidget *parent = nullptr);

        /**
         * @brief sizeHint - returns size of item
         * @param option - given style option
         * @param index - given item index
         * @return
         */
        QSize sizeHint(const QStyleOptionViewItem &option,
                        const QModelIndex &index) const override;

        /**
         * @brief paint - paints items based on implemented style
         * @param painter - given painter
         * @param option - given style option
         * @param index - given item index
         */
        void paint(QPainter *painter, const QStyleOptionViewItem &option,
                    const QModelIndex &index) const override;

    private:
        int cardWidth, swapTiming, cardPreviewAmount;

        float cardRatio;

        // padding for pixmap and name
        int PADDING = 10;

        // padding between pixmap and name
        int PIXMAPNAMEPADDING = 10;

        // placeholder image for unrendered folder pixmaps
        QPixmap placeholder = QPixmap(":/icons/logo.png").scaled(
                                QSize(64, 64), Qt::KeepAspectRatio);

        /**
         * @brief folderNameToPixmapCache - caches pixmaps associated
         * with its folder name
         */
        QHash<QString, QPixmap> folderNameToPixmapCache;

        /**
         * @brief The previewCache class - stores preview pixmaps associated
         * with the model index
         */
        struct previewCache {
            QPersistentModelIndex index;
            QList<QPixmap> pixmaps;
            int previewIndex;
        };

        previewCache previewCache;

        /**
         * @brief previewTimer - determines if mouse has hovered over item
         * for long enough to begin preview render
         */
        QTimer *previewTimer;

        /**
         * @brief PREVIEWTHRESHOLD - hover threshold over card before deciding
         * preview render
         */
        int PREVIEWTHRESHOLD = 500;

        /**
         * @brief resetPreviewCache - invalidates the model index, clears the
         * pixmap list, and resets previewIndex to 1
         */
        void resetPreviewCache();

        /**
         * @brief swapTimingTimer - determines when the next preview image
         * should be shown
         */
        QTimer *swapTimingTimer;

        /**
         * @brief getProgressRects - retrieves rects for preview progress
         * bar
         * @param itemRect - given QRect of the item
         * @param height - given height of the progress bar
         * @param previewSize - size of preview pixmap list
         * @return
         */
        QList<QRectF> getProgressRects(QRect itemRect, int height, int previewSize) const;

        /**
         * @brief opacityStore - stores the opacity values of items
         */
        QHash<QPersistentModelIndex, double> opacityStore;

        /**
         * @brief FADEDURATION - duration to item fade in
         */
        int FADEDURATION = 300;

        /**
         * @brief createFadeAnimation - create and starts fade in effect for
         * item
         * @param index - given model index
         * @param duration - given fade in duration
         */
        void createFadeAnimation(QPersistentModelIndex index, int duration);

        /**
         * @brief progressBarVal - progress bar paint ratio value
         */
        double progressBarVal;

        /**
         * @brief createProgressAnimation - creates and starts progress value
         * animation calculation
         * @param index - given model index
         */
        void createProgressAnimation(QPersistentModelIndex index);

    private slots:
        /**
         * @brief prepareNextPreview - called to increment preview index, signal
         * new progress bar animation and inform view to update
         */
        void prepareNextPreview();

        /**
         * @brief applyOrSkipFade - called to decide and apply fade only
         * if the cache was previously empty, otherwise do a normal
         * view update
         * @param index - given model index
         */
        void applyOrSkipFade(QPersistentModelIndex index, bool previouslyEmpty);

    public slots:
        /**
         * @brief readSettings - read settings for view or application
         * changes and emits sizeHintChanged
         */
        void readSettings();

        /**
         * @brief indecesToVerify - verifies which indeces need rendering
         * if missing from cache or is stale
         * @param indeces
         */
        void indecesToVerify(QSet<QPersistentModelIndex> indeces);

        /**
         * @brief cacheRenderedItem - save rendered pixmap for item index
         * in cache
         * @param index - given model index
         * @param pixmap - given rendered pixmap
         */
        void cacheRenderedItem(QPersistentModelIndex index, QPixmap pixmap);

        /**
         * @brief cardEntered - called when mouse enters a card
         * @param index
         */
        void cardEntered(QPersistentModelIndex index);

        /**
         * @brief cardLeft - called when mouse leaves any card
         */
        void cardLeft();

        /**
         * @brief receiveRenderedPreviews - called when preview rendering for model
         * index has completed
         * @param index - given model index
         * @param pixmaps - rendered previews
         */
        void receiveRenderedPreviews(QPersistentModelIndex index, QList<QPixmap> pixmaps);

    signals:
        /**
         * @brief indecesToRender - emitted to confirm indeces requiring
         * rendering
         * @param indeces
         */
        void indecesToRender(QSet<QPersistentModelIndex> indeces);

        /**
         * @brief indexUpdated - emitted to inform the view that an
         * item requires updating
         * @param index
         */
        void indexUpdated(QPersistentModelIndex index);

        /**
         * @brief pixmapCached - emitted when an item has cached a pixmap
         * @param index - given model index
         * @param previouslyEmpty - if the cache was previously empty
         */
        void pixmapCached(QPersistentModelIndex index, bool previouslyEmpty);

        /**
         * @brief previewChanged - emitted when the preview image has changed
         * @param index - given model index
         */
        void previewChanged(QPersistentModelIndex index);
};

#endif // FOLDERCARDDELEGATE_H
