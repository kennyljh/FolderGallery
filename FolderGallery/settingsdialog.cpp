#include "settingsdialog.h"

#include <QWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QSettings>
#include <QFrame>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QIntValidator>
#include <QFont>
#include <QMoveEvent>

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog(parent) {

    setWindowTitle("Settings");

    mainLayout = new QVBoxLayout(this);

        cardTimingFrame = new QFrame(this);
        cardTimingLayout = new QHBoxLayout(cardTimingFrame);

            cardTimingLabel = new QLabel("Card swap timing (ms):", cardTimingFrame);
            cardTimingLnEdt = new QLineEdit(cardTimingFrame);
            QIntValidator *timeValidator = new QIntValidator(100, INT_MAX, cardTimingLnEdt);
            cardTimingLnEdt->setValidator(timeValidator);
            connect(cardTimingLnEdt, &QLineEdit::textEdited,
                        this, &SettingsDialog::requireApplicationRestart);

        cardTimingLayout->addWidget(cardTimingLabel);
        cardTimingLayout->addWidget(cardTimingLnEdt);

        cardSizesLabel = new QLabel("Card Sizes (pixels)");

        cardSizesFrame = new QFrame(this);
        cardSizesLayout = new QGridLayout(cardSizesFrame);

            QIntValidator *viewTypeValidator = new QIntValidator(1, INT_MAX, cardTimingLnEdt);
            smallLabel = new QLabel("Small:", cardSizesFrame);
            smallLnEdt = new QLineEdit(cardSizesFrame);
            smallLnEdt->setValidator(viewTypeValidator);
            connect(smallLnEdt, &QLineEdit::textEdited,
                        this, &SettingsDialog::requireApplicationRestart);

            mediumLabel = new QLabel("Medium:", cardSizesFrame);
            mediumLnEdt = new QLineEdit(cardSizesFrame);
            mediumLnEdt->setValidator(viewTypeValidator);
            connect(mediumLnEdt, &QLineEdit::textEdited,
                        this, &SettingsDialog::requireApplicationRestart);

            largeLabel = new QLabel("Large:", cardSizesFrame);
            largeLnEdt = new QLineEdit(cardSizesFrame);
            largeLnEdt->setValidator(viewTypeValidator);
            connect(largeLnEdt, &QLineEdit::textEdited,
                        this, &SettingsDialog::requireApplicationRestart);

            vLargeLabel = new QLabel("V. Large:", cardSizesFrame);
            vLargeLnEdt = new QLineEdit(cardSizesFrame);
            vLargeLnEdt->setValidator(viewTypeValidator);
            connect(vLargeLnEdt, &QLineEdit::textEdited,
                        this, &SettingsDialog::requireApplicationRestart);

        cardSizesLayout->addWidget(smallLabel, 0, 0);
        cardSizesLayout->addWidget(smallLnEdt, 0, 1);
        cardSizesLayout->addWidget(mediumLabel, 1, 0);
        cardSizesLayout->addWidget(mediumLnEdt, 1, 1);
        cardSizesLayout->addWidget(largeLabel, 2, 0);
        cardSizesLayout->addWidget(largeLnEdt, 2, 1);
        cardSizesLayout->addWidget(vLargeLabel, 3, 0);
        cardSizesLayout->addWidget(vLargeLnEdt, 3, 1);

        saveLastDirChkBox = new QCheckBox("Save Last Used Directory", this);

        QFont font12Itl;
        font12Itl.setItalic(true);
        font12Itl.setPointSize(9);
        messageLabel = new QLabel(this);
        messageLabel->setFont(font12Itl);
        messageLabel->setHidden(true);

        buttonsFrame = new QFrame(this);
        buttonsLayout = new QHBoxLayout(buttonsFrame);

            defaultSettingsBtn = new QPushButton("Default", buttonsFrame);
            defaultSettingsBtn->setFocusPolicy(Qt::NoFocus);
            connect(defaultSettingsBtn, &QPushButton::clicked,
                        this, &SettingsDialog::defaultSettingsClicked);

            saveSettingsBtn = new QPushButton("Save", buttonsFrame);
            connect(saveSettingsBtn, &QPushButton::clicked,
                        this, &SettingsDialog::writeSettings);

        buttonsLayout->addStretch();
        buttonsLayout->addWidget(defaultSettingsBtn);
        buttonsLayout->addWidget(saveSettingsBtn);

    mainLayout->addWidget(cardTimingFrame);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(cardSizesLabel, 0, Qt::AlignHCenter);
    mainLayout->addWidget(cardSizesFrame);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(saveLastDirChkBox);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(messageLabel, 0, Qt::AlignHCenter);
    mainLayout->addWidget(buttonsFrame);

    readSettings();
}

void SettingsDialog::readSettings(){

    QSettings settings(QSettings::UserScope,
                        "UseSoft",
                        "Folder Gallery");

    settings.beginGroup("SettingsDialog");

    const int cardTiming = settings.value("cardTiming", 2500).toInt();
    cardTimingLnEdt->setText(QString::number(cardTiming));

    const int smallViewSize = settings.value("smallViewSize", 90).toInt();
    smallLnEdt->setText(QString::number(smallViewSize));

    const int mediumViewSize = settings.value("mediumViewSize", 135).toInt();
    mediumLnEdt->setText(QString::number(mediumViewSize));

    const int largeViewSize = settings.value("largeViewSize", 210).toInt();
    largeLnEdt->setText(QString::number(largeViewSize));

    const int vLargeViewSize = settings.value("vLargeViewSize", 340).toInt();
    vLargeLnEdt->setText(QString::number(vLargeViewSize));

    const bool saveLastDirState = settings.value("saveLastDir", false).toBool();
    saveLastDirChkBox->setChecked(saveLastDirState);

    settings.endGroup();
}

void SettingsDialog::showMessage(const QString &msg){

    messageLabel->setText(msg);
    messageLabel->setHidden(false);
}

void SettingsDialog::writeSettings(){

    if (!cardTimingLnEdt->hasAcceptableInput() ||
        !smallLnEdt->hasAcceptableInput() ||
        !mediumLnEdt->hasAcceptableInput() ||
        !largeLnEdt->hasAcceptableInput() ||
        !vLargeLnEdt->hasAcceptableInput()){

        showMessage("Some fields contain invalid inputs");
    }

    QSettings settings(QSettings::UserScope,
                        "UseSoft",
                        "Folder Gallery");

    settings.beginGroup("SettingsDialog");

    settings.setValue("cardTiming", cardTimingLnEdt->text());

    settings.setValue("smallViewSize", smallLnEdt->text());
    settings.setValue("mediumViewSize", mediumLnEdt->text());
    settings.setValue("largeViewSize", largeLnEdt->text());
    settings.setValue("vLargeViewSize", vLargeLnEdt->text());

    settings.setValue("saveLastDir", saveLastDirChkBox->checkState());

    settings.endGroup();

    this->accept();
}

void SettingsDialog::defaultSettingsClicked(){

    cardTimingLnEdt->setText("2500");
    smallLnEdt->setText("90");
    mediumLnEdt->setText("135");
    largeLnEdt->setText("210");
    vLargeLnEdt->setText("340");
    saveLastDirChkBox->setChecked(false);
}

void SettingsDialog::requireApplicationRestart(){

    showMessage("*Some changes require application restart");
}
