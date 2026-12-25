#include "viewchangedialog.h"

#include <QWidget>
#include <QDialog>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QButtonGroup>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>

ViewChangeDialog::ViewChangeDialog(QWidget *parent) : QDialog(parent) {

    setWindowTitle("View Change");

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *viewChangeFrame = new QFrame(mainFrame);
        viewChangeFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Plain);
        QHBoxLayout *viewChangeLayout = new QHBoxLayout(viewChangeFrame);

            QFrame *sizeTypeFrame = new QFrame(viewChangeFrame);
            QVBoxLayout *sizeTypeLayout = new QVBoxLayout(sizeTypeFrame);
            sizeTypeLayout->setSpacing(8);

                QLabel *sizeTypeLabel = new QLabel("Size Type", sizeTypeFrame);
                sizeTypeLabel->setAlignment(Qt::AlignRight);
                sizeTypeBtnGrp = new QButtonGroup(sizeTypeFrame);
                sizeTypeBtnGrp->setExclusive(true);

                    QCheckBox *chkBox1 = new QCheckBox("Small", sizeTypeFrame);
                    QCheckBox *chkBox2 = new QCheckBox("Medium", sizeTypeFrame);
                    QCheckBox *chkBox3 = new QCheckBox("Large", sizeTypeFrame);
                    QCheckBox *chkBox4 = new QCheckBox("V. Large", sizeTypeFrame);

                sizeTypeBtnGrp->addButton(chkBox1, 1);
                sizeTypeBtnGrp->addButton(chkBox2, 2);
                sizeTypeBtnGrp->addButton(chkBox3, 3);
                sizeTypeBtnGrp->addButton(chkBox4, 4);

            sizeTypeLayout->addWidget(sizeTypeLabel, Qt::AlignHCenter);
            sizeTypeLayout->addWidget(chkBox1, Qt::AlignHCenter);
            sizeTypeLayout->addWidget(chkBox2, Qt::AlignHCenter);
            sizeTypeLayout->addWidget(chkBox3, Qt::AlignHCenter);
            sizeTypeLayout->addWidget(chkBox4, Qt::AlignHCenter);

            QFrame *pixelValFrame = new QFrame(viewChangeFrame);
            QVBoxLayout *pixelValLayout = new QVBoxLayout(pixelValFrame);
            pixelValLayout->setSpacing(6);

                QLabel *pixelValLabel = new QLabel("Pixel Value", pixelValFrame);
                pixelValLabel->setAlignment(Qt::AlignCenter);
                lnEdt1 = new QLineEdit(pixelValFrame);
                lnEdt2 = new QLineEdit(pixelValFrame);
                lnEdt3 = new QLineEdit(pixelValFrame);
                lnEdt4 = new QLineEdit(pixelValFrame);

            pixelValLayout->addWidget(pixelValLabel, Qt::AlignHCenter);
            pixelValLayout->addWidget(lnEdt1, Qt::AlignHCenter);
            pixelValLayout->addWidget(lnEdt2, Qt::AlignHCenter);
            pixelValLayout->addWidget(lnEdt3, Qt::AlignHCenter);
            pixelValLayout->addWidget(lnEdt4, Qt::AlignHCenter);

        viewChangeLayout->addWidget(sizeTypeFrame);
        viewChangeLayout->addWidget(pixelValFrame);

        QFrame *buttonsFrame = new QFrame(mainFrame);
        QHBoxLayout *buttonsLayout = new QHBoxLayout(buttonsFrame);

            resetBtn = new QPushButton("Reset", buttonsFrame);
            resetBtn->setFocusPolicy(Qt::NoFocus);
            QFrame *space = new QFrame(buttonsFrame);
            confirmBtn = new QPushButton("Confirm", buttonsFrame);

        buttonsLayout->addWidget(resetBtn, 0);
        buttonsLayout->addWidget(space, 1);
        buttonsLayout->addWidget(confirmBtn, 0);

    mainLayout->addWidget(viewChangeFrame);
    mainLayout->addWidget(buttonsFrame);

    mainFrame->adjustSize();
    this->setFixedSize(mainFrame->sizeHint());
}




















