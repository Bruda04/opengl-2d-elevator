#include "../Header/Elevator.h"
#include <cmath>

Elevator::Elevator() : currentFloor(1), state(IDLE), doorOpenAmount(0.0f),
doorTimer(0.0f), doorExtendedTime(false), fanOn(false) {
    yPosition = Consts::getFloorYPosition(currentFloor) + Consts::ELEVATOR_HEIGHT / 2;
}

void Elevator::update(float deltaTime) {
    switch (state) {
    case MOVING_UP:
    case MOVING_DOWN:
    {
        if (floorQueue.empty()) {
            state = IDLE;
            break;
        }

        int targetFloor = floorQueue.front();
        float targetY = Consts::getFloorYPosition(targetFloor) + Consts::ELEVATOR_HEIGHT / 2;

        float direction = (state == MOVING_UP) ? 1.0f : -1.0f;
        yPosition += direction * MOVE_SPEED * deltaTime;

        if ((state == MOVING_UP && yPosition >= targetY) ||
            (state == MOVING_DOWN && yPosition <= targetY)) {
            yPosition = targetY;
            currentFloor = targetFloor;
            floorQueue.pop();
            state = DOOR_OPENING;
            doorTimer = 0.0f;
            doorExtendedTime = false;
			fanOn = false;
        }
        break;
    }

    case DOOR_OPENING:
        doorOpenAmount += DOOR_SPEED * deltaTime;
        if (doorOpenAmount >= 1.0f) {
            doorOpenAmount = 1.0f;
            state = DOOR_OPEN;
            doorTimer = 0.0f;
        }
        break;

    case DOOR_OPEN:
        doorTimer += deltaTime;
        if (doorTimer >= DOOR_OPEN_TIME) {
            state = DOOR_CLOSING;
        }
        break;

    case DOOR_CLOSING:
        doorOpenAmount -= DOOR_SPEED * deltaTime;
        if (doorOpenAmount <= 0.0f) {
            doorOpenAmount = 0.0f;
            state = IDLE;

            if (!floorQueue.empty()) {
                int nextFloor = floorQueue.front();
                if (nextFloor == currentFloor) {
                    state = IDLE;
					break;
                }
                state = (nextFloor > currentFloor) ? MOVING_UP : MOVING_DOWN;
            }
        }
        break;

    case IDLE:
        if (!floorQueue.empty()) {
            int nextFloor = floorQueue.front();
            state = (nextFloor > currentFloor) ? MOVING_UP : MOVING_DOWN;
        }
        break;
    }
}

void Elevator::addFloorRequest(int floor) {
    if (!floorQueue.empty() && floorQueue.front() == floor) {
        return;
    }
    if (floor != currentFloor) {
        floorQueue.push(floor);
    } else if (state == IDLE) {
        openDoor();
    }
}

void Elevator::openDoor() {
    if (state == DOOR_OPEN || state == DOOR_OPENING || state == IDLE) {
        state = DOOR_OPENING;
    }
}

void Elevator::closeDoor() {
    if (state == DOOR_OPEN || state == DOOR_OPENING) {
        state = DOOR_CLOSING;
    }
}

void Elevator::extendDoorTime() {
    if ((state == DOOR_OPEN || state == DOOR_OPENING || state == DOOR_CLOSING) && !doorExtendedTime) {
        doorTimer = 0.0f;
        doorExtendedTime = true;
		state = DOOR_OPENING;
    }
}

void Elevator::stop() {
    if (isMoving()) {
        state = IDLE;
    }

    while (!floorQueue.empty()) {
        floorQueue.pop();
    }
}