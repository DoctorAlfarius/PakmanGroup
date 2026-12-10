#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>

// Заголовки модулей (можете выбирать любые названия) 
#include "level_loader.h"
#include "pacman.h"
#include "mode_ghost.h"
#include "module4.h"

// Функции main
int checkCollision(int *setka, Coords *pacman, int rage, int *life, int *ragePower) {
    
    Ghost *ghosts[4] = {&blinky, &pinky, &inky, &clyde};
    for (int i = 0; i < 4; i++) {
        if (pacman->row == ghosts[i]->x && pacman->col == ghosts[i]->y) {
            
            
            if (rage <= 0) {
                *life -= 1;
                setka[ghosts[i]->x * FIELD_MAX_W + ghosts[i]->y] = 0;
                // Сначала очищаем старые позиции
                for (int j = 0; j < 4; j++) {
                    int old_pos = ghosts[j]->x * FIELD_MAX_W + ghosts[j]->y;

                    setka[old_pos] = ghosts[j]->nastupil;
                }

                // Затем возвращаем призраков на стартовые позиции
                for (int j = 0; j < 4; j++) {
                    ghosts[j]->x = ghosts[j]->start_x;
                    ghosts[j]->y = ghosts[j]->start_y;

                    int new_pos = ghosts[j]->x * FIELD_MAX_W + ghosts[j]->y;

                    ghosts[j]->nastupil = setka[new_pos];
                    setka[new_pos] = 6;
                }
                setka[pacman->row * FIELD_MAX_W + pacman->col] = 0;
                pacman->col = 655 % FIELD_MAX_W;
                pacman->row = 655 / FIELD_MAX_W;
            }
            else {
                int old_pos = ghosts[i]->x * FIELD_MAX_W + ghosts[i]->y;

                // Освобождаем старую клетку
                setka[old_pos] = ghosts[i]->nastupil;
                
                // Перемещаем призрака на старт
                ghosts[i]->x = ghosts[i]->start_x;
                ghosts[i]->y = ghosts[i]->start_y;

                int new_pos = ghosts[i]->x * FIELD_MAX_W + ghosts[i]->y;
                // Запоминаем содержимое новой клетки
                ghosts[i]->nastupil = setka[new_pos];
                setka[new_pos] = 6;
                return (2**(ragePower++) * 100);
            }
        }
    }
    return 0;
}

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
    int speed = 200; // Для усокрения игры уменьшайте
    int score = 0; // Счёт игры
    int lifes = 3;
    int tick = 0;
    int ragePower = 1;

    FrameInfo info = { .tick = 0, .score = 0, .lives = 3, .rage = 0 };

    // Очищаем файл реплея перед началом игры (создастся replay.txt)
    replay_init("replay.txt");

    // Вычисление начального расположения пакмана и создание pacmanCoor с кго нынешними координатами
    int indx = 655; // Пока временное расположение пакмана, потом можно его расположить правильно
    int row = indx / FIELD_MAX_W;
    int col = indx % FIELD_MAX_W;
    int rage = 0; // сколько шагов пакмана ещё будет длиться ярость (при съедании энерджайзера становится 50)
    Coords pacmanCoor = {row, col};
    
    Ghost *ghosts[4] = {&blinky, &pinky, &inky, &clyde};

    for (int i = 0; i < 4; i++) {
        int pos = ghosts[i]->x * FIELD_MAX_W + ghosts[i]->y;

        ghosts[i]->nastupil = setka[pos];
        setka[pos] = 6;
    }

    while (1) {
        int key = getch();

        // !!!!!!!!!!!!!!!!!!!!!!!!!!!! ИСПОЛЬЗУЙТЕ АНГЛИСКУЮ РАСКЛАДКУ ИНАЧЕ НЕ ВЫЙДЕТ
        if (key == 'q')
            break;

        switch (key) { // проверка нажатия клавиш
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
        score = movingPacman(&pacmanCoor, setka, direction, score, &rage); // Основная функция для перемещения пакмана и столкновения с обьектами
        score += checkCollision(setka, &pacmanCoor, rage, &lifes, &ragePower);
        score += move_ghost(setka, &blinky, &pacmanCoor, rage, score);
        score += move_ghost(setka, &pinky, &pacmanCoor, rage, score);
        score += move_ghost(setka, &inky, &pacmanCoor, rage, score);
        score += move_ghost(setka, &clyde, &pacmanCoor, rage, score);
        

        score += checkCollision(setka, &pacmanCoor, rage, &lifes, &ragePower);

        // Обновляем данные для отрисовки
        info.tick = tick;
        info.score = score;
        info.lives = lifes;
        info.rage = (rage > 0) ? 1 : 0; // Если ярость > 0, передаем 1, иначе 0

        render_game_screen(setka, &info);

        if (tick % 10 == 0) {
            replay_write_frame("replay.txt", setka, &info);
        }

        if (rage > 0) { // акативируется после поедания энерджайзера
            rage--;
            if (ragePower <= 0) ragePower = 1;
        }
        tick++;

        if ((findNumber(setka, 1) == -1 && findNumber(setka, 3) == -1) || lifes <= 0) {
            break;
        }

        napms(speed);
    }

    endwin();

    if (findNumber(setka, 1) == -1 && findNumber(setka, 3) == -1) printf("!!!!!YOU WIN!!!!!\n");
    else printf("!!!!!YOU LOSE!!!!!\n");
    free(setka);

    return 0;
}
