#ifndef RENDERMANAGER_H
#define RENDERMANAGER_H

#include <QListView>
#include <QSet>
#include <QPersistentModelIndex>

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

    private:
        QListView *view;

        /**
         * @brief indexStore - stores persistent model indeces
         */
        QSet<QPersistentModelIndex> indexStore;

        /**
         * @brief getVisibleIndex - returns persistent model indeces
         * that are visible in the given view
         * @param view
         * @return - visible persistent model indeces
         */
        QSet<QPersistentModelIndex> getVisibleIndex(QListView *view);

    public slots:
        void scrollBarMoved();

};

#endif // RENDERMANAGER_H
