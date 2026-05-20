#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QLabel>

class SettingsDialog : public QDialog{
    Q_OBJECT
    public:
        explicit SettingsDialog(QWidget *parent);

    private:
        QVBoxLayout *mainLayout;
        QCheckBox *saveLastDirChkBox;

        // todo - allow changing of ratios?

        void readSettings();

        void writeSettings();
};

#endif // SETTINGSDIALOG_H






