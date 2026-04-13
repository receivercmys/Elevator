#include "backend/ElevatorController.h"

namespace elevator {

CommandStatus ElevatorController::initialize(int minFloor, int maxFloor, int startFloor) {
    return elevator_.initialize(minFloor, maxFloor, startFloor);
}

CommandStatus ElevatorController::submitRequest(Direction direction, int targetFloor) {
    return elevator_.submitRequest(direction, targetFloor);
}

bool ElevatorController::tick() {
    return elevator_.tick();
}

const ElevatorState& ElevatorController::getState() const noexcept {
    return elevator_.getState();
}

}  // namespace elevator
