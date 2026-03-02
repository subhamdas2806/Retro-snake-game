# Retro Snake
*yes the repo is called what it's called. no i will not be changing it.*

![C++](https://img.shields.io/badge/C++-20-blue?style=flat-square&logo=cplusplus)
![raylib](https://img.shields.io/badge/raylib-5.5-brightgreen?style=flat-square)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey?style=flat-square)
![Status](https://img.shields.io/badge/bugs-fixed%20(probably)-yellow?style=flat-square)

Snake game in C++ with raylib. Nokia green aesthetic. You eat food, you grow, you die, you start over. You know how snake works.

This is my first real C++ project — and yes, I know it's just snake. Everyone starts somewhere and apparently I started here, debugging a typo for 20 minutes and accidentally making the food invisible. It's not groundbreaking software. It's snake. But it compiles, it runs, the food shows up (eventually), and I built it myself, so it stays.

---

## Table of Contents

- [Preview](#preview)
- [Controls](#controls)
- [Building](#building)
- [Project Structure](#project-structure)
- [Credits](#credits)

---

## Preview

![screenshot 1](screenshot/1STscreenshot.png)
![screenshot 2](screenshot/2NDscreenshot.png)

---

## Controls

| Key | Action |
|-----|--------|
| Arrow Up | Move Up |
| Arrow Down | Move Down |
| Arrow Left | Move Left |
| Arrow Right | Move Right |

Starts paused, press any arrow key to go. You will immediately run into a wall on your first run. Everyone does.

---

## Building

You need MSYS2 with the UCRT64 environment. Install raylib through pacman:

```bash
pacman -S mingw-w64-ucrt-x86_64-raylib
```

Then compile:

```bash
g++ -std=c++20 "Fuckass-Snake-Game.cpp" -o snake.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Make sure `food.png` and the `Sounds/` folder are sitting next to the exe or the game will launch with invisible food and no audio. Ask me how I know.

```bash
./snake.exe
```

---

## Project Structure

```
├── Fuckass-Snake-Game.cpp   # main source
├── Header.hpp               # constants, colors, includes
├── food.png                 # the thing you chase
└── Sounds/
    ├── eat.mp3
    └── wall.mp3
```

---

## Credits

- [raylib](https://github.com/raysan5/raylib) by Ramon Santamaria — good library, go star it
- [educ8s](https://www.youtube.com/@educ8s) on YouTube — where this project started
- Stack Overflow — obviously
- Claude — debugged like 6 bugs in one conversation

---

## License

Do whatever tf you want