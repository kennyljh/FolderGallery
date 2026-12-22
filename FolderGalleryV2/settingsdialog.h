#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QWidget>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>

class SettingsDialog : public QDialog {
    Q_OBJECT
    public:
        explicit SettingsDialog(QWidget *parent);

    private:
        QLineEdit *swapTimingLnEdt;
        QLineEdit *previewAmountLnEdt;
        QLineEdit *cardRatioLnEdit;
        QCheckBox *saveDirChkBox;
        QPushButton *resetBtn;
        QPushButton *confirmBtn;
};

#endif // SETTINGSDIALOG_H
