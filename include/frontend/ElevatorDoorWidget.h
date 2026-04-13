#pragma once

#include <QWidget>

#include "shared/Types.h"

QT_BEGIN_NAMESPACE
class QVariantAnimation;
QT_END_NAMESPACE

namespace elevator {

class ElevatorDoorWidget : public QWidget {
public:
    explicit ElevatorDoorWidget(QWidget* parent = nullptr);

    void setDirection(Direction direction);
    void setMoving(bool moving);

    void setDoorOpenRatio(qreal openRatio);
    void snapTo(qreal openRatio);
    void animateTo(qreal openRatio, int durationMs = 480);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    qreal doorOpenRatio_ = 1.0;
    Direction direction_ = Direction::Idle;
    bool moving_ = false;
    QVariantAnimation* animation_ = nullptr;
};

}  // namespace elevator
