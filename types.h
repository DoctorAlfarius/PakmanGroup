#ifndef TYPES_H
#define TYPES_H

typedef struct {
    int row;
    int col;
} Coords;

// Размер уровня
#define FIELD_MAX_H   31
#define FIELD_MAX_W   28

// Для поиска элементов в матрице
// Для использования пишите nuzhnoNaiti = findNumber(setka, 10); где вместо 10 пишите нужную вам цифру обьекта
int findNumber(int *setka, int target) {
    for (int i = 0; i < FIELD_MAX_H * FIELD_MAX_W; i++) {
        if (setka[i] == target) {
            return i;
        }
    }
    return -1;
}

#endif