#include "settingsdialog.h"

#include <QWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QSettings>

SettingsDialog::SettingsDialog(QWidget *parent) : QDialog(parent) {

    mainLayout = new QVBoxLayout(this);
        saveLastDirChkBox = new QCheckBox("Save Last Used Directory", this);
    mainLayout->addWidget(saveLastDirChkBox);
}

void SettingsDialog::readSettings(){

}

void SettingsDialog::writeSettings(){

}