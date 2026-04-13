#pragma once

#include "backend/Elevator.h"

namespace elevator {

class ElevatorController {
public:
    CommandStatus initialize(int minFloor, int maxFloor, int startFloor);
    CommandStatus submitRequest(Direction direction, int targetFloor);
    bool tick();

    const ElevatorState& getState() const noexcept;

private:
    Elevator elevator_;
};

}  // namespace elevator
