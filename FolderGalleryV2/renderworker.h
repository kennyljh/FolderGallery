#ifndef RENDERWORKER_H
#define RENDERWORKER_H

#include <QRunnable>
#include <QQueue>
#include <QPersistentModelIndex>
#include <QPixmap>

class RenderWorker : public QRunnable{
    public:
        explicit RenderWorker();

        void run() override;

    private:
        QQueue<QPersistentModelIndex> renderQueue;

    signals:
        void renderItemReady(QPersistentModelIndex index, QPixmap pixmap);

    public slots:
        /**
         * @brief newRenderItem - called when there is a new
         * render item to be added to the queue
         * @param index
         */
        void newRenderItem(QPersistentModelIndex index);
};

#endif // RENDERWORKER_H
