#ifndef GUIUTIL_H
#define GUIUTIL_H

#include <QWidget>
#include <QComboBox>
#include <QStringList>
#include <QString>
#include <QProgressBar>

class GUIUtil {
    public:
        GUIUtil();

        /**
         * @brief applyWidgetFade - apply fade animation effect
         * to desired widget
         * @param widget
         * @param duration
         */
        void applyWidgetFade(QWidget &widget, int duration);

        /**
         * @brief applyPermanentWidgetFade - apply permanent fade
         * animation effect to selected widget
         * @param widget
         * @param duration
         * @param fadeLimit
         */
        void applyPermanentWidgetFade(QWidget &widget, int duration,
                                        float fadeLimit);

        /**
         * @brief populateCBox - populates given combo box
         * with list of strings and sets current selected
         * option
         * @param cbox
         * @param list
         * @param selected
         */
        void populateCBox(QComboBox &cbox, QStringList &list,
                            QString &selected);

        /**
         * @brief applyProgressBarValueRise - applies value increase
         * animation for given progress bar to finish in desired
         * miliseconds, ranges from 0 to 100
         * @param bar
         * @param duration
         */
        void applyProgressBarValueRise(QProgressBar &bar, int duration);

        /**
         * @brief applyWidgetDropShadow - applies drop shadow effect
         * to desired widget
         * @param widget
         */
        void applyWidgetDropShadow(QWidget &widget);

        /**
         * @brief applyWidgetFadeDropShadow - applies widget fade for given
         * duration, followed by drop shadow
         * @param widget
         * @param duration
         */
        void applyWidgetFadeDropShadow(QWidget &widget, int duration);
};

#endif // GUIUTIL_H
