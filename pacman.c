#include "pacman.h" 

int movingPacman(Coords *pacman, int *setka, int direction) {

    // Передвижение по нажатию клавиши
    Coords oldPos = *pacman;
    if (direction == UP) pacman->row--;
    if (direction == DOWN) pacman->row++;
    if (direction == LEFT) pacman->col--;
    if (direction == RIGHT) pacman->col++;

    // Столкновение со стеной
    if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 2) {
        pacman->row = oldPos.row;
        pacman->col = oldPos.col;
    }

    setka[oldPos.row * FIELD_MAX_W + oldPos.col] = 0;
    setka[pacman->row * FIELD_MAX_W + pacman->col] = 5;
    return 0;
}