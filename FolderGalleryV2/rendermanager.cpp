#include "rendermanager.h"

#include <QWidget>
#include <QListView>
#include <QRect>
#include <QTimer>
#include <QModelIndex>

RenderManager::RenderManager(QWidget *parent) : QObject(parent) {



}

void RenderManager::initView(QListView *view) {

    this->view = view;
}

QSet<QPersistentModelIndex> RenderManager::getVisibleIndex(QListView *view) {

    if (!view) {

        qDebug() << "ListView not initialized through initView";
        return {};
    }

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

void RenderManager::scrollBarMoved() {

    QSet<QPersistentModelIndex> indeces = getVisibleIndex(view);
    qDebug() << indeces.size() << "visible items";
}





