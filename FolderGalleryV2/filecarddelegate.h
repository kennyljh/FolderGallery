#ifndef FILECARDDELEGATE_H
#define FILECARDDELEGATE_H

#include <QStyledItemDelegate>

/**
 * @brief The FileCardDelegate class - responsible for deciding the appearance of
 * file items in the view
 */
class FileCardDelegate : public QStyledItemDelegate {
    Q_OBJECT
    public:
        explicit FileCardDelegate(QWidget *parent = nullptr);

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
        int cardWidth;

        float cardRatio;

        // padding for pixmap and name
        int PADDING = 10;

        // padding between pixmap and name
        int PIXMAPNAMEPADDING = 10;

        // placeholder image for unrendered folder pixmaps
        QPixmap placeholder = QPixmap(":/icons/logo.png").scaled(
                                QSize(64, 64), Qt::KeepAspectRatio);

        /**
         * @brief fileNameToPixmapCache - caches pixmaps associated
         * with its file name
         */
        QHash<QString, QPixmap> fileNameToPixmapCache;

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

    private slots:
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

};

#endif // FILECARDDELEGATE_H
