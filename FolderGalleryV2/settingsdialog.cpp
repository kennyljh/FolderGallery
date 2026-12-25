#include "settingsdialog.h"

#include <QWidget>
#include <QDialog>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QCheckBox>
#include <QMargins>
#include <QSettings>

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog (parent) {

    setWindowTitle("Settings");

    QMargins top(10, 10, 10, 2);
    QMargins mid(10, 2, 10, 2);
    QMargins bot(10, 2, 10, 10);

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *cardSwapFrame = new QFrame(mainFrame);
        QHBoxLayout *cardSwapLayout = new QHBoxLayout(cardSwapFrame);
        cardSwapLayout->setContentsMargins(top);

            QLabel *cardSwapLabel = new QLabel("Card swap timing (ms)", cardSwapFrame);
            swapTimingLnEdt = new QLineEdit(cardSwapFrame);

        cardSwapLayout->addWidget(cardSwapLabel, 1);
        cardSwapLayout->addWidget(swapTimingLnEdt, 0);

        QFrame *previewAmountFrame = new QFrame(mainFrame);
        QHBoxLayout *previewAmountLayout = new QHBoxLayout(previewAmountFrame);
        previewAmountLayout->setContentsMargins(mid);

            QLabel *previewAmountLabel = new QLabel("Card preview amount", previewAmountFrame);
            previewAmountLnEdt = new QLineEdit(previewAmountFrame);

        previewAmountLayout->addWidget(previewAmountLabel, 1);
        previewAmountLayout->addWidget(previewAmountLnEdt, 0);

        QFrame *cardRatioFrame = new QFrame(mainFrame);
        QHBoxLayout *cardRatioLayout = new QHBoxLayout(cardRatioFrame);
        cardRatioLayout->setContentsMargins(bot);

            QLabel *cardRatioLabel = new QLabel("Card width-to-height ratio", cardRatioFrame);
            QLabel *widthLabel = new QLabel("1 :", cardRatioFrame);
            cardRatioLnEdit = new QLineEdit(cardRatioFrame);
            cardRatioLnEdit->setMaxLength(5);

        cardRatioLayout->addWidget(cardRatioLabel, 1);
        cardRatioLayout->addWidget(widthLabel, 0);
        cardRatioLayout->addWidget(cardRatioLnEdit, 0);
        cardRatioLayout->setSpacing(10);

        QFrame *checkboxFrame = new QFrame(mainFrame);
        QVBoxLayout *checkboxLayout = new QVBoxLayout(checkboxFrame);

            saveDirChkBox = new QCheckBox("Save last directory", checkboxFrame);
            showEmptyDirChkBox = new QCheckBox("Show empty folders", checkboxFrame);

        checkboxLayout->addWidget(saveDirChkBox, Qt::AlignLeft);
        checkboxLayout->addWidget(showEmptyDirChkBox, Qt::AlignLeft);

        QFrame *buttonsFrame = new QFrame(mainFrame);
        QHBoxLayout *buttonsLayout = new QHBoxLayout(buttonsFrame);

            resetBtn = new QPushButton("Reset", buttonsFrame);
            connect(resetBtn, &QPushButton::clicked,
                        this, &SettingsDialog::softResetSettings);

            resetBtn->setFocusPolicy(Qt::NoFocus);
            QFrame *space = new QFrame(buttonsFrame);

            confirmBtn = new QPushButton("Confirm", buttonsFrame);
            connect(confirmBtn, &QPushButton::clicked,
                        this, &SettingsDialog::writeSettings);

        buttonsLayout->addWidget(resetBtn, 0);
        buttonsLayout->addWidget(space, 1);
        buttonsLayout->addWidget(confirmBtn, 0);

    mainLayout->addWidget(cardSwapFrame, Qt::AlignCenter);
    mainLayout->addWidget(previewAmountFrame, Qt::AlignCenter);
    mainLayout->addWidget(cardRatioFrame, Qt::AlignCenter);
    mainLayout->addWidget(checkboxFrame, Qt::AlignCenter);
    mainLayout->addWidget(buttonsFrame, Qt::AlignCenter);

    mainFrame->adjustSize();
    this->setFixedSize(mainFrame->sizeHint());

    readSettings();
}

void SettingsDialog::reset() {

    hardResetSettings();
}

void SettingsDialog::writeSettings() {

    QSettings settings;

    settings.beginGroup("settings");
    settings.setValue("cardSwapTiming", swapTimingLnEdt->text().toInt());
    settings.setValue("cardPreviewAmount", previewAmountLnEdt->text().toInt());
    settings.setValue("cardRatio", cardRatioLnEdit->text());
    settings.setValue("saveDirCheck", saveDirChkBox->isChecked());
    settings.setValue("showEmptyDir", showEmptyDirChkBox->isChecked());
    settings.endGroup();

    QMetaObject::invokeMethod(this, [this](){
        emit success("Settings succesfully written.");
        accept();
    }, Qt::QueuedConnection);
}

void SettingsDialog::readSettings() {

    QSettings settings;

    settings.beginGroup("settings");
    swapTimingLnEdt->setText(settings.value("cardSwapTiming").toString());
    previewAmountLnEdt->setText(settings.value("cardPreviewAmount").toString());
    cardRatioLnEdit->setText(settings.value("cardRatio").toString());
    saveDirChkBox->setChecked(settings.value("saveDirCheck").toBool());
    showEmptyDirChkBox->setChecked(settings.value("showEmptyDir").toBool());
    settings.endGroup();
}

void SettingsDialog::hardResetSettings() {

    QSettings settings;

    settings.beginGroup("settings");
    settings.setValue("cardSwapTiming", 2500);
    settings.setValue("cardPreviewAmount", 3);
    settings.setValue("cardRatio", "1.414");
    settings.setValue("saveDirCheck", true);
    settings.setValue("showEmptyDir", false);
    settings.endGroup();
}

void SettingsDialog::softResetSettings() {

    swapTimingLnEdt->setText("2500");
    previewAmountLnEdt->setText("3");
    cardRatioLnEdit->setText("1.414");
    saveDirChkBox->setChecked(true);
    showEmptyDirChkBox->setChecked(false);
}










