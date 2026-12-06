#include "pacman.h" 

int findPacman(int *setka) {
    for (int y = 0; y < FIELD_MAX_H; y++) {
        for (int x = 0; x < FIELD_MAX_W; x++) {
            if (setka[y * FIELD_MAX_W + x] == 5) {
                return (y*FIELD_MAX_W+x);
            }
        }
    }
    return (0);
}