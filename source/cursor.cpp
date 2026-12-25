#include <iostream>
#include <format>

#include "cursor.hpp"

static ConsoleCursor cursor = {0};

ConsoleCursor* cursorInit(int posX, int posY) {
    cursor.x = posX;
    cursor.y = posY;
    return &cursor;
}

void cursorShowPosition() {
    std::cout << std::format("Cursor: (x={}, y={})\n", cursor.x, cursor.y);
}

void cursorMoveUp(int n) {
    cursor.y = cursor.y - n;
    std::cout << std::format("\x1b[{};{}H", cursor.x, cursor.y);
}

void cursorMoveDown(int n) {
    cursor.y = cursor.y + n;
    std::cout << std::format("\x1b[{};{}H", cursor.x, cursor.y);
}

void cursorMoveRight(int n) {
    cursor.x = cursor.x + n;
    std::cout << std::format("\x1b[{};{}H", cursor.x, cursor.y);
}

void cursorMoveLeft(int n) {
    cursor.x = cursor.x - n;
    std::cout << std::format("\x1b[{};{}H", cursor.x, cursor.y);
}

void cursorResetPosition(void) {
    cursor.x = 0;
    cursor.y = 0;
    std::cout << std::format("\x1b[{};{}H", cursor.x, cursor.y);
}

void cursorMoveToPosition(int x, int y) {
    cursor.x = x;
    cursor.y = y;
    std::cout << std::format("\x1b[{};{}H", cursor.x, cursor.y);
}
