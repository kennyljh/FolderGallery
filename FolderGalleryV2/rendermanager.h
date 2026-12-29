#ifndef RENDERMANAGER_H
#define RENDERMANAGER_H

#include <QListView>
#include <QSet>
#include <QPersistentModelIndex>
#include <QTimer>

/**
 * @brief The RenderManager class - responsible for deciding
 * which view item requires pixmap rendering
 */
class RenderManager : public QObject {
    Q_OBJECT
    public:
        explicit RenderManager(QWidget *parent = nullptr);

        /**
         * @brief initView - initializes the view to be managed by
         * the render manager
         * @param view - given QListView
         */
        void initView(QListView *view);

        /**
         * @brief The RenderMode enum - FOLDERS = rendering folders, FILES =
         * rendering files
         */
        enum RenderMode {
            NOMODE = -1,
            FOLDERS = 0,
            FILES = 1,
        };

        /**
         * @brief setMode - configures the manager to render based on folders
         * or files
         * @param mode - selected mode
         */
        void setMode(RenderMode mode);

    private:
        // current view
        QListView *view;

        // current mode
        RenderMode mode = NOMODE;

        /**
         * @brief VISIBILITYTHRESHOLD - time (ms) required for an item
         * to remain visible before becoming eligible for rendering
         */
        int VISIBILITYTHRESHOLD = 500;

        /**
         * @brief renderTimer - compares old and new model indexes after
         * timeout and signals the rendering of intersecting indeces
         */
        QTimer *renderTimer;

        /**
         * @brief indexStore - stores initial persistent model indeces
         */
        QSet<QPersistentModelIndex> indexStore;

        /**
         * @brief getVisibleIndexSet - returns persistent model indeces
         * that are visible in the given view
         * @param view - given QListView
         * @return - visible persistent model indeces
         */
        QSet<QPersistentModelIndex> getVisibleIndexSet(QListView *view);

    public slots:
        /**
         * @brief startRenderTimer - start the timer used for deciding
         * if an item is visible for long enough to qualify for
         * rendering
         */
        void startRenderTimer();

        /**
         * @brief confirmIndecesToRender - start a worker to render item
         * indeces confirmed by the delegate
         * @param indeces
         */
        void confirmIndecesToRender(QSet<QPersistentModelIndex> indeces);

        /**
         * @brief itemRendered - receives item rendered by worker and
         * informs the delegate for caching
         * @param index - model index of item
         * @param pixmap - rendered pixmap
         */
        void itemRendered(QPersistentModelIndex index, QPixmap pixmap);

    signals:
        /**
         * @brief verifyIndecesToRender - emitted to ask the delegate
         * on which indeces require rendering (missing or stale cache)
         * @param indeces
         */
        void verifyIndecesToRender(QSet<QPersistentModelIndex> indeces);

        /**
         * @brief renderedItemReady - emitted to ask the delegate to
         * cache rendered item
         * @param index - model index of item
         * @param pixmap - rendered pixmap
         */
        void renderedItemReady(QPersistentModelIndex index, QPixmap pixmap);
};

#endif // RENDERMANAGER_H
