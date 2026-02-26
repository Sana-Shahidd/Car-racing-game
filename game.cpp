#include "game.h"

// ---------------- GLOBAL DEFINITIONS ----------------
int width = 1200, height = 600;
int lanes = 2;
int laneWidth = 260;
int carWidth = 22, carHeight = 32;
bool gameOver = false;

static int startTime = 0;
static int activePage = 0;
static int visualPage = 1;

// ---------------- SPEED PER LEVEL ----------------
int levelSpeed(int level){
    if(level == 1) return 4;   // slow
    if(level == 2) return 7;   // faster
    return 10;                 // fastest (level 3+)
}

// ---------------- TIMER ----------------
int remainingTime() {
    return 30 - (int)(time(NULL) - startTime); // 30 seconds per level
}

void resetStartTime() {
    startTime = (int)time(NULL);
}

// ---------------- SCREEN ----------------
void initScreen() {
    activePage = 0;
    visualPage = 1;
    setactivepage(activePage);
    setvisualpage(visualPage);
    cleardevice();
}

void prepareFrame() {
    setactivepage(activePage);
    cleardevice();
}

void swapPages() {
    setvisualpage(activePage);
    int temp = activePage;
    activePage = visualPage;
    visualPage = temp;
}

// ---------------- LANES ----------------
int laneStartX(int lane) { return 350 + lane * laneWidth; }
int laneEndX(int lane)   { return laneStartX(lane) + laneWidth; }

// ---------------- ROAD ----------------
void drawRoad() {
    setcolor(WHITE);
    rectangle(320, 20, 320 + lanes * laneWidth, height - 20);

    setcolor(YELLOW);
    for (int i = 1; i < lanes; i++)
        line(320 + i * laneWidth, 20, 320 + i * laneWidth, height - 20);
}

// ---------------- BOLD TEXT ----------------
void drawBoldText(int x, int y, char* text, int size) {
    settextstyle(DEFAULT_FONT, HORIZ_DIR, size);
    outtextxy(x, y, text);
    outtextxy(x + 1, y, text);
}

// ---------------- CAR ----------------
void drawCar(Car* car) {
    setfillstyle(SOLID_FILL, car->color);
    bar(car->x, car->y, car->x + carWidth, car->y + carHeight);

    setcolor(WHITE);
    outtextxy(car->x, car->y - 14, car->label);
}

void moveCar(Car* car, int dx, int dy) {
    car->x += dx;
    car->y += dy;

    if (car->y < 30) car->y = 30;
    if (car->y + carHeight > height - 30) car->y = height - carHeight - 30;

    int left  = laneStartX(car->lane);
    int right = laneEndX(car->lane) - carWidth;

    if (car->x < left) car->x = left;
    if (car->x > right) car->x = right;
}

// ---------------- LANE SWITCHING ----------------
void switchLane(Car* car, int dir, int penalty) {
    int newLane = car->lane + dir;
    if (newLane < 0 || newLane >= lanes) return;

    car->lane = newLane;

    // snap car to lane center
    car->x = laneStartX(car->lane) + (laneWidth / 2) - (carWidth / 2);

    // penalty on lane switching
    car->score -= penalty;
    if (car->score < 0) car->score = 0;
}

// ---------------- OBSTACLES ----------------
void initObstacleQueue(ObstacleQueue* q) { q->front = q->rear = NULL; }

void enqueueObstacle(ObstacleQueue* q, Obstacle* o) {
    o->next = NULL;
    if (!q->rear) q->front = q->rear = o;
    else {
        q->rear->next = o;
        q->rear = o;
    }
}

void moveObstacles(ObstacleQueue* q) {
    Obstacle* o = q->front;
    while (o) {
        o->y += o->speed;
        if (o->y > height) o->y = -300;
        o = o->next;
    }
}

// triangle/spike obstacle
void drawSpikeObstacle(int x, int y, int w, int h, int color) {
    setfillstyle(SOLID_FILL, color);
    setcolor(color);

    int pts[8];
    pts[0] = x + (w / 2);  pts[1] = y;        // top
    pts[2] = x;            pts[3] = y + h;    // bottom-left
    pts[4] = x + w;        pts[5] = y + h;    // bottom-right
    pts[6] = x + (w / 2);  pts[7] = y;        // close

    fillpoly(4, pts);
}

