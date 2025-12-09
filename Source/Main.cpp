#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <vector>
#include <iostream>
#include "../Header/Util.h"
#include "../Header/FrameLimiter.h"
#include "../Header/Button.h"
#include "../Header/ButtonRenderer.h"
#include "../Header/TextRenderer.h"
#include "../Header/ShapeRenderer.h"
#include "../Header/TextureRenderer.h"
#include "../Header/Elevator.h"
#include "../Header/Stickman.h"
#include "../Header/Consts.h"

// Global objects
ButtonRenderer* buttonRenderer;
TextRenderer* textRenderer;
ShapeRenderer* shapeRenderer;
TextureRenderer* textureRenderer;
Elevator* elevator;
Stickman* stickman;

std::vector<Button> buttons;
unsigned int nameplateTexture;
unsigned int stickmanTexture;
unsigned int stickmanStandingTexture;
unsigned int controllsTexture;
unsigned int hallwayTexture;

// Delta time tracking
float lastFrame = 0.0f;
float deltaTime = 0.0f;

// Floor mapping
int getFloorIndex(const std::string& label) {
    if (label == "SU") return -1;
    if (label == "PR") return 0;
    return std::stoi(label);
}

void createButtons() {
    float panelCenterX = Consts::PANEL_CENTER_X;
    float startY = Consts::PANEL_START_Y;
    float spacing = Consts::PANEL_SPACING;
    float buttonRadius = Consts::BUTTON_RADIUS;

    std::vector<std::string> floorLabels = { "6", "5", "4", "3", "2", "1", "PR", "SU" };

    for (int i = 0; i < 8; i++) {
        Button btn;
        int row = i / 2;
        int col = i % 2;
        btn.x = panelCenterX + (col == 0 ? -0.15f : 0.15f);
        btn.y = startY - row * spacing;
        btn.radius = buttonRadius;
        btn.isPressed = false;
        btn.label = floorLabels[i];
        buttons.push_back(btn);
    }

    float controlY = -0.6f;
    std::vector<std::string> controlLabels = { "OPEN", "CLOSE", "STOP", "FAN" };

    for (int i = 0; i < 4; i++) {
        Button btn;
        btn.x = panelCenterX - 0.3f + i * 0.2f;
        btn.y = controlY;
        btn.radius = buttonRadius * 0.8f;
        btn.isPressed = false;
		btn.pressTimer = 0.0f;
        btn.label = controlLabels[i];
        buttons.push_back(btn);
    }
}

void handleButtonPress(int buttonIndex) {
    if (buttonIndex < 8) {
        // Floor button
        int floor = getFloorIndex(buttons[buttonIndex].label);
        if (stickman->isInsideElevator()) {
            elevator->addFloorRequest(floor);
            buttons[buttonIndex].isPressed = true;
        }
    } else {
        // Control buttons
        int controlIndex = buttonIndex - 8;
        switch (controlIndex) {
        case 0: // OPEN
            if (stickman->isInsideElevator()) {
                if (elevator->isDoorOpen()) {
                    elevator->extendDoorTime();
                } else {
					elevator->openDoor();
                }
				buttons[buttonIndex].isPressed = true;
                buttons[buttonIndex].pressTimer = Consts::BUTTON_PRESS_DURATION;
                
            }
            break;
        case 1: // CLOSE
            if (stickman->isInsideElevator()) {
                elevator->closeDoor();
                buttons[buttonIndex].isPressed = true;
                buttons[buttonIndex].pressTimer = Consts::BUTTON_PRESS_DURATION;
            }
            break;
        case 2: // STOP
            if (stickman->isInsideElevator()) {

                elevator->stop();
                buttons[buttonIndex].isPressed = true;
                buttons[buttonIndex].pressTimer = Consts::BUTTON_PRESS_DURATION;

                for (size_t i = 0; i < 8; i++) {
                    buttons[i].isPressed = false;
                }
            }
            break;
        case 3: // FAN
            if (stickman->isInsideElevator()) {
                buttons[buttonIndex].isPressed = !buttons[buttonIndex].isPressed;
				elevator->toggleFan();
            }
            break;
        }
    }
}

