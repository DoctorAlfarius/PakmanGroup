#include "pacman.h" 

int movingPacman(Coords *pacman, int *setka, int direction, int score, int *rage) {

    // Передвижение по нажатию клавиши
    Coords oldPos = *pacman;
    if (direction == UP) pacman->row--;
    if (direction == DOWN) pacman->row++;
    if (direction == LEFT) pacman->col--;
    if (direction == RIGHT) pacman->col++;

    // Столкновение со стеной
    if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 2 || setka[pacman->row * FIELD_MAX_W + pacman->col] == 4) {
        pacman->row = oldPos.row;
        pacman->col = oldPos.col;
    }
    else if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 1) {
        score += 10;
    }
    else if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 3) {
        score += 50;
        *rage = 50;
    }

    setka[oldPos.row * FIELD_MAX_W + oldPos.col] = 0;
    setka[pacman->row * FIELD_MAX_W + pacman->col] = 5;
    return score;
}