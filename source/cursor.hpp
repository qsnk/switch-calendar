#pragma once

typedef struct ConsoleCursor {
    int x;
    int y;
} ConsoleCursor;

ConsoleCursor* cursorInit(int posX, int posY);
void cursorShowPosition(void);

void cursorMoveUp(int n);
void cursorMoveDown(int n);
void cursorMoveRight(int n);
void cursorMoveLeft(int n);

void cursorResetPosition(void);
void cursorMoveToPosition(int x, int y);