void drawObstacles(ObstacleQueue* q, int level) {
    Obstacle* o = q->front;
    while (o) {
        if (o->y + o->h > 0 && o->y < height) {

            if (o->isNitro) {
                setfillstyle(SOLID_FILL, GREEN);
                fillellipse(o->x + 12, o->y + 12, 10, 10);
            } else {
                int obstacleColor = (level == 1 ? MAGENTA : (level == 2 ? RED : LIGHTRED));
                drawSpikeObstacle(o->x, o->y, o->w, o->h, obstacleColor);
            }
        }
        o = o->next;
    }
}

void clearObstacles(ObstacleQueue* q) {
    Obstacle* o = q->front;
    while (o) {
        Obstacle* tmp = o;
        o = o->next;
        free(tmp);
    }
    q->front = q->rear = NULL;
}

// ---------------- COLLISION ----------------
void checkCollision(Car* car, ObstacleQueue* q, int level) {
    Obstacle* o = q->front;
    while (o) {
        if (o->lane == car->lane &&
            car->x < o->x + o->w && car->x + carWidth > o->x &&
            car->y < o->y + o->h && car->y + carHeight > o->y) {

            if (o->isNitro) car->score += (level == 1 ? 5 : (level == 2 ? 10 : 15));
            else { car->score -= 5; car->lives--; }

            o->y = -300; // reset
        }
        o = o->next;
    }
}

// ---------------- LEADERBOARD ----------------
void drawLeaderboard(Car* c1, Car* c2, int level, int lanePenalty) {
    setcolor(WHITE);
    rectangle(20, 20, 320, height - 20);

    drawBoldText(60, 40, (char*)"LEADERBOARD", 3);

    int boxW = 240, boxH = 110;
    char s[60];

    // Player 1
    rectangle(40, 110, 40 + boxW, 110 + boxH);
    drawBoldText(60, 120, (char*)"PLAYER 1", 2);
    sprintf(s, "Score: %d", c1->score);
    drawBoldText(60, 150, s, 2);
    sprintf(s, "Lives: %d", c1->lives);
    drawBoldText(60, 180, s, 2);

    // Player 2
    rectangle(40, 260, 40 + boxW, 260 + boxH);
    drawBoldText(60, 270, (char*)"PLAYER 2", 2);
    sprintf(s, "Score: %d", c2->score);
    drawBoldText(60, 300, s, 2);
    sprintf(s, "Lives: %d", c2->lives);
    drawBoldText(60, 330, s, 2);

    // Level + time
    sprintf(s, "LEVEL: %d", level);
    drawBoldText(60, 420, s, 2);
    sprintf(s, "TIME: %d", remainingTime());
    drawBoldText(60, 450, s, 2);

    // Lane penalty + Controls
    sprintf(s, "Lane Switch: -%d Score", lanePenalty);
    drawBoldText(60, 480, s, 1);
    drawBoldText(60, 495, (char*)"P1: A/D   P2: <- / ->", 1);

    // Legend
    int legendX = 60, legendY = 525;

    setfillstyle(SOLID_FILL, GREEN);
    fillellipse(legendX, legendY, 10, 10);
    drawBoldText(legendX + 20, legendY - 8, (char*)"+ Reward", 1);

    setfillstyle(SOLID_FILL, level == 1 ? MAGENTA : RED);
    bar(legendX, legendY + 25, legendX + 20, legendY + 45);
    drawBoldText(legendX + 30, legendY + 25, (char*)"- Obstacle", 1);
}

// ---------------- MESSAGES ----------------
void displayLevelComplete(int level) {
    cleardevice();
    char msg[60];
    sprintf(msg, "LEVEL %d COMPLETE!", level);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 5);
    setcolor(WHITE);
    outtextxy(width / 2 - 250, height / 2, msg);
    delay(1500);
}

void displayFinalWinner(Car* c1, Car* c2) {
    cleardevice();
    char msg[80];

    if (c1->score > c2->score) sprintf(msg, "PLAYER 1 WINS!");
    else if (c2->score > c1->score) sprintf(msg, "PLAYER 2 WINS!");
    else sprintf(msg, "IT'S A TIE!");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 6);
    setcolor(WHITE);
    outtextxy(width / 2 - 240, height / 2, msg);
}