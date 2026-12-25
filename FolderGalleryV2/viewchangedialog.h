#ifndef VIEWCHANGEDIALOG_H
#define VIEWCHANGEDIALOG_H

#include <QWidget>
#include <QDialog>
#include <QButtonGroup>
#include <QLineEdit>

class ViewChangeDialog : public QDialog {
    public:
        explicit ViewChangeDialog(QWidget *parent);

    private:
        QButtonGroup *sizeTypeBtnGrp;
        QLineEdit *lnEdt1;
        QLineEdit *lnEdt2;
        QLineEdit *lnEdt3;
        QLineEdit *lnEdt4;

};

#endif // VIEWCHANGEDIALOG_H
