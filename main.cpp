#include "game.h"

// helper: create obstacle or nitro with speed based on level
static Obstacle* createObstacle(int lane, int y, bool isNitro, int level) {
    Obstacle* o = (Obstacle*)malloc(sizeof(Obstacle));
    o->lane = lane;
    o->isNitro = isNitro;

    o->w = isNitro ? 24 : 40;
    o->h = isNitro ? 24 : 50;

    // center aligned in lane
    o->x = laneStartX(lane) + (laneWidth / 2) - (o->w / 2);
    o->y = y;

    // speed increases with level
    o->speed = levelSpeed(level);

    o->next = NULL;
    return o;
}

static void spawnLevelObjects(ObstacleQueue* q, int level) {
    // mix: obstacles + rewards
    enqueueObstacle(q, createObstacle(0, -200, false, level));
    enqueueObstacle(q, createObstacle(1, -420, true,  level));
    enqueueObstacle(q, createObstacle(0, -680, false, level));
    enqueueObstacle(q, createObstacle(1, -950, false, level));
    enqueueObstacle(q, createObstacle(0, -1200,true,  level));
    enqueueObstacle(q, createObstacle(1, -1500,false, level));
}

int main() {
    initwindow(width, height, "2 Player Car Lane Game");
    initScreen();

    // lane switching penalty
    const int LANE_SWITCH_PENALTY = 2;

    // Player 1
    Car p1;
    p1.lane = 0;
    p1.x = laneStartX(0) + (laneWidth / 2) - (carWidth / 2); // centered
    p1.y = height - 120;
    p1.color = CYAN;
    p1.score = 0;
    p1.lives = 3;
    sprintf(p1.label, "P1");

    // Player 2
    Car p2;
    p2.lane = 1;
    p2.x = laneStartX(1) + (laneWidth / 2) - (carWidth / 2); // centered
    p2.y = height - 120;
    p2.color = LIGHTBLUE;
    p2.score = 0;
    p2.lives = 3;
    sprintf(p2.label, "P2");

    ObstacleQueue q;
    initObstacleQueue(&q);

    int level = 1;
    resetStartTime();
    spawnLevelObjects(&q, level);

    // press-once flags (prevents switching many times while key held)
    static bool p1LeftHeld = false, p1RightHeld = false;
    static bool p2LeftHeld = false, p2RightHeld = false;

    while (!gameOver) {

        // end if both players dead
        if (p1.lives <= 0 && p2.lives <= 0) break;

        // level complete by time
        if (remainingTime() <= 0) {
            displayLevelComplete(level);
            level++;

            if (level > 3) break; // only 3 levels

            clearObstacles(&q);
            initObstacleQueue(&q);
            resetStartTime();
            spawnLevelObjects(&q, level);
        }

        // -------- INPUT (LANE SWITCHING) --------
        // Player 1: A/D
        if ((GetAsyncKeyState('A') & 0x8000) && !p1LeftHeld) {
            switchLane(&p1, -1, LANE_SWITCH_PENALTY);
            p1LeftHeld = true;
        }
        if (!(GetAsyncKeyState('A') & 0x8000)) p1LeftHeld = false;

        if ((GetAsyncKeyState('D') & 0x8000) && !p1RightHeld) {
            switchLane(&p1, +1, LANE_SWITCH_PENALTY);
            p1RightHeld = true;
        }
        if (!(GetAsyncKeyState('D') & 0x8000)) p1RightHeld = false;

        // Player 2: Left/Right arrows
        if ((GetAsyncKeyState(VK_LEFT) & 0x8000) && !p2LeftHeld) {
            switchLane(&p2, -1, LANE_SWITCH_PENALTY);
            p2LeftHeld = true;
        }
        if (!(GetAsyncKeyState(VK_LEFT) & 0x8000)) p2LeftHeld = false;

        if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) && !p2RightHeld) {
            switchLane(&p2, +1, LANE_SWITCH_PENALTY);
            p2RightHeld = true;
        }
        if (!(GetAsyncKeyState(VK_RIGHT) & 0x8000)) p2RightHeld = false;

        // Optional vertical movement (keep or remove)
        // Uncomment if you want up/down too:
        // if (GetAsyncKeyState('W') & 0x8000) moveCar(&p1, 0, -6);
        // if (GetAsyncKeyState('S') & 0x8000) moveCar(&p1, 0,  6);
        // if (GetAsyncKeyState(VK_UP) & 0x8000)   moveCar(&p2, 0, -6);
        // if (GetAsyncKeyState(VK_DOWN) & 0x8000) moveCar(&p2, 0,  6);

        // -------- UPDATE --------
        moveObstacles(&q);
        checkCollision(&p1, &q, level);
        checkCollision(&p2, &q, level);

        // -------- DRAW --------
        prepareFrame();

        drawRoad();
        drawLeaderboard(&p1, &p2, level, LANE_SWITCH_PENALTY);
        drawObstacles(&q, level);
        drawCar(&p1);
        drawCar(&p2);

        swapPages();
        delay(16);
    }

    displayFinalWinner(&p1, &p2);

    delay(2000);
    clearObstacles(&q);
    closegraph();
    return 0;
}