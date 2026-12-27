#pragma once

namespace Config {

// ----------------------- WINDOW ----------------------- 
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 960;

constexpr int LOGICAL_WIDTH = 224;
constexpr int LOGICAL_HEIGHT = 256;

constexpr int CELL_SIZE = 8;

// ----------------------- MOVEMENT ----------------------- 
enum class Direction { UP, DOWN, LEFT, RIGHT};

// ----------------------- HUD ----------------------- 
constexpr int HUD_HEIGHT = 24;
}
