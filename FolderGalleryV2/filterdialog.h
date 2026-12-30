#ifndef FILTERDIALOG_H
#define FILTERDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QGridLayout>
#include <QFileInfoList>
#include <QFrame>

class FilterDialog : public QDialog {
    Q_OBJECT
    public:
        explicit FilterDialog(QWidget *parent);

    private:
        QGridLayout *filterLayout;
        QPushButton *filterByNameBtn;
        QPushButton *filterByDateBtn;
        QFrame *selectedFilterHLine;
        QLineEdit *nameFilterLnEdt;

        QPushButton *resetBtn;

        // filter settings that only hold for the current session
        struct filterSettings {
            bool filterByName = true;
            bool filterByDate = false;
            bool nameAscend = true;
            bool dateAscend = true;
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

    signals:
        void filterByName(bool nameAscend);

        void filterByDate(bool dateAscend);

        void nameFilter(QString name);

    private slots:
        /**
         * @brief nameFilterSelected - called to modify button text and settings
         */
        void nameFilterSelected();

        /**
         * @brief dateFilterSelected - called to modify button text and settings
         */
        void dateFilterSelected();
};

#endif // FILTERDIALOG_H
