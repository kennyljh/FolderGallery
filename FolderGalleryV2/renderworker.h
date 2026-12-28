#ifndef RENDERWORKER_H
#define RENDERWORKER_H

#include <QObject>
#include <QRunnable>
#include <QPersistentModelIndex>
#include <QPixmap>
#include <QSet>
#include <QWidget>

/**
 * @brief The RenderWorker class - responsible for rendering requested item
 * indices and informing item caching on completion
 */
class RenderWorker : public QObject, public QRunnable {
    Q_OBJECT
    public:
        explicit RenderWorker(QSet<QPersistentModelIndex> indeces, QWidget *parent = nullptr);

        /**
         * @brief run - renders the pixmap and signals when ready
         */
        void run() override;

        int cardWidth;

        float cardRatio;

    private:
        /**
         * @brief renderSet - store items requiring render
         */
        QSet<QPersistentModelIndex> renderSet;

    signals:
        /**
         * @brief submitRenderedItem - emitted when an item is rendered
         * @param index - model index if the item
         * @param pixmap - rendered pixmap
         */
        void submitRenderedItem(QPersistentModelIndex index, QPixmap pixmap);

        /**
         * @brief canDelete - emitted when the worker is safe to delete
         */
        void canDelete();

    public slots:
        /**
         * @brief readSettings - read settings for view or application
         * changes
         */
        void readSettings();
};

#endif // RENDERWORKER_H
