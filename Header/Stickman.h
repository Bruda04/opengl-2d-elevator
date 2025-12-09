#pragma once
#include "Consts.h"

enum StickmanState {
    STANDING,
    MOVING_LEFT,
    MOVING_RIGHT
};

class Stickman {
private:
    float x, y;
    int currentFloor;
    bool insideElevator;
	bool moovable;

    const float MOVE_SPEED = Consts::STICKMAN_MOVE_SPEED;
    const float MIN_X = Consts::STICKMAN_MIN_X;
    const float MAX_X = Consts::STICKMAN_MAX_X;

    StickmanState facingDirection;

public:
    Stickman(float startX = 0.2f, int startFloor = 0);

    void moveLeft(float deltaTime);
    void moveRight(float deltaTime);
	void standStill();

    void setFloor(int floor);
    void setInsideElevator(bool inside) { insideElevator = inside; }
    void setPosition(float newX, float newY) { x = newX; y = newY; }

    float getX() const { return x; }
    float getY() const { return y; }
    int getCurrentFloor() const { return currentFloor; }
    bool isInsideElevator() const { return insideElevator; }
	bool isMoovable() const { return moovable; }
	void setMoovable(bool canMove) { moovable = canMove; }

    StickmanState getFacingDirection() const { return facingDirection; }

    bool isAtElevatorEntrance() const;
};