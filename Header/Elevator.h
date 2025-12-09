#pragma once

#include <vector>
#include <queue>
#include "Consts.h"

enum ElevatorState {
    IDLE,
    MOVING_UP,
    MOVING_DOWN,
    DOOR_OPENING,
    DOOR_OPEN,
    DOOR_CLOSING
};

class Elevator {
private:
    int currentFloor;
    float yPosition;
    ElevatorState state;
    float doorOpenAmount; // 0.0 = closed, 1.0 = fully open
    float doorTimer;
    bool doorExtendedTime;
    std::queue<int> floorQueue;
	bool fanOn;

    const float MOVE_SPEED = Consts::ELEVATOR_MOVE_SPEED;
    const float DOOR_SPEED = Consts::ELEVATOR_DOOR_SPEED;
    const float DOOR_OPEN_TIME = Consts::ELEVATOR_DOOR_OPEN_TIME;
    const float FLOOR_HEIGHT = Consts::FLOOR_HEIGHT;

public:
    Elevator();

    void update(float deltaTime);
    void addFloorRequest(int floor);
    void openDoor();
    void closeDoor();
    void extendDoorTime();
    void stop();

    int getCurrentFloor() const { return currentFloor; }
    float getYPosition() const { return yPosition; }
    ElevatorState getState() const { return state; }
    float getDoorOpenAmount() const { return doorOpenAmount; }
    bool isDoorOpen() const { return state == DOOR_OPEN; }
    bool isMoving() const { return state == MOVING_UP || state == MOVING_DOWN; }
	bool isFanOn() const { return fanOn; }
	void toggleFan() { fanOn = !fanOn; }
};