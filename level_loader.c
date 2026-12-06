#include "level_loader.h"
#include <ncurses.h>
#include <stddef.h>

static const char matrixStart[FIELD_MAX_H][FIELD_MAX_W + 1] = {
    "------------------------------------",
    "|****************||****************|",
    "|*-----*-------*||*-------*-----*|",
    "|*|   |*|     |*||*|     |*|   |*|",
    "|*-----*-------*--*-------*-----*|",
    "|**********************************|",
    "|*-----*--*------------*--*-----*|",
    "|*-----*||*------------*||*-----*|",
    "|*******||******||******||*******|",
    "-------*||----- || -----||*-------",
    "      |*||----- -- -----||*|      ",
    "      |*||              ||*|      ",
    "      |*|| ----    ---- ||*|      ",
    "-------*-- |          | --*-------",
    "       *   |          |   *       ",
    "-------*-- |          | --*-------",
    "      |*|| ------------ ||*|      ",
    "      |*||              ||*|      ",
    "      |*|| ------------ ||*|      ",
    "-------*-- ------------ --*-------",
    "|****************||****************|",
    "|*-----*-------*||*-------*-----*|",
    "|*--- |*-------*--*-------*| ---*|",
    "|***| |********************| |***|",
    "---*| |*--*------------*--*| |*---",
    "|*******||******||******||*******|",
    "|*--------------||--------------*|",
    "------------------------------------"
};

char whatIsThis(int value) {
    return (char)value;
}

void makeMatrix(int *setka) {
    for (int y = 0; y < FIELD_MAX_H; y++) {
        for (int x = 0; x < FIELD_MAX_W; x++) {
            setka[y * FIELD_MAX_W + x] = (int)matrixStart[y][x];
        }
    }
}

void updateDisplay(int *setka) {
    for (int y = 0; y < FIELD_MAX_H; y++) {
        for (int x = 0; x < FIELD_MAX_W; x++) {
            printw("%c", whatIsThis(setka[y * FIELD_MAX_W + x]));
        }
        printw("\n");
    }
}

// Заполнение структуры LevelData из твоей матрицы
int parse_level_file(const char *filepath, LevelData *level) {
    (void)filepath;
    if (level == NULL) {
        return -1;
    }

    level->rows = FIELD_MAX_H;
    level->cols = FIELD_MAX_W;
    level->food_total = 0;

    for (int y = 0; y < FIELD_MAX_H; y++) {
        for (int x = 0; x < FIELD_MAX_W; x++) {
            level->cells[y][x] = matrixStart[y][x];
            if (matrixStart[y][x] == '*') {
                level->food_total++;
            }
        }
    }

    return 0;
}
