#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QVBoxLayout>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QStringList>
#include <QGridLayout>
#include <QMoveEvent>

class SettingsDialog : public QDialog{
    Q_OBJECT
    public:
        explicit SettingsDialog(QWidget *parent);

    private:
        QVBoxLayout *mainLayout;

        QFrame *cardTimingFrame;
        QHBoxLayout *cardTimingLayout;
        QLabel *cardTimingLabel;
        QLineEdit *cardTimingLnEdt;

        QLabel *cardSizesLabel;
        QFrame *cardSizesFrame;
        QGridLayout *cardSizesLayout;
        QLabel *smallLabel;
        QLineEdit *smallLnEdt;
        QLabel *mediumLabel;
        QLineEdit *mediumLnEdt;
        QLabel *largeLabel;
        QLineEdit *largeLnEdt;
        QLabel *vLargeLabel;
        QLineEdit *vLargeLnEdt;

        QLabel *messageLabel;

        QFrame *buttonsFrame;
        QHBoxLayout *buttonsLayout;
        QPushButton *defaultSettingsBtn;
        QPushButton *saveSettingsBtn;

        QCheckBox *saveLastDirChkBox;

        /**
         * @brief readSettings - reads application settings
         */
        void readSettings();

        /**
         * @brief showMessage - sets QLabel to visible to
         * show desired message
         * @param msg
         */
        void showMessage(const QString &msg);

    private slots:
        /**
         * @brief writeSettings - writes application settings
         */
        void writeSettings();

        /**
         * @brief defaultSettingsClicked - reset application
         * settings to default
         */
        void defaultSettingsClicked();

        /**
         * @brief requireApplicationRestart - informs user that
         * an application restart is required for some changes
         * to take effect
         */
        void requireApplicationRestart();
};

#endif // SETTINGSDIALOG_H
