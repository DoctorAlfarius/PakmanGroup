#include <stdio.h>
#include <stdlib.h>
#include "mode_ghost.h"

// Призраки
Ghost blinky = {
    .x = 13, .y = 12,
    .start_x = 13, .start_y = 12, 
    .dir = 2,
    .mode = GHOST_HUNT};

Ghost pinky = {
    .x = 14, .y = 14,
    .start_x = 14, .start_y = 14,
    .dir = 0 ,
    .mode = GHOST_BASE};

Ghost inky = {
    .x = 12, .y = 15,
    .start_x = 12, .start_y = 15, 
    .dir = 3,
    .mode = GHOST_BASE};

Ghost clyde = {
    .x = 15, .y = 15,
    .start_x = 15, .start_y = 15, 
    .dir = 2,
    .mode = GHOST_BASE};

    // Проверка, можно ли двигаться
int can_move(char **setka, int x, int y) {
    if (setka[x][y] == '-') //позже также написать символы призраков и пакмана
        return 0;
    return 1;
}

// направления движения
// 0 - вверх, 1 - вниз, 2 - влево, 3 - вправо
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};

// режим хаотичного движения/движения на рандом, кроме стены
int move_base(char **setka, int x, int y, Ghost *ghost) {
    
    for (int g = 0; g < 4; g++) {
        int count = 0;

        while (count < 4) {
            // Не разрешаем разворот назад
            if (count == (ghost->dir + 2) % 4) {
                count++;
                continue;
            }

            // новые координаты
            int nx = ghost->x + dx[count];
            int ny = ghost->y + dy[count];

            // запись новых координат
            if (can_move(setka, nx, ny)) {
                ghost->x = nx;
                ghost->y = ny;
                ghost->dir = count;
                return 1;
            }

            count++;
        }
    }

    return 0;
}

// режим преследования
int move_hunt(char **setka, int x, int y, Ghost *ghost) {

    
}

// режим испуга
int move_scary(char **setka, int x, int y, Ghost *ghost) {

}