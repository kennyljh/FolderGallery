#include "filterdialog.h"

#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QLabel>
#include <QThreadPool>
#include <QMap>

FilterDialog::FilterDialog(QWidget *parent) : QDialog (parent) {

    setWindowTitle("Filter");

    QFrame *mainFrame = new QFrame(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(mainFrame);

        QFrame *filterFrame = new QFrame(mainFrame);
        filterLayout = new QGridLayout(filterFrame);
        filterLayout->setColumnStretch(0, 1);
        filterLayout->setColumnStretch(1, 0);
        filterLayout->setColumnStretch(2, 1);

            sortByNameBtn = new QPushButton(getNameSortText(), filterFrame);
            connect(sortByNameBtn, &QPushButton::clicked,
                        this, &FilterDialog::nameSortSelected);

            sortByDateBtn = new QPushButton(getDateSortText(), filterFrame);
            connect(sortByDateBtn, &QPushButton::clicked,
                        this, &FilterDialog::dateSortSelected);

            sortByNameBtn->setMinimumWidth(sortByDateBtn->width());
            sortByDateBtn->setMinimumWidth(sortByNameBtn->width());

            selectedSortHLine = new QFrame(filterFrame);
            selectedSortHLine->setFrameStyle(QFrame::HLine);

            filterByNameLnEdt = new QLineEdit(filterFrame);
            filterByNameLnEdt->setPlaceholderText("Filter by name");
            filterByNameLnEdt->setAlignment(Qt::AlignHCenter);
            connect(filterByNameLnEdt, &QLineEdit::textChanged,
                        this, [this](){
                            emit filterByName(filterByNameLnEdt->text());
                        }
            );

        filterLayout->addWidget(sortByNameBtn, 0, 0);
        filterLayout->addWidget(sortByDateBtn, 0, 2);
        filterLayout->addWidget(selectedSortHLine, 1, 0);
        filterLayout->addWidget(filterByNameLnEdt, 2, 0, 1, 3);

        QFrame *buttonsFrame = new QFrame(mainFrame);
        QHBoxLayout *buttonsLayout = new QHBoxLayout(buttonsFrame);

            resetBtn = new QPushButton("Reset", buttonsFrame);
            resetBtn->setMaximumWidth(resetBtn->width());
            connect(resetBtn, &QPushButton::clicked,
                        this, &FilterDialog::reset);

        buttonsLayout->addWidget(resetBtn);

    mainLayout->addWidget(filterFrame, Qt::AlignCenter);
    mainLayout->addWidget(buttonsFrame, Qt::AlignCenter);

    mainFrame->adjustSize();
    this->setFixedSize(mainFrame->sizeHint());
}

QString FilterDialog::getNameSortText() {

    return settings.nameAscend ? "A-Z" : "Z-A" ;
}

QString FilterDialog::getDateSortText() {

    return settings.dateAscend ? "Date Created +" : "Date Created -";
}

void FilterDialog::nameSortSelected() {

    if (settings.sortByName) settings.nameAscend = !settings.nameAscend;
    settings.dateAscend = true;

    settings.sortByName = true;
    settings.sortByDate = false;

    sortByNameBtn->setText(getNameSortText());
    sortByDateBtn->setText(getDateSortText());

    filterLayout->addWidget(selectedSortHLine, 1, 0);

    QMetaObject::invokeMethod(this, [this](){
        emit sortByName(settings.nameAscend);
    }, Qt::QueuedConnection);
}

void FilterDialog::dateSortSelected() {

    if (settings.sortByDate) settings.dateAscend = !settings.dateAscend;
    settings.nameAscend = true;

    settings.sortByName = false;
    settings.sortByDate = true;

    sortByNameBtn->setText(getNameSortText());
    sortByDateBtn->setText(getDateSortText());

    filterLayout->addWidget(selectedSortHLine, 1, 2);

    QMetaObject::invokeMethod(this, [this](){
        emit sortByDate(settings.dateAscend);
    }, Qt::QueuedConnection);
}

void FilterDialog::reset() {

    settings.sortByName = true;
    settings.sortByDate = false;

    settings.dateAscend = true;
    settings.nameAscend = true;

    sortByNameBtn->setText(getNameSortText());
    sortByDateBtn->setText(getDateSortText());

    filterLayout->addWidget(selectedSortHLine, 1, 0);

    filterByNameLnEdt->clear();
}
