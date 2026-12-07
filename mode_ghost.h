#ifndef MODE_GHOST_H
#define MODE_GHOST_H

#include "pacman.h"
#include "types.h"

#define GHOST_COUNT 4 //кол-во призраков

typedef enum { //запись режимов
    GHOST_BASE, //разбегание(обычный) 
    GHOST_HUNT, //охота 
    GHOST_SCARY //страх 
} GhostMode;

typedef struct { //запись всех параметров призрака
    int x;
    int y;
    int start_x;
    int start_y;
    int dir; //с какой стороны пришёл 
    GhostMode mode;
} Ghost;

int can_move(char **setka, int x, int y);

int move_base(char **setka, int x, int y, Ghost *ghost);
int move_hunt(char **setka, Coords *pacman, Ghost *ghost);
int move_scary(char **setka, int x, int y, Ghost *ghost);

#endif
