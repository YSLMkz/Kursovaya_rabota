#include <gtest/gtest.h>
#include "game.h"

TEST(Game, Start) {
    startGame();
    EXPECT_EQ(money, 40);
    EXPECT_EQ(score, 0);
    EXPECT_FALSE(skis);
}

TEST(Shop, RentSkis) {
    startGame();
    rentSkis();
    EXPECT_EQ(money, 30);
    EXPECT_TRUE(skis);
}

TEST(Shop, NoMoney) {
    startGame();
    money = 0;
    rentSkis();
    EXPECT_FALSE(skis);
    EXPECT_EQ(screen, "over");
}

TEST(Road, CarHit) {
    startGame();
    y = 270;
    carX[0] = x;
    moveCars();
    EXPECT_EQ(money, 30);
    EXPECT_EQ(y, 570);
}

TEST(Score, MinimumZero) {
    startGame();
    addPoints(-10);
    EXPECT_EQ(score, 0);
}

TEST(Score, Bonus) {
    startGame();
    addPoints(1000);
    EXPECT_EQ(money, 50);
}

TEST(Slope, PassGate) {
    startGame();
    startSlope();
    gateX[0] = x;
    ski(320);
    EXPECT_EQ(score, 10);
    EXPECT_EQ(passed, 1);
}

TEST(Slope, MissGate) {
    startGame();
    startSlope();
    score = 20;
    gateX[0] = 200;
    ski(320);
    EXPECT_EQ(score, 10);
    EXPECT_EQ(passed, 0);
}

TEST(Slope, ThirdHit) {
    startGame();
    rentSkis();
    startSlope();
    hits = 2;
    treeX[0] = x;
    distanceDown = 499;
    ski(3);
    EXPECT_FALSE(skis);
    EXPECT_EQ(screen, "result");
}

TEST(Slope, Finish) {
    startGame();
    startSlope();
    distanceDown = 4639;
    ski(3);
    EXPECT_EQ(score, 100);
    EXPECT_EQ(screen, "result");
}

TEST(Road, LastMoney) {
    startGame();
    money = 10;
    rentSkis();
    y = 270;
    carX[0] = x;
    moveCars();
    EXPECT_EQ(money, 0);
    EXPECT_EQ(screen, "over");
}
