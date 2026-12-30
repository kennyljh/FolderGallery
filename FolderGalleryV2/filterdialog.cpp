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

            filterByNameBtn = new QPushButton(getNameFilterText(), filterFrame);
            connect(filterByNameBtn, &QPushButton::clicked,
                        this, &FilterDialog::nameFilterSelected);

            filterByDateBtn = new QPushButton(getDateFilterText(), filterFrame);
            connect(filterByDateBtn, &QPushButton::clicked,
                        this, &FilterDialog::dateFilterSelected);

            filterByNameBtn->setMinimumWidth(filterByDateBtn->width());
            filterByDateBtn->setMinimumWidth(filterByNameBtn->width());

            selectedFilterHLine = new QFrame(filterFrame);
            selectedFilterHLine->setFrameStyle(QFrame::HLine);

            nameFilterLnEdt = new QLineEdit(filterFrame);
            nameFilterLnEdt->setPlaceholderText("Filter by name");
            nameFilterLnEdt->setAlignment(Qt::AlignHCenter);
            connect(nameFilterLnEdt, &QLineEdit::textEdited,
                        this, [this](){
                            emit nameFilter(nameFilterLnEdt->text());
                        }
            );

        filterLayout->addWidget(filterByNameBtn, 0, 0);
        filterLayout->addWidget(filterByDateBtn, 0, 2);
        filterLayout->addWidget(selectedFilterHLine, 1, 0);
        filterLayout->addWidget(nameFilterLnEdt, 2, 0, 1, 3);

        QFrame *buttonsFrame = new QFrame(mainFrame);
        QHBoxLayout *buttonsLayout = new QHBoxLayout(buttonsFrame);

            resetBtn = new QPushButton("Reset", buttonsFrame);

        buttonsLayout->addWidget(resetBtn);

    mainLayout->addWidget(filterFrame, Qt::AlignCenter);
    mainLayout->addWidget(buttonsFrame, Qt::AlignCenter);

    mainFrame->adjustSize();
    this->setFixedSize(mainFrame->sizeHint());
}

QString FilterDialog::getNameFilterText() {

    return settings.nameAscend ? "A-Z" : "Z-A" ;
}

QString FilterDialog::getDateFilterText() {

    return settings.dateAscend ? "Date Created +" : "Date Created -";
}

void FilterDialog::nameFilterSelected() {

    if (settings.filterByName) settings.nameAscend = !settings.nameAscend;
    settings.dateAscend = true;

    settings.filterByName = true;
    settings.filterByDate = false;

    filterByNameBtn->setText(getNameFilterText());
    filterByDateBtn->setText(getDateFilterText());

    filterLayout->addWidget(selectedFilterHLine, 1, 0);

    QMetaObject::invokeMethod(this, [this](){
        emit filterByName(settings.nameAscend);
    }, Qt::QueuedConnection);
}

void FilterDialog::dateFilterSelected() {

    if (settings.filterByDate) settings.dateAscend = !settings.dateAscend;
    settings.nameAscend = true;

    settings.filterByName = false;
    settings.filterByDate = true;

    filterByNameBtn->setText(getNameFilterText());
    filterByDateBtn->setText(getDateFilterText());

    filterLayout->addWidget(selectedFilterHLine, 1, 2);

    QMetaObject::invokeMethod(this, [this](){
        emit filterByDate(settings.dateAscend);
    }, Qt::QueuedConnection);
}

