#pragma once
#include <cstdlib>
#include <string>

int frame, direction, delayFrames, crashX, crashY, hitTree;
int money, score, nextBonus;
int x, y;
int carX[4] = {40, 260, 570, 740};
int speed[4] = {2, 3, -2, -3};
bool skis, paused;
std::string screen;

const int countGates = 12;
int gateX[countGates], treeX[countGates];
int distanceDown, hits, passed;

void startGame() {
    delayFrames = 0;
    frame = 0;
    money = 40;
    score = 0;
    nextBonus = 1000;
    x = 400;
    y = 570;
    skis = false;
    paused = false;
    screen = "road";
}

void startSlope() {
    screen = "slope";
    x = 400;
    y = 160;
    distanceDown = 0;
    direction = 0;
    hitTree = -1;
    hits = 0;
    passed = 0;
    for (int i = 0; i < countGates; i++) {
        gateX[i] = 180 + rand() % 441;
        treeX[i] = 80 + rand() % 641;
    }
}

void rentSkis() {
    if (money < 10) {
        screen = "over";
        return;
    }
    money -= 10;
    skis = true;
}

void moveCars() {
    for (int i = 0; i < 4; i++) {
        carX[i] += speed[i];
        if (carX[i] > 850) carX[i] = -50;
        if (carX[i] < -50) carX[i] = 850;

        int carY = 270 + i * 60;
        if (y == carY && abs(x - carX[i]) < 60) {
            crashX = x;
            crashY = y;
            delayFrames = 75;
            money -= 10;
            x = 400;
            if (skis) y = 210;
            else y = 570;
            if (money <= 0) {
                money = 0;
                screen = "over";
            }
        }
    }
}

void addPoints(int points) {
    score += points;
    if (score < 0) score = 0;
    if (score >= nextBonus) {
        money += 10;
        nextBonus += 1000;
    }
}

void ski(int step) {
    int oldDistance = distanceDown;
    distanceDown += step;

    for (int i = 0; i < countGates; i++) {
        int gate = 320 + i * 360;
        int tree = gate + 180;

        if (oldDistance < gate && distanceDown >= gate) {
            if (abs(x - gateX[i]) <= 80) {
                addPoints(10);
                passed++;
            } else {
                addPoints(-10);
            }
        }

        if (oldDistance < tree && distanceDown >= tree && abs(x - treeX[i]) < 34) {
            delayFrames = 30;
            hitTree = i;
            hits++;
            if (hits == 3) {
                skis = false;
                screen = "result";
                return;
            }
        }
    }

    if (distanceDown >= 320 + countGates * 360) {
        addPoints(100);
        screen = "result";
    }
}



