#include <SFML/Graphics.hpp>
#include "game.h"
#include <ctime>
#include <string>
#include <filesystem>
#include <windows.h>

using namespace sf;
using namespace std;

struct GameWindow {
    RenderWindow window;
    Font font;
    Color ice{195, 220, 235};
    Color red{232, 60, 73}, blue{24, 114, 198}, yellow{255, 195, 59};
    Texture car[4], walk[2], carry[2], ambulance[2];
    Texture shop, tree, brokenTree, flagImage, straight, turn, crash, down;


    bool loadPictures() {
        string path = "assets/textures/";
        string names[4] = {"car_red", "car_yellow", "car_blue", "van_green"};
        for (int i = 0; i < 4; i++) {
            if (!car[i].loadFromFile(path + names[i] + ".png")) return false;
        }
        for (int i = 0; i < 2; i++) {
            string end = to_string(i + 1) + ".png";
            if (!walk[i].loadFromFile(path + "hero_walk_" + end)) return false;
            if (!carry[i].loadFromFile(path + "hero_skis_" + end)) return false;
            if (!ambulance[i].loadFromFile(path + "ambulance_" + end)) return false;
        }
        if (!shop.loadFromFile(path + "shop.png")) return false;
        if (!tree.loadFromFile(path + "tree.png")) return false;
        if (!brokenTree.loadFromFile(path + "tree_hit.png")) return false;
        if (!flagImage.loadFromFile(path + "flag.png")) return false;
        if (!straight.loadFromFile(path + "skier_straight.png")) return false;
        if (!turn.loadFromFile(path + "skier_turn.png")) return false;
        if (!crash.loadFromFile(path + "skier_crash.png")) return false;
        if (!down.loadFromFile(path + "hero_down.png")) return false;
        return true;
    }

    void picture(Texture& texture, int a, int b, int side = 1, Color tint = Color::White) {
        Sprite sprite(texture);
        sprite.setOrigin(texture.getSize().x / 2.f, texture.getSize().y / 2.f);
        sprite.setScale(2 * side, 2);
        sprite.setPosition(a, b);
        sprite.setColor(tint);
        window.draw(sprite);
    }

    void pressKey(Keyboard::Key key) {
        if (key == Keyboard::Escape) window.close();
        if (delayFrames > 0) return;
        if (key == Keyboard::Enter) {
            if (screen == "over") startGame();
            else if (screen == "result") {
                screen = "road";
                x = 400;
                y = 210;
                if (!skis) rentSkis();
            }
        }

        if (screen != "road" && screen != "slope") return;
        if (key == Keyboard::P) paused = !paused;
        if (paused || screen != "road") return;

        int oldX = x, oldY = y;
        if (key == Keyboard::Left && x > 40) x -= 40;
        if (key == Keyboard::Right && x < 760) x += 40;
        if (key == Keyboard::Up && y > 210) y -= 60;
        if (key == Keyboard::Down && y < 570) y += 60;

        if (oldX != x || oldY != y) frame = 1 - frame;
        if (!skis && y == 210 && abs(x - 400) <= 80) rentSkis();
        if (skis && y == 570) startSlope();
    }

    void box(int left, int top, int width, int height, Color color) {
        RectangleShape shape(Vector2f(width, height));
        shape.setPosition(left, top);
        shape.setFillColor(color);
        window.draw(shape);
    }

    void label(wstring words, int left, int top) {
        Text text(words, font, 18);
        text.setPosition(left, top);
        text.setFillColor(Color::Black);
        window.draw(text);
    }

    void player() {
        if (screen == "road") {
            if (skis) picture(carry[frame], x, y);
            else picture(walk[frame], x, y);
        }
        else if (delayFrames > 0) picture(crash, x, y);
        else if (direction == 0) picture(straight, x, y);
        else picture(turn, x, y, direction);
    }

