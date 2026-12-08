#include "pacman.h" 

int findNumber(int *setka, int target) {
    for (int i = 0; i < FIELD_MAX_H * FIELD_MAX_W; i++) {
        if (setka[i] == target) {
            return i;
        }
    }
    return -1;
}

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
    // Столкновение с едой
    else if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 1) {
        score += 10;
    }
    // Столкновение с энерджайзером
    else if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 3) {
        score += 50;
        *rage = 50;
    }
    // Столкновение с левым телепортом
    else if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 7) {
        int indx = findNumber(setka, 8);
        pacman->row = indx / FIELD_MAX_W;
        pacman->col = indx % FIELD_MAX_W - 1;
        direction = LEFT;
    }
    // Столкновение с правым телепортом
    else if (setka[pacman->row * FIELD_MAX_W + pacman->col] == 8) {
        int indx = findNumber(setka, 7);
        pacman->row = indx / FIELD_MAX_W;
        pacman->col = indx % FIELD_MAX_W + 1;
        direction = RIGHT;
    }

    // Замена координат пакмана на новые
    setka[oldPos.row * FIELD_MAX_W + oldPos.col] = 0;
    setka[pacman->row * FIELD_MAX_W + pacman->col] = 5;

    // Возвращение количества очков
    return score;
}