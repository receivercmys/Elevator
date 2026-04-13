#pragma once

namespace elevator {

enum class Direction {
    Idle,
    Up,
    Down,
};

enum class CommandStatus {
    Ok,
    NotInitialized,
    InvalidRange,
    StartOutOfRange,
    TargetOutOfRange,
    SameFloor,
    DirectionMismatch,
    Busy,
};

struct ElevatorState {
    bool initialized = false;
    bool moving = false;
    int minFloor = 1;
    int maxFloor = 10;
    int currentFloor = 1;
    int targetFloor = 1;
    Direction direction = Direction::Idle;
};

}  // namespace elevator
