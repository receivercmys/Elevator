#include "frontend/ElevatorDoorWidget.h"

#include <QEasingCurve>
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <QVariantAnimation>

#include <algorithm>

namespace elevator {
namespace {

qreal clampRatio(qreal value) {
    return std::max<qreal>(0.0, std::min<qreal>(1.0, value));
}

}  // namespace

ElevatorDoorWidget::ElevatorDoorWidget(QWidget* parent)
    : QWidget(parent),
      animation_(new QVariantAnimation(this)) {
    setMinimumHeight(480);

    animation_->setDuration(480);
    animation_->setEasingCurve(QEasingCurve::InOutCubic);
    animation_->setStartValue(doorOpenRatio_);
    animation_->setEndValue(doorOpenRatio_);

    connect(animation_, &QVariantAnimation::valueChanged, this, [this](const QVariant& value) {
        setDoorOpenRatio(value.toReal());
    });
}

void ElevatorDoorWidget::setDirection(Direction direction) {
    if (direction_ == direction) {
        return;
    }

    direction_ = direction;
    update();
}

void ElevatorDoorWidget::setMoving(bool moving) {
    if (moving_ == moving) {
        return;
    }

    moving_ = moving;
    update();
}

void ElevatorDoorWidget::setDoorOpenRatio(qreal openRatio) {
    doorOpenRatio_ = clampRatio(openRatio);
    update();
}

void ElevatorDoorWidget::snapTo(qreal openRatio) {
    animation_->stop();
    setDoorOpenRatio(openRatio);
}

void ElevatorDoorWidget::animateTo(qreal openRatio, int durationMs) {
    const qreal target = clampRatio(openRatio);
    animation_->stop();
    animation_->setDuration(std::max(1, durationMs));
    animation_->setStartValue(doorOpenRatio_);
    animation_->setEndValue(target);
    animation_->start();
}

void ElevatorDoorWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    const qreal openRatio = clampRatio(doorOpenRatio_);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    const QRectF cabinRect = rect().adjusted(22, 18, -22, -18);

    QLinearGradient cabinGradient(cabinRect.topLeft(), cabinRect.bottomLeft());
    cabinGradient.setColorAt(0.0, QColor("#213443"));
    cabinGradient.setColorAt(0.45, moving_ ? QColor("#1b4247") : QColor("#20303d"));
    cabinGradient.setColorAt(1.0, QColor("#0b1217"));

    QPainterPath cabinPath;
    cabinPath.addRoundedRect(cabinRect, 18, 18);
    painter.fillPath(cabinPath, cabinGradient);
    painter.setPen(QPen(QColor(255, 255, 255, 18), 1.0));
    painter.drawPath(cabinPath);

    const qreal halfWidth = cabinRect.width() / 2.0;
    const qreal panelWidth = halfWidth * (1.0 - openRatio);

    if (panelWidth > 0.5) {
        const QRectF leftDoor(cabinRect.left(), cabinRect.top(), panelWidth, cabinRect.height());
        const QRectF rightDoor(cabinRect.right() - panelWidth, cabinRect.top(), panelWidth, cabinRect.height());

        auto paintDoor = [&painter](const QRectF& panelRect, bool isLeft) {
            QLinearGradient doorGradient(panelRect.topLeft(), panelRect.topRight());
            doorGradient.setColorAt(0.0, QColor("#dde3ea"));
            doorGradient.setColorAt(0.28, QColor("#aeb7c2"));
            doorGradient.setColorAt(0.72, QColor("#78828f"));
            doorGradient.setColorAt(1.0, QColor("#515a67"));

            painter.setPen(Qt::NoPen);
            painter.setBrush(doorGradient);
            painter.drawRoundedRect(panelRect, 10, 10);

            painter.setPen(QPen(QColor(255, 255, 255, 72), 1.0));
            painter.drawLine(panelRect.topLeft() + QPointF(10, 8), panelRect.bottomLeft() + QPointF(10, -8));

            painter.setPen(QPen(QColor(50, 58, 67, 168), 1.0));
            painter.drawLine(panelRect.topRight() - QPointF(10, -8), panelRect.bottomRight() - QPointF(10, 8));

            const qreal handleX = isLeft ? panelRect.right() - 18 : panelRect.left() + 12;
            painter.fillRect(QRectF(handleX, panelRect.center().y() - 30, 6, 60), QColor("#313944"));
        };

        paintDoor(leftDoor, true);
        paintDoor(rightDoor, false);
    }
}

}  // namespace elevator
