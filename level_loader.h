#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#define FIELD_MAX_H   28
#define FIELD_MAX_W   36
#define GHOSTS_LIMIT  4

typedef struct {
    int col;
    int row;
} Coords;

typedef struct {
    char cells[FIELD_MAX_H][FIELD_MAX_W];
    int cols;
    int rows;
    int food_total;
} LevelData;

char whatIsThis(int value);

void makeMatrix(int *setka);

void updateDisplay(int *setka);

int parse_level_file(const char *filepath, LevelData *level);

#endif
