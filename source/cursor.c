#include <stdio.h>

#include "cursor.h"

static ConsoleCursor cursor = {0};

ConsoleCursor* cursorInit(int posX, int posY) {
    cursor.x = posX;
    cursor.y = posY;
    return &cursor;
}

void cursorShowPosition() {
    printf("Cursor: {x=%d, y=%d}\n", cursor.x, cursor.y);
}

void cursorMoveUp(int n) {
    cursor.y = cursor.y - n;
    printf("\x1b[%d;%dH", cursor.x, cursor.y);
}

void cursorMoveDown(int n) {
    cursor.y = cursor.y + n;
    printf("\x1b[%d;%dH", cursor.x, cursor.y);
}

void cursorMoveRight(int n) {
    cursor.x = cursor.x + n;
    printf("\x1b[%d;%dH", cursor.x, cursor.y);
}

void cursorMoveLeft(int n) {
    cursor.x = cursor.x - n;
    printf("\x1b[%d;%dH", cursor.x, cursor.y);
}

void cursorResetPosition(void) {
    cursor.x = 0;
    cursor.y = 0;
    printf("\x1b[%d;%dH", cursor.x, cursor.y);
}

void cursorMoveToPosition(int x, int y) {
    cursor.x = x;
    cursor.y = y;
    printf("\x1b[%d;%dH", cursor.x, cursor.y);
}
