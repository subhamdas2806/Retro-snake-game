#pragma once

#include "raylib.h"
#include "raymath.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <string>
#include <deque>
const int cellSize = 30;
const int cellCount = 25;
const int screenWidth  = cellSize * cellCount;
const int screenHeight = cellSize * cellCount;

Color nokiabg = { 168, 205, 8,255 };
Color nokiagreen = { 52, 75, 4,255 };
int cellsize = 30;
int cellcount = 25;
int offset = 75;//border and shi spacing

using namespace std;