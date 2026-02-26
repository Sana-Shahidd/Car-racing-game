#ifndef GAME_H
#define GAME_H

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <windows.h>   // GetAsyncKeyState

// ---------------- GLOBALS ----------------
extern int width, height;
extern int lanes;
extern int laneWidth;
extern int carWidth, carHeight;
extern bool gameOver;

// ---------------- STRUCTS ----------------
typedef struct Car {
    int x, y;
    int lane;      // 0..lanes-1
    int color;
    int score;
    int lives;
    char label[20];
} Car;

typedef struct Obstacle {
    int x, y;
    int w, h;
    int lane;
    int speed;
    bool isNitro;
    struct Obstacle* next;
} Obstacle;

typedef struct ObstacleQueue {
    Obstacle* front;
    Obstacle* rear;
} ObstacleQueue;

// ---------------- TIMER ----------------
int remainingTime();
void resetStartTime();

// ---------------- SCREEN ----------------
void initScreen();
void prepareFrame();
void swapPages();

// ---------------- LANES ----------------
int laneStartX(int lane);
int laneEndX(int lane);

// ---------------- ROAD ----------------
void drawRoad();

// ---------------- TEXT ----------------
void drawBoldText(int x,int y,char* text,int size);

// ---------------- CAR ----------------
void drawCar(Car* car);
void moveCar(Car* car,int dx,int dy);

// Lane switching (snap + penalty)
void switchLane(Car* car, int dir, int penalty);

// ---------------- OBSTACLES ----------------
void initObstacleQueue(ObstacleQueue* q);
void enqueueObstacle(ObstacleQueue* q,Obstacle* o);
void moveObstacles(ObstacleQueue* q);
void drawObstacles(ObstacleQueue* q,int level);
void clearObstacles(ObstacleQueue* q);

// speed based on level
int levelSpeed(int level);

// draw spike obstacle (triangle)
void drawSpikeObstacle(int x, int y, int w, int h, int color);

// ---------------- COLLISION ----------------
void checkCollision(Car* car,ObstacleQueue* q,int level);

// ---------------- UI ----------------
void drawLeaderboard(Car* c1,Car* c2,int level,int lanePenalty);

// ---------------- MESSAGES ----------------
void displayLevelComplete(int level);
void displayFinalWinner(Car* c1,Car* c2);

#endif