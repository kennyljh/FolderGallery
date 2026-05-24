#include "guiutil.h"

#include <QWidget>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QAbstractAnimation>
#include <QGraphicsDropShadowEffect>
#include <QColor>
#include <QPointF>

GUIUtil::GUIUtil() {}

void GUIUtil::applyWidgetFade(QWidget &widget, int duration){

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(&widget);
    widget.setGraphicsEffect(effect);

    QPropertyAnimation *fade = new QPropertyAnimation(effect, "opacity");
    fade->setDuration(duration);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::InOutQuad);
    fade->start(QAbstractAnimation::DeleteWhenStopped);

    QAbstractAnimation::connect(fade, &QPropertyAnimation::finished,
        [&widget](){
            widget.setGraphicsEffect(nullptr);
        }
    );
}

void GUIUtil::applyPermanentWidgetFade(QWidget &widget, int duration, float fadeLimit){

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(&widget);
    widget.setGraphicsEffect(effect);

    QPropertyAnimation *fade = new QPropertyAnimation(effect, "opacity");
    fade->setDuration(duration);
    fade->setStartValue(0.0);
    fade->setEndValue(fadeLimit);
    fade->setEasingCurve(QEasingCurve::InOutQuad);
    fade->start(QAbstractAnimation::KeepWhenStopped);
}

void GUIUtil::populateCBox(QComboBox &cbox,
                            QStringList &list, QString &current){

    for (const auto &item : list) cbox.addItem(item);
    cbox.setCurrentText(current);
}

void GUIUtil::applyProgressBarValueRise(QProgressBar &bar, int duration){

    QPropertyAnimation *rise = new QPropertyAnimation(&bar, "value");
    rise->setDuration(duration);
    rise->setStartValue(0);
    rise->setEndValue(100);
    rise->start(QAbstractAnimation::DeleteWhenStopped);

    QAbstractAnimation::connect(rise, &QPropertyAnimation::finished,
        [&bar](){
            bar.setGraphicsEffect(nullptr);
        }
    );
}

void GUIUtil::applyWidgetDropShadow(QWidget &widget){

    QGraphicsDropShadowEffect *dropShadow = new QGraphicsDropShadowEffect(&widget);
    dropShadow->setOffset(3, 3);
    dropShadow->setBlurRadius(10);
    dropShadow->setColor(QColor(20, 20, 20, 200));

    widget.setGraphicsEffect(dropShadow);
}

void GUIUtil::applyWidgetFadeDropShadow(QWidget &widget, int duration){

    QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect(&widget);
    widget.setGraphicsEffect(effect);

    QPropertyAnimation *fade = new QPropertyAnimation(effect, "opacity");
    fade->setDuration(duration);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setEasingCurve(QEasingCurve::InOutQuad);
    fade->start(QAbstractAnimation::DeleteWhenStopped);

    QAbstractAnimation::connect(fade, &QPropertyAnimation::finished,
        [&widget](){
            widget.setGraphicsEffect(nullptr);

            QGraphicsDropShadowEffect *dropShadow = new QGraphicsDropShadowEffect(&widget);
            dropShadow->setBlurRadius(10);
            dropShadow->setOffset(3, 3);
            dropShadow->setColor(QColor(20, 20, 20, 0));
            widget.setGraphicsEffect(dropShadow);

            QPropertyAnimation *offset = new QPropertyAnimation(dropShadow, "color");
            offset->setDuration(250);
            offset->setStartValue(QColor(20, 20, 20, 0));
            offset->setEndValue(QColor(20, 20, 20, 200));
            offset->setEasingCurve(QEasingCurve::InOutQuad);
            offset->start(QAbstractAnimation::KeepWhenStopped);
        }
    );
}
