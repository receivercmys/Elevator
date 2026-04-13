#pragma once

#include "shared/Types.h"

namespace elevator {

class Elevator {
public:
    CommandStatus initialize(int minFloor, int maxFloor, int startFloor);
    CommandStatus submitRequest(Direction direction, int targetFloor);
    bool tick();

    const ElevatorState& getState() const noexcept;

private:
    ElevatorState state_;
};

}  // namespace elevator
