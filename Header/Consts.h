#pragma once
namespace Consts
{
	constexpr int TARGET_FPS = 75;

	constexpr float STICKMAN_WIDTH = 0.07f;
	constexpr float STICKMAN_HEIGHT = 0.19f;
	constexpr float STICKMAN_START_X = 0.5f;
	constexpr int STICKMAN_START_FLOOR = 0;
	constexpr float STICKMAN_MOVE_SPEED = 0.5f;
	constexpr float STICKMAN_MIN_X = 0.05f;
	constexpr float STICKMAN_MAX_X = 0.95f;

	constexpr float FLOOR_HEIGHT = 0.25f;
	constexpr float FLOOR_Y_START = -1.0f;


	constexpr float ELEVATOR_X = 0.8f;
	constexpr float ELEVATOR_WIDTH = 0.2f;
	constexpr float ELEVATOR_HEIGHT = FLOOR_HEIGHT;
	constexpr float ELEVATOR_MOVE_SPEED = 0.3f;
	constexpr float ELEVATOR_DOOR_SPEED = 0.5f;
	constexpr float ELEVATOR_DOOR_OPEN_TIME = 5.0f;

	constexpr float PANEL_CENTER_X = -0.5f;
	constexpr float PANEL_START_Y = 0.7f;
	constexpr float PANEL_SPACING = 0.18f;
	constexpr float BUTTON_RADIUS = 0.07f;
	constexpr float BUTTON_PRESS_DURATION = 0.3f;

	constexpr float NAMEPLATE_WIDTH = 0.3f;
	constexpr float NAMEPLATE_HEIGHT = 0.15f;

	constexpr int FONT_SIZE = 48;

	inline float getFloorYPosition(int floor) {
		return FLOOR_Y_START + (floor + 1) * FLOOR_HEIGHT;
	}
}