#pragma once

struct Pos {
    int x;
    int y;

    bool operator==(const Pos&) const = default;
};
