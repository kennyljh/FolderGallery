#ifndef FOLDERCARDDELEGATE_H
#define FOLDERCARDDELEGATE_H

#include <QStyledItemDelegate>
#include <QWidget>
#include <QSettings>
#include <QPixmap>

class FolderCardDelegate : public QStyledItemDelegate {
    Q_OBJECT

    // TODO - remove
    int IMAGEWIDTH = 135;

    // padding for pixmap and name
    int PADDING = 5;

    // padding between pixmap and name
    int PIXMAPNAMEPADDING = 10;

    public:
        explicit FolderCardDelegate(QWidget *parent = nullptr);

        QSize sizeHint(const QStyleOptionViewItem &option,
                        const QModelIndex &index) const override;

        void paint(QPainter *painter, const QStyleOptionViewItem &option,
                    const QModelIndex &index) const override;

    private:
        // placeholder image for unrendered folder pixmaps
        QPixmap placeholder = QPixmap(":/icons/logo.png").scaled(
                                QSize(64, 64), Qt::KeepAspectRatio);
};

#endif // FOLDERCARDDELEGATE_H