// Mouse button callback
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        int width, height;
        glfwGetWindowSize(window, &width, &height);

        float xNorm = (xpos / width) * 2.0f - 1.0f;
        float yNorm = -((ypos / height) * 2.0f - 1.0f);

        for (size_t i = 0; i < buttons.size(); i++) {
            float dx = xNorm - buttons[i].x;
            float dy = yNorm - buttons[i].y;
            float dist = sqrt(dx * dx + dy * dy);

            if (dist <= buttons[i].radius) {
                handleButtonPress(i);
                break;
            }
        }
    }
}

// Key callback
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
        if (!stickman->isInsideElevator() && stickman->isAtElevatorEntrance()) {
            elevator->addFloorRequest(stickman->getCurrentFloor());
        }
    }
}

// No callback input processing
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        stickman->moveLeft(deltaTime);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        stickman->moveRight(deltaTime);
    }
}

void drawElevator(bool drawDoorsOnly = false) {
    float elevatorX = Consts::ELEVATOR_X;
    float elevatorWidth = Consts::ELEVATOR_WIDTH;
    float elevatorHeight = Consts::ELEVATOR_HEIGHT;
    float elevatorY = elevator->getYPosition();

    if (!drawDoorsOnly) {
        // Elevator shaft (background)
        shapeRenderer->drawRectangle(elevatorX, -1.0f, elevatorWidth, 2.0f, 0.3f, 0.3f, 0.3f, 1.0f);

        // Elevator cabin
        shapeRenderer->drawRectangle(elevatorX, elevatorY - elevatorHeight / 2,
            elevatorWidth, elevatorHeight, 0.6f, 0.6f, 0.6f, 1.0f);
    }

    // Doors
    float doorOpenAmount = elevator->getDoorOpenAmount();
    float doorWidth = elevatorWidth / 2.0f * (1.0f - doorOpenAmount);

    // Left door
    shapeRenderer->drawRectangle(elevatorX, elevatorY - elevatorHeight / 2,
        doorWidth, elevatorHeight, 0.5f, 0.5f, 0.5f, 1.0f);
    // Right door
    shapeRenderer->drawRectangle(elevatorX + elevatorWidth - doorWidth, elevatorY - elevatorHeight / 2,
        doorWidth, elevatorHeight, 0.5f, 0.5f, 0.5f, 1.0f);
}

// Draw floors and labels
void drawFloors(int width, int height) {
    for (int i = -1; i <= 6; i++) {
        float y = Consts::getFloorYPosition(i);
        shapeRenderer->drawRectangle(0.0f, y - 0.01f, 1.0f, 0.02f, 0.8f, 0.8f, 0.8f, 1.0f);
        textureRenderer->drawTexture(hallwayTexture,
            0.0f, y + 0.02f,
            1.0f - Consts::ELEVATOR_WIDTH,
            Consts::FLOOR_HEIGHT);
        textRenderer->renderText(
            (i == -1) ? "SU" : (i == 0) ? "PR" : std::to_string(i),
			0.05f, y + 0.15f, 0.5f, width, height);
    }
}

// Draw stickman
void drawStickman() {
    if (!stickman) return;

    float stickX = stickman->getX();
    float stickY = stickman->getY();

    float stickmanWidth = Consts::STICKMAN_WIDTH;
    float stickmanHeight = Consts::STICKMAN_HEIGHT;

    if (stickman->getFacingDirection() == StickmanState::STANDING) {
        textureRenderer->drawTexture(stickmanStandingTexture,
            stickX - stickmanWidth / 2,
            stickY - stickmanHeight / 2,
            stickmanWidth,
            stickmanHeight,
            1.0f,
            false);
    } else {
        textureRenderer->drawTexture(stickmanTexture,
            stickX - stickmanWidth / 2,
            stickY - stickmanHeight / 2,
            stickmanWidth,
            stickmanHeight,
            1.0f,
            stickman->getFacingDirection() == StickmanState::MOVING_LEFT);
    }
}

