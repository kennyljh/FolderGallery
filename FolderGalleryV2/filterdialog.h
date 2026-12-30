#ifndef FILTERDIALOG_H
#define FILTERDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QGridLayout>
#include <QFileInfoList>
#include <QFrame>

/**
 * @brief The FilterDialog class - a dialog displaying options for sorting and
 * filtering view items
 */
class FilterDialog : public QDialog {
    Q_OBJECT
    public:
        explicit FilterDialog(QWidget *parent);

    private:
        QGridLayout *filterLayout;
        QPushButton *sortByNameBtn;
        QPushButton *sortByDateBtn;
        QFrame *selectedSortHLine;
        QLineEdit *filterByNameLnEdt;

        QPushButton *resetBtn;

        // sort settings that only hold for the current session
        struct sortSettings {
            bool sortByName = true;
            bool sortByDate = false;
            bool nameAscend = true;
            bool dateAscend = true;
        };

        sortSettings settings;

        /**
         * @brief getNameSortText - retrieves the text to be displayed
         * for the name sort button
         * @return
         */
        QString getNameSortText();

        /**
         * @brief getDateSortText - retrieves the text to be displayed
         * for the date sort button
         * @return
         */
        QString getDateSortText();

        /**
         * @brief insertSelectedSortLine - inserts selection hline
         * for the selected filter
         */
        void insertSelectedSortLine();

    signals:
        /**
         * @brief sortByName - emitted to start name sorting
         * @param nameAscend - ascend or descend sorting
         */
        void sortByName(bool nameAscend);

        /**
         * @brief sortByDate - emitted to start fate sorting
         * @param dateAscend - ascend or descend sorting
         */
        void sortByDate(bool dateAscend);

        /**
         * @brief filterByName - emitted to start name filtering
         * @param name - given name
         */
        void filterByName(QString name);

    private slots:
        /**
         * @brief nameSortSelected - called to modify button text and settings
         */
        void nameSortSelected();

        /**
         * @brief dateSortSelected - called to modify button text and settings
         */
        void dateSortSelected();

    public slots:
        /**
         * @brief reset - resets filter settings
         */
        void reset();
};

#endif // FILTERDIALOG_H
