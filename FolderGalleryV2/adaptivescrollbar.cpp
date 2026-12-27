#include "adaptivescrollbar.h"

#include <QScrollBar>
#include <QSettings>

AdaptiveScrollbar::AdaptiveScrollbar(QWidget *parent) : QScrollBar (parent) {

    setSingleStep(DEFAULTSTEP);
}

void AdaptiveScrollbar::readSettings() {

    QSettings settings;
    settings.beginGroup("settings");
    int imageWidth = settings.value("selectedSizeVal").toInt();
    float cardRatio = std::round(settings.value("cardRatio").toFloat() * 1000.0) / 1000.0;
    settings.endGroup();

    smallStep = (imageWidth * cardRatio) / 5;
    bigStep = smallStep * 6;

    setSingleStep(smallStep);
}

void AdaptiveScrollbar::enterEvent(QEnterEvent *event) {

    QScrollBar::enterEvent(event);
    setSingleStep(bigStep);
}

void AdaptiveScrollbar::leaveEvent(QEvent *event) {

    QScrollBar::leaveEvent(event);
    setSingleStep(smallStep);
}