// Handle stickman position relative to elevator
void handleStickmanElevatorPosition() {
    if (stickman->isInsideElevator()) {
        stickman->setPosition(stickman->getX(), elevator->getYPosition() - (Consts::ELEVATOR_HEIGHT - Consts::STICKMAN_HEIGHT) / 2);

        stickman->setMoovable(elevator->isDoorOpen());

        // Izlazak iz lifta
        if (stickman->getX() < Consts::ELEVATOR_X && elevator->isDoorOpen()) {
            stickman->setInsideElevator(false);
            stickman->setFloor(elevator->getCurrentFloor());
            stickman->setMoovable(true);
        }

        // NOVO: Ako lift krene a stickman viri, izbaci ga
        if (elevator->isMoving()) {
            float stickmanLeftEdge = stickman->getX() - Consts::STICKMAN_WIDTH / 2;
            float elevatorLeftEdge = Consts::ELEVATOR_X;

            // Ako stickman viri van lifta, izbaci ga
            if (stickmanLeftEdge < elevatorLeftEdge) {
                stickman->setInsideElevator(false);
                stickman->setFloor(elevator->getCurrentFloor());
                stickman->setMoovable(true);
            }
        }
    } else {
        stickman->setMoovable(true);

        if (elevator->isDoorOpen() &&
            abs(stickman->getY() - elevator->getYPosition()) < 0.1f) {

            float stickmanLeftEdge = stickman->getX() - Consts::STICKMAN_WIDTH / 2;
            float stickmanRightEdge = stickman->getX() + Consts::STICKMAN_WIDTH / 2;
            float elevatorLeftEdge = Consts::ELEVATOR_X;
            float elevatorRightEdge = Consts::ELEVATOR_X + Consts::ELEVATOR_WIDTH;

            // Stickman je potpuno unutar lifta
            if (stickmanLeftEdge >= elevatorLeftEdge &&
                stickmanRightEdge <= elevatorRightEdge) {
                stickman->setInsideElevator(true);
            }
        }
    }
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Fullscreen setup
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
    glfwWindowHint(GLFW_RED_BITS, mode->redBits);
    glfwWindowHint(GLFW_GREEN_BITS, mode->greenBits);
    glfwWindowHint(GLFW_BLUE_BITS, mode->blueBits);
    glfwWindowHint(GLFW_REFRESH_RATE, mode->refreshRate);

    GLFWwindow* window = glfwCreateWindow(
        mode->width, mode->height, "2DElevator",
        NULL, NULL
    );

    if (!window) return endProgram("Window not created successfully.");

    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) return endProgram("GLEW failed to initialize.");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);

    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetKeyCallback(window, key_callback);

    // Create shaders
    unsigned int textShader = createShader("Shaders/text.vert", "Shaders/text.frag");
    unsigned int basicShader = createShader("Shaders/basic.vert", "Shaders/basic.frag");
    unsigned int textureShader = createShader("Shaders/texture.vert", "Shaders/texture.frag");

    // Initialize renderers
    buttonRenderer = new ButtonRenderer();
    buttonRenderer->setShader(basicShader);
    buttonRenderer->setup();

    textRenderer = new TextRenderer();
    textRenderer->setShader(textShader);
    if (!textRenderer->initialize("Resources/fonts/arial.ttf", Consts::FONT_SIZE)) {
        return endProgram("FreeType failed to initialize.");
    }
    textRenderer->setup();

    shapeRenderer = new ShapeRenderer();
    shapeRenderer->setShader(basicShader);
    shapeRenderer->setup();

    textureRenderer = new TextureRenderer();
    textureRenderer->setShader(textureShader);
    textureRenderer->setup();

    // Initialize game objects
    elevator = new Elevator();
    stickman = new Stickman(Consts::STICKMAN_START_X, Consts::STICKMAN_START_FLOOR);
    createButtons();

    // Load textures
    nameplateTexture = loadImageToTexture("Resources/nameplate.png");
    stickmanTexture = loadImageToTexture("Resources/stickman.png");
	stickmanStandingTexture = loadImageToTexture("Resources/stickmanstanding.png");
	controllsTexture = loadImageToTexture("Resources/controlls.png");
	hallwayTexture = loadImageToTexture("Resources/hallway.png");

	GLFWcursor* defaultCursor = loadImageToCursor("Resources/cursor.png");
	GLFWcursor* activeCursor = loadImageToCursor("Resources/cursoractive.png");
	glfwSetCursor(window, defaultCursor);

    FrameLimiter frameLimiter(Consts::TARGET_FPS);

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        frameLimiter.wait();

		stickman->standStill();
        processInput(window);

        elevator->update(deltaTime);

        handleStickmanElevatorPosition();

        if (elevator->getState() == DOOR_OPEN) {
            for (int i = 0; i < 8; i++) {
                if (getFloorIndex(buttons[i].label) == elevator->getCurrentFloor()) {
                    buttons[i].isPressed = false;
                }
            }
        }

        if (elevator->isFanOn()) {
            buttons[11].isPressed = true;
            glfwSetCursor(window, activeCursor);
        } else {
			buttons[11].isPressed = false;
            glfwSetCursor(window, defaultCursor);
        }
        for (size_t i = 8; i < 11; i++) {
            if (buttons[i].pressTimer > 0.0f) {
                buttons[i].pressTimer -= deltaTime;
                if (buttons[i].pressTimer <= 0.0f) {
                    buttons[i].pressTimer = 0.0f;
                    buttons[i].isPressed = false;
                }
            }
        }

        glClear(GL_COLOR_BUFFER_BIT);

        int width, height;
        glfwGetWindowSize(window, &width, &height);

        drawFloors(width, height);
        bool stickmanBehindDoors = false;
        if (stickman->isInsideElevator()) {
            float stickmanLeftEdge = stickman->getX() - Consts::STICKMAN_WIDTH / 2;
            float elevatorLeftEdge = Consts::ELEVATOR_X;
            stickmanBehindDoors = (stickmanLeftEdge >= elevatorLeftEdge);
        }

        if (stickmanBehindDoors) {
            drawElevator(false);
            drawStickman();
            drawElevator(true);
        } else {
            drawElevator(false);
            drawStickman();
        }

        for (const auto& btn : buttons) {
            buttonRenderer->drawButton(btn);
            textRenderer->renderText(btn.label, btn.x, btn.y, 0.3f, width, height);
        }

        shapeRenderer->drawLine(0.0f, -1.0f, 0.0f, 1.0f);

        float nameplateWidth = Consts::NAMEPLATE_WIDTH;
        float nameplateHeight = Consts::NAMEPLATE_HEIGHT;
        textureRenderer->drawTexture(nameplateTexture,
            -1.0f,
            1.0f - nameplateHeight,
            nameplateWidth,
            nameplateHeight,
            0.4f);
        textureRenderer->drawTexture(
			controllsTexture,
            -1.0f,
            -1.0f,
            nameplateWidth,
            nameplateHeight,
			0.4f
        );

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    delete textRenderer;
    delete shapeRenderer;
    delete textureRenderer;
    delete elevator;
    delete stickman;

    if (defaultCursor) glfwDestroyCursor(defaultCursor);
    if (activeCursor) glfwDestroyCursor(activeCursor);

    glDeleteProgram(textShader);
    glDeleteProgram(basicShader);
    glDeleteProgram(textureShader);
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}