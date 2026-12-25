#ifndef FOLDERCARDDELEGATE_H
#define FOLDERCARDDELEGATE_H

#include <QStyledItemDelegate>
#include <QWidget>

class FolderCardDelegate : public QStyledItemDelegate {
    Q_OBJECT
    public:
        explicit FolderCardDelegate(QWidget *parent = nullptr);

        QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;

        void paint(QPainter *painter, const QStyleOptionViewItem &option,
                    const QModelIndex &index) const override;
};

#endif // FOLDERCARDDELEGATE_H
