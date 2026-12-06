#ifndef MODE_GHOST_H
#define MODE_GHOST_H

#define GHOST_COUNT 4 //кол-во призраков

typedef enum { //запись режимов
    GHOST_HUNT, //охота
    GHOST_BASE, //разбегание(обычный)
    GHOST_SCARY //страх
} GhostMode;

typedef struct { //запись всех параметров призрака
    int x;
    int y;
    int start_x;
    int start_y;
    int mode;
} Ghost;

#endif
