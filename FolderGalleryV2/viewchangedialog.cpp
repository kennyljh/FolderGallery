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
#include <QSettings>
#include <QMetaObject>
#include <QIntValidator>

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

                chkBox1 = new QCheckBox("Small", viewChangeFrame);
                chkBox2 = new QCheckBox("Medium", viewChangeFrame);
                chkBox3 = new QCheckBox("Large", viewChangeFrame);
                chkBox4 = new QCheckBox("V. Large", viewChangeFrame);

            sizeTypeBtnGrp->addButton(chkBox1, 1);
            sizeTypeBtnGrp->addButton(chkBox2, 2);
            sizeTypeBtnGrp->addButton(chkBox3, 3);
            sizeTypeBtnGrp->addButton(chkBox4, 4);

            QLabel *pixelValLabel = new QLabel("Pixel Value", viewChangeFrame);
            pixelValLabel->setAlignment(Qt::AlignCenter);

            intValidator = new QIntValidator(64, 999, this);

            lnEdt1 = new QLineEdit(viewChangeFrame);
            lnEdt1->setValidator(intValidator);
            lnEdt2 = new QLineEdit(viewChangeFrame);
            lnEdt2->setValidator(intValidator);
            lnEdt3 = new QLineEdit(viewChangeFrame);
            lnEdt3->setValidator(intValidator);
            lnEdt4 = new QLineEdit(viewChangeFrame);
            lnEdt4->setValidator(intValidator);

            idToCombo.insert(1, CheckBoxToLineEdit{chkBox1, lnEdt1});
            idToCombo.insert(2, CheckBoxToLineEdit{chkBox2, lnEdt2});
            idToCombo.insert(3, CheckBoxToLineEdit{chkBox3, lnEdt3});
            idToCombo.insert(4, CheckBoxToLineEdit{chkBox4, lnEdt4});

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
            connect(resetBtn, &QPushButton::clicked,
                        this, &ViewChangeDialog::softResetSettings);

            QFrame *space = new QFrame(buttonsFrame);

            confirmBtn = new QPushButton("Confirm", buttonsFrame);
            connect(confirmBtn, &QPushButton::clicked,
                        this, &ViewChangeDialog::writeSettings);

        buttonsLayout->addWidget(resetBtn, 0);
        buttonsLayout->addWidget(space, 1);
        buttonsLayout->addWidget(confirmBtn, 0);

    mainLayout->addWidget(viewChangeFrame, Qt::AlignCenter);
    mainLayout->addWidget(buttonsFrame, Qt::AlignCenter);

    mainFrame->adjustSize();
    this->setFixedSize(mainFrame->sizeHint());

    readSettings();
}

void ViewChangeDialog::reset() {

    hardResetSettings();
}

void ViewChangeDialog::writeSettings() {

    for (int id : idToCombo.keys()) {
        if (idToCombo.value(id).lineedit->text().toInt() < MINCARDWIDTH){
            idToCombo.value(id).lineedit->setText(QString::number(MINCARDWIDTH));
        }
    }

    QSettings settings;
    settings.beginGroup("settings");
    settings.setValue("selectedSizeId", sizeTypeBtnGrp->checkedId());
    settings.setValue("selectedSizeVal", idToCombo.value(sizeTypeBtnGrp->checkedId()).lineedit->text().toInt());
    settings.setValue("size1", lnEdt1->text().toInt());
    settings.setValue("size2", lnEdt2->text().toInt());
    settings.setValue("size3", lnEdt3->text().toInt());
    settings.setValue("size4", lnEdt4->text().toInt());
    settings.endGroup();

    QMetaObject::invokeMethod(this, [this](){

        emit success("Card view preferences successfully written.");
        emit settingsChanged();
        accept();
    }, Qt::QueuedConnection);

}

void ViewChangeDialog::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    lnEdt1->setText(settings.value("size1").toString());
    lnEdt2->setText(settings.value("size2").toString());
    lnEdt3->setText(settings.value("size3").toString());
    lnEdt4->setText(settings.value("size4").toString());
    idToCombo.value(settings.value("selectedSizeId").toInt()).checkbox->setChecked(true);
    settings.endGroup();
}

void ViewChangeDialog::hardResetSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    settings.setValue("selectedSizeId", 2);
    settings.setValue("selectedSizeVal", 135);
    settings.setValue("size1", 90);
    settings.setValue("size2", 135);
    settings.setValue("size3", 210);
    settings.setValue("size4", 340);
    settings.endGroup();
}

void ViewChangeDialog::softResetSettings() {

    lnEdt1->setText("90");
    lnEdt2->setText("135");
    lnEdt3->setText("210");
    lnEdt4->setText("340");
    chkBox2->setChecked(true);
}


















