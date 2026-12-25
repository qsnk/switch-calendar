#include <iostream>
#include <format>
// #include <print>
#include <time.h>

#include <switch.h>

#include "cursor.hpp"

const int CONSOLE_WIDTH = 80;
const int CONSOLE_HEIGHT = 40;

static auto DAYS_OF_WEEKS = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};

std::string monthFromInt(int mon) {
    switch (mon + 1) {
        case 1: return "January";
        case 2: return "February";
        case 3: return "March";
        case 4: return "April";
        case 5: return "May";
        case 6: return "June";
        case 7: return "July";
        case 8: return "August";
        case 9: return "September";
        case 10: return "October";
        case 11: return "November";
        case 12: return "December";
        default: return "Unknown";
    }
}

std::string weekDayFromInt(int wday) {
    switch (wday) {
        case 0: return "Sun";
        case 1: return "Mon";
        case 2: return "Tue";
        case 3: return "Wed";
        case 4: return "Thu";
        case 5: return "Fri";
        case 6: return "Sat";
        default: return "Unknown";
    }
}

int getNumDaysInMonth(int year, int mon) {
    struct tm t = {0};
    t.tm_year = year;
    t.tm_mon = mon + 1;
    t.tm_mday = 0;
    t.tm_isdst = -1;
    mktime(&t);
    return t.tm_mday;
}

void printHeader(struct tm* t) {
    // Print Mon, Year & days of week 
    std::cout << std::format("{}, {}\n\n", monthFromInt(t->tm_mon), t->tm_year + 1900);

    for (auto day: DAYS_OF_WEEKS) {
        std::cout << std::format("|{:^5}|", day);
    }

    std::cout << std::endl;
}

void renderMonth(struct tm* t) {
    int centerY = (int)(CONSOLE_HEIGHT / 2);
    int offset = t->tm_wday > 0 ? t->tm_wday - 1 : 6;
    int sinceMonday = offset;

    // Print cursor position
    cursorShowPosition();
    
    // Move cursor to {x=7; y=20}
    cursorMoveToPosition(10, centerY);

    printHeader(t);
    
    for (int i = 0; i < offset; i++) {
        std::cout << std::format("|{:^5}|", "");
    }
    
    for (int day = 1; day <= getNumDaysInMonth(t->tm_year, t->tm_mon); day++) {
        if (sinceMonday != 0 && sinceMonday % 7 == 0) { 
            sinceMonday = 0;
            std::cout << std::endl;
        }

        std::cout << std::format("|{:^5}|", day);

        // cursorMoveRight(1);
        // printf("%02d", day);
        // cursorMoveRight(1);
        
        // printf("\x1b[1C%02d", day); // move cursor 1 column right and print day
        // printf("\x1b[1C"); // move cursor 1 columns right (space between week days)
        sinceMonday++;
    }
}
 
int main() {
    PadState pad;
    PrintConsole* console = nullptr;
    ConsoleCursor* cursor = cursorInit(0, 0);

    consoleInit(console);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    
    time_t timestamp = time(nullptr);
    struct tm* localt = localtime(&timestamp);
    localt->tm_mday = 1;
    mktime(localt);

    renderMonth(localt);

    while(appletMainLoop()) {
        padUpdate(&pad);
        consoleUpdate(console);
        
        u64 kPressed = padGetButtonsDown(&pad);
        if (kPressed & HidNpadButton_Plus) break;
        if (kPressed & HidNpadButton_Left) {
            consoleClear();
            localt->tm_mon = localt->tm_mon - 1;
            mktime(localt);
            renderMonth(localt);  
        } 
        if (kPressed & HidNpadButton_Right) {
            consoleClear();
            localt->tm_mon = localt->tm_mon + 1;
            mktime(localt);
            renderMonth(localt);
        } 
    }
    
    consoleExit(console);
    return 0;
}
