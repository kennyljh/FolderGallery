#include "filterdialog.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QLabel>

FilterDialog::FilterDialog(QWidget *parent) : QDialog (parent) {

    setWindowTitle("Filter");

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *filterFrame = new QFrame(mainFrame);
        filterLayout = new QGridLayout(filterFrame);
        filterLayout->setColumnStretch(0, 1);
        filterLayout->setColumnStretch(1, 0);
        filterLayout->setColumnStretch(2, 1);

            filterByNameBtn = new QPushButton(getNameFilterText(), filterFrame);

            filterByDateBtn = new QPushButton(getDateFilterText(), filterFrame);

            filterByNameBtn->setMinimumWidth(filterByDateBtn->width());
            filterByDateBtn->setMinimumWidth(filterByNameBtn->width());

            selectedFilterHLine = new QFrame(filterFrame);
            selectedFilterHLine->setFrameStyle(QFrame::HLine);

            nameFilterLnEdt = new QLineEdit(filterFrame);
            nameFilterLnEdt->setPlaceholderText("Filter by name");
            nameFilterLnEdt->setAlignment(Qt::AlignHCenter);

            startDateEdt = new QDateEdit(filterFrame);
            startDateEdt->setDisplayFormat("MM/dd/yyyy");
            startDateEdt->setButtonSymbols(QDateEdit::NoButtons);

            QLabel *hLinelabel = new QLabel("-");

            endDateEdt = new QDateEdit(filterFrame);
            endDateEdt->setDisplayFormat("MM/dd/yyyy");
            endDateEdt->setButtonSymbols(QDateEdit::NoButtons);

        filterLayout->addWidget(filterByNameBtn, 0, 0);
        filterLayout->addWidget(filterByDateBtn, 0, 2);
        filterLayout->addWidget(selectedFilterHLine, 1, 0);
        filterLayout->addWidget(nameFilterLnEdt, 2, 0, 1, 3);
        filterLayout->addWidget(startDateEdt, 3, 0);
        filterLayout->addWidget(hLinelabel, 3, 1);
        filterLayout->addWidget(endDateEdt, 3, 2);

        QFrame *buttonsFrame = new QFrame(mainFrame);
        QHBoxLayout *buttonsLayout = new QHBoxLayout(buttonsFrame);

            resetBtn = new QPushButton("Reset", buttonsFrame);

            QFrame *space = new QFrame(buttonsFrame);

            filterBtn = new QPushButton("Filter", buttonsFrame);

        buttonsLayout->addWidget(resetBtn, 0);
        buttonsLayout->addWidget(space, 1);
        buttonsLayout->addWidget(filterBtn, 0);

    mainLayout->addWidget(filterFrame, Qt::AlignCenter);
    mainLayout->addWidget(buttonsFrame, Qt::AlignCenter);

    mainFrame->adjustSize();
    this->setFixedSize(mainFrame->sizeHint());
}

void FilterDialog::initDataToFilter(QFileInfoList list) {

    if (list.isEmpty()) {
        qDebug() << "Nothing to filter";
        return;
    }

    this->list = list;

    QDate startDate = list.first().birthTime().date();
    QDate endDate = list.first().birthTime().date();

    for (QFileInfo metadata : list) {

        QDate date = metadata.birthTime().date();

        if (date < startDate) startDate = date;
        if (date > endDate) endDate = date;
    }
    setStartDate(startDate);
    setEndDate(endDate);
}

QString FilterDialog::getNameFilterText() {

    return settings.nameAscend ? "A-Z" : "Z-A" ;
}

QString FilterDialog::getDateFilterText() {

    return settings.dateAscend ? "Date Created +" : "Date Created -";
}

void FilterDialog::setStartDate(QDate date) {

    settings.startDate = date;
    startDateEdt->setDate(date);
    startDateEdt->setMinimumDate(date);
}

void FilterDialog::setEndDate(QDate date) {

    settings.endDate = date;
    endDateEdt->setDate(date);
    endDateEdt->setMaximumDate(date);
}












