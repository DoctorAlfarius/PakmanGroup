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


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main() {    
    
    //bool running = true;
    initscr(); 
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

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
    int rage = 0;
    Coords pacmanCoor = {row, col};
    
    

    while (1) {
        int key = getch();

        // !!!!!!!!!!!!!!!!!!!!!!!!!!!! ИСПОЛЬЗУЙТЕ АНГЛИСКУЮ РАСКЛАДКУ ИНАЧЕ НЕ ВЫЙДЕТ
        if (key == 'q')
            break;

        switch (key) {
            case KEY_UP:
                direction = UP;
                break;
            case KEY_DOWN:
                direction = DOWN;
                break;
            case KEY_LEFT:
                direction = LEFT;
                break;
            case KEY_RIGHT:
                direction = RIGHT;
                break;
        }
        score = movingPacman(&pacmanCoor, setka, direction, score, &rage);

        clear();
        updateDisplay(setka);
        printw("CHET: %d\n", score);
        if (rage > 0) {
            printw("RAGE!!!\n");
            rage -= 1;
        }
        refresh();

        napms(speed);
    }

    endwin();

    free(setka);

    return 0;
}
