#ifndef VIEWCHANGEDIALOG_H
#define VIEWCHANGEDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QButtonGroup>
#include <QLineEdit>
#include <QPushButton>

class ViewChangeDialog : public QDialog {
    Q_OBJECT
    public:
        explicit ViewChangeDialog(QWidget *parent);

        void reset();

    private:
        QButtonGroup *sizeTypeBtnGrp;
        QLineEdit *lnEdt1;
        QLineEdit *lnEdt2;
        QLineEdit *lnEdt3;
        QLineEdit *lnEdt4;

        QPushButton *resetBtn;
        QPushButton *confirmBtn;

        void writeSettings();

        void hardResetSettings();

        void softResetSettings();
};

#endif // VIEWCHANGEDIALOG_H
