#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

// Заголовки модулей (можете выбирать любые названия) 
#include "level_loader.h"
#include "pacman.h"
#include "mode_ghost.h"
//#include "module4.h"

// Константы (если понадобятся пишите их здесь пж)
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main() {    
    
    //bool running = true;
    initscr();

    // Создание матрицы поля (если вам нужно обратится к конкретной клетке, используйте setka[y * FIELD_MAX_W + x], где y выбирает ряд, а x столбец)
    int *setka = malloc(FIELD_MAX_H * FIELD_MAX_W * sizeof(*setka));

    if (setka == NULL) {
        printf("Ошибка выделения памяти\n");
        return 1;
    }

    makeMatrix(setka);
    
    int direction = RIGHT;
    int speed = 200;
    int score = 0;
    int indx = 655;
    int row = indx / FIELD_MAX_W;
    int col = indx % FIELD_MAX_W;
    Coords pacmanCoor = {row, col};
    

    while (1) {
        int key = getch();

        if (key == 'q')
            break;

        // Нельзя развернуться прямо в противоположную сторону
        switch (key) {
            case KEY_UP:
                if (direction != DOWN) direction = UP;
                break;
            case KEY_DOWN:
                if (direction != UP) direction = DOWN;
                break;
            case KEY_LEFT:
                if (direction != RIGHT) direction = LEFT;
                break;
            case KEY_RIGHT:
                if (direction != LEFT) direction = RIGHT;
                break;
        }
        //int kakTam = movingPacman(pacmanCoor, setka);

        clear();
        updateDisplay(setka);
        printw("\nScore: %d\n", score);
        refresh();

        napms(speed);
    }

    endwin();

    free(setka);

    return 0;
}
