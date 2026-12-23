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

        /**
         * @brief reset - reset settings
         */
        void reset();

    private:
        QLineEdit *swapTimingLnEdt;
        QLineEdit *previewAmountLnEdt;
        QLineEdit *cardRatioLnEdit;
        QCheckBox *saveDirChkBox;
        QPushButton *resetBtn;
        QPushButton *confirmBtn;

        /**
         * @brief writeSettings - writes settings for user
         */
        void writeSettings();

        /**
         * @brief readSettings - reads settings for user
         */
        void readSettings();

        /**
         * @brief resetSettings - returns settings to default
         */
        void resetSettings();

    signals:
        /**
         * @brief success - emitted on settings write success
         * @param msg - message to send
         */
        void success(const QString msg);
};

#endif // SETTINGSDIALOG_H
