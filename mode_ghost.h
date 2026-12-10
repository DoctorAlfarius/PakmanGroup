#ifndef MODE_GHOST_H
#define MODE_GHOST_H

#include "pacman.h"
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
    int spawn_stage; 
    int spawn_steps;
    GhostMode mode;
    int mode_timer;
    int mode_timer_max;
    int nastupil;
    int spawn_score;
} Ghost;

extern Ghost blinky;
extern Ghost pinky;
extern Ghost inky;
extern Ghost clyde;

int is_red_zone(int x, int y);
int can_move(int *setka, int x, int y, int dir);

int move_spawn(int *setka, Ghost *ghost);
int move_base(int *setka, Ghost *ghost);
int move_hunt(int *setka, Coords *pacman, Ghost *ghost);
int move_scary(int *setka, Ghost *ghost, int rage);
int move_ghost(int *setka, Ghost *ghost, Coords *pacman, int rage, int score);

#endif
