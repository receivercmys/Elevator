#pragma once

#include <optional>

#include <QMainWindow>
#include <QTimer>

#include "backend/ElevatorController.h"

QT_BEGIN_NAMESPACE
class QLabel;
class QPushButton;
class QScrollArea;
class QSpinBox;
class QStackedWidget;
class QVBoxLayout;
class QWidget;
QT_END_NAMESPACE

namespace elevator {

class ElevatorDoorWidget;

class MainWindow : public QMainWindow {
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    void handleInitialize();
    void handleUpRequest();
    void handleDownRequest();
    void handleReset();
    void handleFloorSelection(int floor);
    void advanceSimulation();
    void syncSpinRanges();
    void queueRequest(Direction direction);
    void finalizePendingRequest();

    void buildUi();
    void refreshUi();
    void syncDoorWidget(bool snapDoor = false);
    void rebuildFloorButtons();
    QPushButton* findFloorButton(int floor) const;
    void centerFloorInView(int floor);
    void stepFollowFloorInView(int floor);
    void setInitHint(const QString& text, bool isError = false);
    void setStatus(const QString& text, bool isError = false);

    QString floorText(int floor) const;
    QString directionText(Direction direction) const;
    QString statusText(CommandStatus status) const;

    ElevatorController controller_;
    QTimer timer_;
    QTimer dispatchTimer_;
    std::optional<int> selectedFloor_;
    std::optional<Direction> pendingDirection_;
    bool doorSequenceActive_ = false;

    QStackedWidget* pages_ = nullptr;
    QWidget* initPage_ = nullptr;
    QWidget* controlPage_ = nullptr;

    QSpinBox* minFloorSpin_ = nullptr;
    QSpinBox* maxFloorSpin_ = nullptr;
    QSpinBox* startFloorSpin_ = nullptr;
    QPushButton* initButton_ = nullptr;
    QLabel* initHintLabel_ = nullptr;

    ElevatorDoorWidget* doorWidget_ = nullptr;
    QScrollArea* floorScrollArea_ = nullptr;
    QWidget* floorButtonContainer_ = nullptr;
    QVBoxLayout* floorButtonLayout_ = nullptr;

    QLabel* currentFloorCardValueLabel_ = nullptr;
    QLabel* selectedFloorValueLabel_ = nullptr;
    QLabel* statusValueLabel_ = nullptr;

    QPushButton* upButton_ = nullptr;
    QPushButton* downButton_ = nullptr;
    QPushButton* resetButton_ = nullptr;
};

}  // namespace elevator
