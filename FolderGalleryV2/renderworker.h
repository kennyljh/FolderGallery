#ifndef RENDERWORKER_H
#define RENDERWORKER_H

#include <QRunnable>
#include <QQueue>
#include <QPersistentModelIndex>
#include <QPixmap>
#include <QSet>

class RenderWorker : public QRunnable{
    public:
        explicit RenderWorker(QSet<QPersistentModelIndex> indeces);

        /**
         * @brief run - renders the pixmap and signals when ready
         */
        void run() override;

        int imageWidth;

        int cardRatio;

    private:
        QQueue<QPersistentModelIndex> renderQueue;

    signals:
        /**
         * @brief renderItemReady - emitted when an item is rendered and
         * can be stored in the delegate's cache
         * @param index
         * @param pixmap
         */
        void renderItemReady(QPersistentModelIndex index, QPixmap pixmap);

    public slots:
        /**
         * @brief readSettings - read settings for view or application
         * changes
         */
        void readSettings();


};

#endif // RENDERWORKER_H
