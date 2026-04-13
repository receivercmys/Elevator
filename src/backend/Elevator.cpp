#include "backend/Elevator.h"

namespace elevator {

CommandStatus Elevator::initialize(int minFloor, int maxFloor, int startFloor) {
    if (minFloor > maxFloor) {
        return CommandStatus::InvalidRange;
    }
    if (startFloor < minFloor || startFloor > maxFloor) {
        return CommandStatus::StartOutOfRange;
    }

    state_.initialized = true;
    state_.moving = false;
    state_.minFloor = minFloor;
    state_.maxFloor = maxFloor;
    state_.currentFloor = startFloor;
    state_.targetFloor = startFloor;
    state_.direction = Direction::Idle;
    return CommandStatus::Ok;
}

CommandStatus Elevator::submitRequest(Direction direction, int targetFloor) {
    if (!state_.initialized) {
        return CommandStatus::NotInitialized;
    }
    if (state_.moving) {
        return CommandStatus::Busy;
    }
    if (targetFloor < state_.minFloor || targetFloor > state_.maxFloor) {
        return CommandStatus::TargetOutOfRange;
    }
    if (targetFloor == state_.currentFloor) {
        return CommandStatus::SameFloor;
    }
    if (direction == Direction::Up && targetFloor < state_.currentFloor) {
        return CommandStatus::DirectionMismatch;
    }
    if (direction == Direction::Down && targetFloor > state_.currentFloor) {
        return CommandStatus::DirectionMismatch;
    }
    if (direction == Direction::Idle) {
        return CommandStatus::DirectionMismatch;
    }

    state_.targetFloor = targetFloor;
    state_.direction = direction;
    state_.moving = true;
    return CommandStatus::Ok;
}

bool Elevator::tick() {
    if (!state_.initialized || !state_.moving) {
        return false;
    }

    if (state_.currentFloor < state_.targetFloor) {
        ++state_.currentFloor;
    } else if (state_.currentFloor > state_.targetFloor) {
        --state_.currentFloor;
    }

    if (state_.currentFloor == state_.targetFloor) {
        state_.moving = false;
        state_.direction = Direction::Idle;
    }

    return true;
}

const ElevatorState& Elevator::getState() const noexcept {
    return state_;
}

}  // namespace elevator
