#ifndef VIEWCHANGEDIALOG_H
#define VIEWCHANGEDIALOG_H

#include <QDialog>
#include <QButtonGroup>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QMap>
#include <QIntValidator>

/**
 * @brief The ViewChangeDialog class - a dialog displaying preferences
 * relevant to modifying the views of cards
 */
class ViewChangeDialog : public QDialog {
    Q_OBJECT
    public:
        explicit ViewChangeDialog(QWidget *parent);

        /**
         * @brief reset - does a hard settings reset
         */
        void reset();

    private:
        QButtonGroup *sizeTypeBtnGrp;
        QCheckBox *chkBox1;
        QCheckBox *chkBox2;
        QCheckBox *chkBox3;
        QCheckBox *chkBox4;

        QIntValidator *intValidator;

        QLineEdit *lnEdt1;
        QLineEdit *lnEdt2;
        QLineEdit *lnEdt3;
        QLineEdit *lnEdt4;

        QPushButton *resetBtn;
        QPushButton *confirmBtn;

        int MINCARDWIDTH = 64;

        /**
         * @brief The CheckBoxToLineEdit class - links a checkbox pointer to its
         * corresponding lineedit pointer
         */
        struct CheckBoxToLineEdit {
            QCheckBox *checkbox;
            QLineEdit *lineedit;
        };

        /**
         * @brief idToCombo - maps ids to the checkbox/lineedit pointer combo
         */
        QMap<int, CheckBoxToLineEdit> idToCombo;

        /**
         * @brief writeView - write card view preferences to settings
         */
        void writeSettings();

        /**
         * @brief readView - read card view preferences from settings
         */
        void readSettings();

        /**
         * @brief hardResetView - writes default card view values
         * to settings
         */
        void hardResetSettings();

        /**
         * @brief softResetView - displays default card view settings
         */
        void softResetSettings();

    signals:
        /**
         * @brief success - emitted on successful card view preferences
         * write to settings
         * @param msg
         */
        void success(const QString msg);

        /**
         * @brief settingsChanged - emitted on settings change
         */
        void settingsChanged();
};

#endif // VIEWCHANGEDIALOG_H
