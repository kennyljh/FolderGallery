#ifndef FILECARD_H
#define FILECARD_H

#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QLabel>
#include <QIcon>
#include <QFileInfo>
#include <guiutil.h>

class FileCard : public QFrame{
    Q_OBJECT
    public:
        explicit FileCard(QFileInfo &fileInfo, int &width,
                            QPixmap &pix, QWidget *parent);

        /**
         * @brief getFileInfo - retrieves QFileInfo of
         * associated filecard
         * @return
         */
        QFileInfo getFileInfo();

    private:
        QFileInfo fileInfo;

        GUIUtil guiUtil;

        QVBoxLayout *mainLayout;
        QLabel *imageLabel;
        QLabel *nameLabel;
};

#endif // FILECARD_H
