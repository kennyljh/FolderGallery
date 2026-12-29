#ifndef FILEWORKER_H
#define FILEWORKER_H

#include <QObject>
#include <QRunnable>
#include <QPersistentModelIndex>
#include <QPixmap>
#include <QSet>
#include <QWidget>

/**
 * @brief The FileWorker class - responsible for rendering requested item indices
 * for files and informing item caching on completion
 */
class FileWorker : public QObject, public QRunnable {
    Q_OBJECT
    public:
        explicit FileWorker(QSet<QPersistentModelIndex> indeces, QWidget *parent = nullptr);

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

#endif // FILEWORKER_H
