#include "../Header/Stickman.h"
#include "../Header/Consts.h"
#include <cmath>

Stickman::Stickman(float startX, int startFloor)
    : x(startX), currentFloor(startFloor), insideElevator(false), moovable(true), facingDirection(StickmanState::STANDING) {
    y = Consts::getFloorYPosition(startFloor) + Consts::STICKMAN_HEIGHT / 2;

}

void Stickman::moveLeft(float deltaTime) {
    if (!moovable) return;

	facingDirection = StickmanState::MOVING_LEFT;
    x -= MOVE_SPEED * deltaTime;
    if (x < MIN_X) x = MIN_X;
}

void Stickman::moveRight(float deltaTime) {
    if (!moovable) return;

	facingDirection = StickmanState::MOVING_RIGHT;
    x += MOVE_SPEED * deltaTime;
    if (x > MAX_X) x = MAX_X;
}

void Stickman::standStill() {
    facingDirection = StickmanState::STANDING;
}

void Stickman::setFloor(int floor) {
    currentFloor = floor;
    y = Consts::getFloorYPosition(floor) + Consts::STICKMAN_HEIGHT / 2;
}

bool Stickman::isAtElevatorEntrance() const {
    return (x > Consts::ELEVATOR_X);
}