#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QCheckBox>
#include <QPushButton>

/**
 * @brief The SettingsDialog class - a dialog displaying settings that
 * can be configured for the application
 */
class SettingsDialog : public QDialog {
    Q_OBJECT
    public:
        explicit SettingsDialog(QWidget *parent);

        /**
         * @brief reset - hard reset settings
         */
        void reset();

    private:
        QLineEdit *swapTimingLnEdt;
        QLineEdit *previewAmountLnEdt;
        QLineEdit *cardRatioLnEdit;
        QCheckBox *saveDirChkBox;
        QCheckBox *showEmptyDirChkBox;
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
         * @brief hardResetSettings - writes default values to settings
         */
        void hardResetSettings();

        /**
         * @brief softResetSettings - displays default settings for dialog
         */
        void softResetSettings();

        /**
         * @brief MINPREVIEWAMOUNT - amount of previews needs to be at least 2
         */
        int MINPREVIEWAMOUNT = 2;

    signals:
        /**
         * @brief success - emitted on settings write success
         * @param msg - message to send
         */
        void success(const QString msg);

        /**
         * @brief settingsChanged - emitted on settings change
         */
        void settingsChanged();
};

#endif // SETTINGSDIALOG_H
