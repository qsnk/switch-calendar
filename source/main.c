#include <stdio.h>
#include <time.h>

#include <switch.h>

#include "cursor.h"

const int CONSOLE_WIDTH = 80;
const int CONSOLE_HEIGHT = 40;

char* monthFromInt(int mon) {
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

char* weekDayFromInt(int wday) {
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

void renderMonth(struct tm* t) {
    int centerY = (int)(CONSOLE_HEIGHT / 2);
    int offset = t->tm_wday > 0 ? t->tm_wday - 1 : 6;
    int sinceMonday = offset;

    // Print cursor position
    cursorShowPosition();
    
    // Move cursor to {x=7; y=20}
    cursorMoveToPosition(10, centerY);

    // Print Mon, Year & days of week 
    printf("%s, %d\n\n", monthFromInt(t->tm_mon), t->tm_year + 1900);
    printf("Mon Tue Wed Thu Fri Sat Sun\n");
    
    for (int i = 0; i < offset; i++) {
        cursorMoveRight(4); // move cursor 4 columns right (3 chars for week day and 1 between it)
    }
    
    for (int day = 1; day <= getNumDaysInMonth(t->tm_year, t->tm_mon); day++) {
        if (sinceMonday % 7 == 0) { 
            sinceMonday = 0;
            printf("\n\r");
        }

        cursorMoveRight(1);
        printf("%02d", day);
        cursorMoveRight(1);
        
        // printf("\x1b[1C%02d", day); // move cursor 1 column right and print day
        // printf("\x1b[1C"); // move cursor 1 columns right (space between week days)
        sinceMonday++;
    }
}
 
int main() {
    PadState pad;
    PrintConsole* console = NULL;
    ConsoleCursor* cursor = cursorInit(0, 0);

    consoleInit(console);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    padInitializeDefault(&pad);
    
    time_t timestamp = time(NULL);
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
