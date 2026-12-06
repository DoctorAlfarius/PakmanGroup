#ifndef LEVEL_LOADER_H
#define LEVEL_LOADER_H

#define FIELD_MAX_H   31
#define FIELD_MAX_W   28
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
    Coords pacman_spawn;
    Coords enemies_spawn[GHOSTS_LIMIT];
    int enemies_count;
} LevelData;

char whatIsThis(int value);

void makeMatrix(int *setka);

void updateDisplay(int *setka);

int parse_level_file(const char *filepath, LevelData *level);

#endif