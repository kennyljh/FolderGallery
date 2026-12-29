#ifndef PREVIEWWORKER_H
#define PREVIEWWORKER_H

#include <QObject>
#include <QRunnable>
#include <QPersistentModelIndex>
#include <QPixmap>
#include <QList>

/**
 * @brief The PreviewWorker class - responsible for rendering preview images
 * of the requested model index and informing completion
 */
class PreviewWorker : public QObject, public QRunnable {
    Q_OBJECT
    public:
        explicit PreviewWorker(QPersistentModelIndex index, QWidget *parent = nullptr);

    private:
        int cardWidth, cardRenderAmount;

        float cardRatio;

        /**
         * @brief run - renders preview images based on preferences
         */
        void run() override;

        /**
         * @brief previewIndex - copy of previewIndex to be rendered
         */
        QPersistentModelIndex previewIndex;

        /**
         * @brief calculateIndeces - calculates which files
         * in the list require rendering based on cardRenderAmount
         * @return
         */
        QList<int> calculateIndeces(int listLength);

    signals:
        /**
         * @brief previewRendered - emitted when preview images for model index
         * is rendered
         * @param index - given model index
         * @param pixmaps - rendered pixmaps
         */
        void previewRendered(QPersistentModelIndex index, QList<QPixmap> pixmaps);

        /**
         * @brief canDelete - emitted when safe to delete
         */
        void canDelete();

    private slots:
        /**
         * @brief readSettings - read settings for card size and preview amount
         * preferences
         */
        void readSettings();
};

#endif // PREVIEWWORKER_H
