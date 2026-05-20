#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>

class SettingsDialog : public QDialog{
    Q_OBJECT
    public:
        explicit SettingsDialog(QWidget *parent);

    private:
        QVBoxLayout *mainLayout;
        QCheckBox *saveLastDirChkBox;
        QPushButton *saveSettingsBtn;

        // todo - allow changing of ratios?

       void readSettings();

    private slots:
        void writeSettings();
};

#endif // SETTINGSDIALOG_H






