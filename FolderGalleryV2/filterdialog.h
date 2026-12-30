#ifndef FILTERDIALOG_H
#define FILTERDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QDateEdit>
#include <QDate>
#include <QGridLayout>
#include <QFileInfoList>
#include <QFrame>

class FilterDialog : public QDialog {
    Q_OBJECT
    public:
        explicit FilterDialog(QWidget *parent);

        //todo - reset if window does a new search

        /**
         * @brief initDataToFilter - initializes the filter dialog
         * with a list of QFileInfos to filter
         * @param list - given QFileInfoList
         */
        void initDataToFilter(QFileInfoList list);

    private:
        QGridLayout *filterLayout;
        QPushButton *filterByNameBtn;
        QPushButton *filterByDateBtn;
        QFrame *selectedFilterHLine;
        QLineEdit *nameFilterLnEdt;
        QDateEdit *startDateEdt;
        QDateEdit *endDateEdt;

        QPushButton *resetBtn;
        QPushButton *filterBtn;

        // list of QFileInfos for sorting
        QFileInfoList list;

        // filter settings that only hold for the current session
        struct filterSettings {
            bool filterByName = true;
            bool filterByDate = false;
            bool nameAscend = true;
            bool dateAscend = true;

            QString nameFilter;
            QDate startDate;
            QDate endDate;
        };

        filterSettings settings;

        /**
         * @brief getNameFilterText - retrieves the text to be displayed
         * for the name filter button
         * @return
         */
        QString getNameFilterText();

        /**
         * @brief getDateFilterText - retrieves the text to be displayed
         * for the date filter button
         * @return
         */
        QString getDateFilterText();

        /**
         * @brief insertSelectedFilterLine - inserts selection hline
         * for the selected filter
         */
        void insertSelectedFilterLine();

        void setStartDate(QDate date);

        void setEndDate(QDate date);

        void nameFilterSelected();

        void dateFilterSelected();
};

#endif // FILTERDIALOG_H
