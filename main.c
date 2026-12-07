#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

// Заголовки модулей (можете выбирать любые названия) 
#include "level_loader.h"
//#include "module2.h"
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
    updateDisplay(setka);
    refresh();
    getch();
    endwin();

    /* Основной цикл (пока тут проверка нажатия клавиш - на будущее)
    while (running) {
        InputKey key = render_get_input();
        if (key == KEY_QUIT) {
            running = false;
            break;
        }
    }*/

    free(setka);

    return 0;
}
