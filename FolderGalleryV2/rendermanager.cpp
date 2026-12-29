#include "rendermanager.h"
#include "renderworker.h"
#include "fileworker.h"

#include <QWidget>
#include <QListView>
#include <QRect>
#include <QTimer>
#include <QModelIndex>
#include <QPersistentModelIndex>
#include <QThreadPool>

RenderManager::RenderManager(QWidget *parent) : QObject(parent) {

    renderTimer = new QTimer(this);
    renderTimer->setSingleShot(true);

    connect(renderTimer, &QTimer::timeout, this, [this](){

        QSet<QPersistentModelIndex> freshIndeces = getVisibleIndexSet(view);
        QSet<QPersistentModelIndex> renderIndeces = freshIndeces.intersect(indexStore);

        if (!renderIndeces.isEmpty()) {
            emit verifyIndecesToRender(renderIndeces);
        }
    });
}

void RenderManager::initView(QListView *view) {

    this->view = view;
}

void RenderManager::setMode(RenderMode mode) {

    this->mode = mode;
}

QSet<QPersistentModelIndex> RenderManager::getVisibleIndexSet(QListView *view) {

    QRect viewportRect = view->viewport()->rect();
    QModelIndex modelIndex = view->indexAt(viewportRect.topLeft());

    if (!modelIndex.isValid()) {

        qDebug() << "No items in view";
        return {};
    }

    int row = modelIndex.row();
    QSet<QPersistentModelIndex> indeces;

    // model items are inserted based on row
    while (modelIndex.siblingAtRow(row).isValid()) {

        QModelIndex index = modelIndex.siblingAtRow(row);
        QRect itemRect = view->visualRect(index);

        if (!itemRect.intersects(viewportRect)) break;

        QPersistentModelIndex pIndex(index);

        if (!indeces.contains(pIndex)) indeces.insert(pIndex);

        row++;
    }
    return indeces;
}

void RenderManager::startRenderTimer() {

    if (!view) {

        qDebug() << "ListView not initialized through initView";
        return;
    }

    if (mode == NOMODE) {

        qDebug() << "Mode not selected";
        return;
    }

    indexStore = getVisibleIndexSet(view);
    renderTimer->start(VISIBILITYTHRESHOLD);
}

void RenderManager::confirmIndecesToRender(QSet<QPersistentModelIndex> indeces){

    switch (mode) {

        case FOLDERS: {
            RenderWorker *worker = new RenderWorker(indeces);
            connect(worker, &RenderWorker::submitRenderedItem,
                        this, &RenderManager::itemRendered);
            connect(worker, &RenderWorker::canDelete,
                        worker, &RenderWorker::deleteLater);

            QThreadPool::globalInstance()->start(worker);
            break;
        }
        case FILES: {
            FileWorker *worker = new FileWorker(indeces);
            connect(worker, &FileWorker::submitRenderedItem,
                        this, &RenderManager::itemRendered);
            connect(worker, &FileWorker::canDelete,
                        worker, &FileWorker::deleteLater);

            QThreadPool::globalInstance()->start(worker);
            break;
        }
        default:
            return;
    }
}

void RenderManager::itemRendered(QPersistentModelIndex index, QPixmap pixmap) {

    emit renderedItemReady(index, pixmap);
}


