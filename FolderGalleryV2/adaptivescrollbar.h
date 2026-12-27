#ifndef ADAPTIVESCROLLBAR_H
#define ADAPTIVESCROLLBAR_H

#include <QScrollBar>
#include <QEvent>

/**
 * @brief The AdaptiveScrollbar class - returns a scrollbar whose scroll
 * step strength adapts to the current card height
 */
class AdaptiveScrollbar : public QScrollBar {
    Q_OBJECT
    public:
        explicit AdaptiveScrollbar(QWidget *parent);

    private:
        int DEFAULTSTEP = 25;

        int smallStep, bigStep;

    public slots:
        /**
         * @brief readSettings - reads settings for card size preferences to
         * adjust step strength
         */
        void readSettings();

    protected:
        /**
         * @brief enterEvent - increases step strength on mouse enter
         * @param event
         */
        void enterEvent(QEnterEvent *event) override;

        /**
         * @brief leaveEvent - changes step strength to normal on mouse
         * leave
         * @param event
         */
        void leaveEvent(QEvent *event) override;
};

#endif // ADAPTIVESCROLLBAR_H
