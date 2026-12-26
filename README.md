# Snow Pass

Одиночная игра для Windows. Нужны Visual Studio с поддержкой C++, CMake, Git и интернет для первой сборки. Игра использует системный шрифт Arial.

## Сборка и запуск

Откройте PowerShell в папке с CMakeLists.txt. Команды для Visual Studio выполняйте по очереди.

```powershell
cmake -S . -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\SnowPass.exe
```

CMake подключает SFML и GoogleTest и копирует assets к игре. В tests.cpp находятся 11 проверок правил из game.h. Код управления и графики находится в main.cpp.

## Управление

Стрелками перейдите дорогу к прокату в центре и вернитесь к нижнему краю экрана. На спуске удерживайте стрелки влево и вправо, вниз для ускорения. P ставит игру на паузу, Enter продолжает после заезда или начинает новую игру после проигрыша, Esc закрывает окно.

Правила и текстуры взяты из проекта https://github.com/YSLMkz/horace-skiing.