    void drawRoad() {
        for (int i = 0; i < 8; i++) {
            picture(tree, 40 + i * 28, 155 + i % 2 * 22);
            picture(tree, 560 + i * 28, 155 + i % 2 * 22);
        }
        picture(shop, 400, 142);
        label(L"Прокат $10", 353, 78);
        box(0, 240, 800, 240, Color(95, 95, 95));
        box(0, 358, 800, 4, yellow);
        for (int a = 0; a < 800; a += 50) {
            box(a, 299, 26, 3, Color::White);
            box(a, 419, 26, 3, Color::White);
        }
        for (int i = 0; i < 4; i++) {
            int a = carX[i];
            int b = 270 + i * 60;
            if (speed[i] > 0) picture(car[i], a, b);
            else picture(car[i], a, b, -1);
        }
        if (skis) label(L"К склону ↓", 355, 604);
        if (delayFrames == 0) player();
        else {
            int a = crashX - delayFrames * 10 + 360;
            if (a < crashX) picture(down, crashX, crashY);
            picture(ambulance[delayFrames / 6 % 2], a, crashY);
        }
    }

    void drawSlope() {
        for (int i = 0; i < countGates; i++) {
            int b = y + 320 + i * 360 - distanceDown;
            Color flag = red;
            if (i % 2 == 1) flag = blue;
            box(gateX[i] - 80, b, 160, 3, ice);
            for (int side = -1; side <= 1; side += 2) {
                int a = gateX[i] + side * 80;
                picture(flagImage, a + 7 * side, b - 16, side, flag);
            }
            if (i == hitTree) picture(brokenTree, treeX[i], b + 180);
            else picture(tree, treeX[i], b + 180);
        }
        int finish = y + 320 + countGates * 360 - distanceDown;
        for (int i = 0; i < 40; i++) {
            box(i * 20, finish + i % 2 * 20, 20, 20, Color::Black);
        }
        player();
    }

    void drawGame() {
        window.clear(Color::White);

        if (paused) {
            label(L"Пауза", 375, 285);
            label(L"P — продолжить", 330, 320);
        }
        else if (screen == "road" || (screen == "over" && delayFrames > 0)) drawRoad();
        else if (screen == "slope" || (screen == "result" && delayFrames > 0)) drawSlope();
        else {
            if (screen == "over") label(L"Игра окончена", 338, 285);
            else if (skis) label(L"Финиш! +100 очков", 318, 285);
            else label(L"Лыжи сломаны", 335, 285);
            label(L"Enter — продолжить", 315, 320);
        }

        box(0, 0, 800, 32, Color::White);
        label(L"Очки: " + to_wstring(score), 12, 4);
        label(L"Деньги: $" + to_wstring(money), 202, 4);
        if (screen == "slope" || screen == "result") {
            label(L"Ворота: " + to_wstring(passed) + L"/12", 410, 4);
            label(L"Удары: " + to_wstring(hits) + L"/3", 620, 4);
        }
        window.display();
    }

    int run() {
        wchar_t path[32768];
        DWORD length = GetModuleFileNameW(nullptr, path, 32768);
        if (length == 0 || length >= 32768 || !SetCurrentDirectoryW(filesystem::path(path).parent_path().c_str())) {
            MessageBoxW(nullptr, L"Не удалось открыть папку игры.", L"Snow Pass", MB_ICONERROR);
            return 1;
        }
        if (!loadPictures()) {
            MessageBoxW(nullptr, L"Проверьте папку assets/textures рядом с SnowPass.exe.", L"Snow Pass", MB_ICONERROR);
            return 1;
        }
        srand(time(0));
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            MessageBoxW(nullptr, L"Не удалось загрузить шрифт Arial.", L"Snow Pass", MB_ICONERROR);
            return 1;
        }
        window.create(VideoMode(800, 640), "Snow Pass", Style::Close);
        window.setFramerateLimit(60);
        window.setKeyRepeatEnabled(false);
        startGame();

        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) window.close();
                if (event.type == Event::KeyPressed) pressKey(event.key.code);
            }
            if (!window.isOpen()) break;

            if (delayFrames > 0) {
                drawGame();
                delayFrames--;
                continue;
            }
            if (!paused && screen == "road") moveCars();
            if (!paused && screen == "slope") {
                direction = 0;
                if (Keyboard::isKeyPressed(Keyboard::Left) && x > 40) direction = -1;
                if (Keyboard::isKeyPressed(Keyboard::Right) && x < 760) direction = 1;
                x += direction * 5;
                if (Keyboard::isKeyPressed(Keyboard::Down)) ski(5);
                else ski(3);
            }
            drawGame();
        }
        return 0;
    }
};

int main() {
    GameWindow game;
    return game.run();
}

