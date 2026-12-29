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
#include <QGridLayout>

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog (parent) {

    setWindowTitle("Settings");

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *userInputFrame = new QFrame(mainFrame);
        QGridLayout *userInputLayout = new QGridLayout(userInputFrame);
        userInputLayout->setHorizontalSpacing(10);

            QLabel *cardSwapLabel = new QLabel("Card swap timing (ms)", userInputFrame);
            swapTimingLnEdt = new QLineEdit(userInputFrame);

            QLabel *previewAmountLabel = new QLabel("Card preview amount", userInputFrame);
            previewAmountLnEdt = new QLineEdit(userInputFrame);

            QLabel *cardRatioLabel = new QLabel("Card width-to-height ratio", userInputFrame);
            QLabel *widthLabel = new QLabel("1 :", userInputFrame);
            cardRatioLnEdit = new QLineEdit(userInputFrame);
            cardRatioLnEdit->setMaxLength(5);

        userInputLayout->addWidget(cardSwapLabel, 0, 0);
        userInputLayout->addWidget(swapTimingLnEdt, 0, 2);
        userInputLayout->addWidget(previewAmountLabel, 1, 0);
        userInputLayout->addWidget(previewAmountLnEdt, 1, 2);
        userInputLayout->addWidget(cardRatioLabel, 2, 0);
        userInputLayout->addWidget(widthLabel, 2, 1);
        userInputLayout->addWidget(cardRatioLnEdit, 2, 2);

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

    mainLayout->addWidget(userInputFrame, Qt::AlignCenter);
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

    int previewAmount = previewAmountLnEdt->text().toInt();
    if (previewAmount < MINPREVIEWAMOUNT) previewAmount = MINPREVIEWAMOUNT;
    settings.setValue("cardPreviewAmount", previewAmount);

    settings.setValue("cardRatio", cardRatioLnEdit->text());
    settings.setValue("saveDirCheck", saveDirChkBox->isChecked());
    settings.setValue("showEmptyDir", showEmptyDirChkBox->isChecked());
    settings.endGroup();

    QMetaObject::invokeMethod(this, [this](){

        emit success("Settings successfully written.");
        emit settingsChanged();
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










