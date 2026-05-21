#include "guiutil.h"

#include <QWidget>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QAbstractAnimation>
#include <QPointer>

GUIUtil::GUIUtil() {}

void GUIUtil::applyWidgetFade(QWidget &widget, int duration){

    QPointer<QGraphicsOpacityEffect> effect = new QGraphicsOpacityEffect(&widget);
    widget.setGraphicsEffect(effect);

    QPointer<QPropertyAnimation> fade = new QPropertyAnimation(effect, "opacity");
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

    QPointer<QGraphicsOpacityEffect> effect = new QGraphicsOpacityEffect(&widget);
    widget.setGraphicsEffect(effect);

    QPointer<QPropertyAnimation> fade = new QPropertyAnimation(effect, "opacity");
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

    QPointer<QPropertyAnimation> rise = new QPropertyAnimation(&bar, "value");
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
