#ifndef PACMAN_H
#define PACMAN_H

#include "types.h"

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

int findNumber(int *setka, int target);

int movingPacman(Coords *pacman, int *setka, int direction, int score, int *rage);

#endif