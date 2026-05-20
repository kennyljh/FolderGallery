#include "settingsdialog.h"

#include <QWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QSettings>
#include <QFrame>

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog(parent) {

    setWindowTitle("Settings");
    mainLayout = new QVBoxLayout(this);

        saveLastDirChkBox = new QCheckBox("Save Last Used Directory", this);
        saveSettingsBtn = new QPushButton("Save", this);
        connect(saveSettingsBtn, &QPushButton::clicked,
                    this, &SettingsDialog::writeSettings);

    mainLayout->addWidget(saveLastDirChkBox);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(saveSettingsBtn, 0, Qt::AlignRight);

    readSettings();
}

void SettingsDialog::readSettings(){

    QSettings settings(QSettings::UserScope,
                        "UseSoft",
                        "Folder Gallery");

    settings.beginGroup("SettingsDialog");

    const bool saveLastDirState = settings.value("saveLastDir").toBool();
    saveLastDirChkBox->setChecked(saveLastDirState);

    settings.endGroup();
}

void SettingsDialog::writeSettings(){

    QSettings settings(QSettings::UserScope,
                        "UseSoft",
                        "Folder Gallery");

    settings.beginGroup("SettingsDialog");

    settings.setValue("saveLastDir", saveLastDirChkBox->checkState());

    settings.endGroup();

    this->accept();
}