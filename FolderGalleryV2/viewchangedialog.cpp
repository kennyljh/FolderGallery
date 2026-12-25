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
#include <QGridLayout>

ViewChangeDialog::ViewChangeDialog(QWidget *parent) : QDialog(parent) {

    setWindowTitle("Change Card View");

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *viewChangeFrame = new QFrame(mainFrame);
        viewChangeFrame->setContentsMargins(10, 0, 10, 0);
        QGridLayout *viewChangeLayout = new QGridLayout(viewChangeFrame);
        viewChangeLayout->setHorizontalSpacing(25);
        viewChangeLayout->setVerticalSpacing(10);
        viewChangeLayout->setColumnStretch(0, 1);
        viewChangeLayout->setColumnStretch(1, 1);

            QLabel *sizeTypeLabel = new QLabel("Size Type", viewChangeFrame);
            sizeTypeLabel->setAlignment(Qt::AlignRight);
            sizeTypeBtnGrp = new QButtonGroup(viewChangeFrame);
            sizeTypeBtnGrp->setExclusive(true);

                QCheckBox *chkBox1 = new QCheckBox("Small", viewChangeFrame);
                QCheckBox *chkBox2 = new QCheckBox("Medium", viewChangeFrame);
                QCheckBox *chkBox3 = new QCheckBox("Large", viewChangeFrame);
                QCheckBox *chkBox4 = new QCheckBox("V. Large", viewChangeFrame);

            sizeTypeBtnGrp->addButton(chkBox1, 1);
            sizeTypeBtnGrp->addButton(chkBox2, 2);
            sizeTypeBtnGrp->addButton(chkBox3, 3);
            sizeTypeBtnGrp->addButton(chkBox4, 4);

            QLabel *pixelValLabel = new QLabel("Pixel Value", viewChangeFrame);
            pixelValLabel->setAlignment(Qt::AlignCenter);
            lnEdt1 = new QLineEdit(viewChangeFrame);
            lnEdt2 = new QLineEdit(viewChangeFrame);
            lnEdt3 = new QLineEdit(viewChangeFrame);
            lnEdt4 = new QLineEdit(viewChangeFrame);

        viewChangeLayout->addWidget(sizeTypeLabel, 0, 0);
        viewChangeLayout->addWidget(chkBox1, 1, 0);
        viewChangeLayout->addWidget(chkBox2, 2, 0);
        viewChangeLayout->addWidget(chkBox3, 3, 0);
        viewChangeLayout->addWidget(chkBox4, 4, 0);

        viewChangeLayout->addWidget(pixelValLabel, 0, 1);
        viewChangeLayout->addWidget(lnEdt1, 1, 1);
        viewChangeLayout->addWidget(lnEdt2, 2, 1);
        viewChangeLayout->addWidget(lnEdt3, 3, 1);
        viewChangeLayout->addWidget(lnEdt4, 4, 1);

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




















