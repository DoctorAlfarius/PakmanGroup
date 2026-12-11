#include "mode_ghost.h"
#include <stdio.h>
#include <stdlib.h>

#include "mode_ghost.h"

// Призраки
Ghost blinky = {
    .x = 13, .y = 12,
    .start_x = 13, .start_y = 12, 
    .dir = 2,
    .mode = GHOST_HUNT,
    .mode_timer = 20,
    .mode_timer_max = 20,
    .spawn_score = 0};

Ghost pinky = {
    .x = 14, .y = 14,
    .start_x = 14, .start_y = 14,
    .dir = 0 ,
    .spawn_stage = 0,
    .spawn_steps = 0,
    .mode = GHOST_BASE,
    .mode_timer = 20,
    .mode_timer_max = 20,
    .spawn_score = 0};

Ghost inky = {
    .x = 13, .y = 15,
    .start_x = 13, .start_y = 15, 
    .dir = 3,
    .spawn_stage = 0,
    .spawn_steps = 0,
    .mode = GHOST_BASE,
    .mode_timer = 20,
    .mode_timer_max = 20,
    .spawn_score = 300};

Ghost clyde = {
    .x = 14, .y = 15,
    .start_x = 14, .start_y = 15, 
    .dir = 2,
    .spawn_stage = 0,
    .spawn_steps = 0,
    .mode = GHOST_BASE,
    .mode_timer = 20,
    .mode_timer_max = 20,
    .spawn_score = 600};


// направления движения
// 0 - вверх, 1 - вниз, 2 - влево, 3 - вправо
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};



int is_red_zone(int x, int y) {
    // Верхние красные зоны
    if (x == 11 && (y == 12 || y == 15)) return 1;
    
    // Нижние красные зоны
    if (x == 19 && (y == 9 || y == 18)) return 1;
    
    return 0;
}


// Проверка, можно ли двигаться
int can_move(int *setka, int x, int y, int dir) {
    if (setka[x * FIELD_MAX_W + y] == 2 || 
        setka[x * FIELD_MAX_W + y] == 7 || setka[x * FIELD_MAX_W + y] == 8 ||
    setka[x * FIELD_MAX_W + y] == 6) 
        return 0;

    // Откуда шагаем
    int cx = x - dx[dir]; 
    int cy = y - dy[dir];

    // Проверка красных зон
    if (dir == 0 && is_red_zone(cx, cy)) 
        return 0;

    return 1;
}


// Выход призраков из стартовой зоны
int move_spawn(int *setka, Ghost *ghost) {

    int direction;

    // Определяем направление для каждого призрака
    if (ghost == &pinky) {
        direction = 0; // вверх
    }
    else if (ghost == &inky) {
        direction = (ghost->spawn_stage == 0) ? 2 : 0;
    }
    else if (ghost == &clyde) {
        direction = (ghost->spawn_stage == 0) ? 2 : 0;
    }
    else {
        return 0;
    }

    int nx = ghost->x + dx[direction];
    int ny = ghost->y + dy[direction];

    // Проверяем препятствие
    if (!can_move(setka, nx, ny, direction)) {

        // Если шли вверх и встретили стену
        if (ghost->spawn_stage == 1 ||
            ghost == &pinky) {

            ghost->spawn_stage = 2;
            ghost->mode = GHOST_BASE;
        }

        return 0;
    }

    // Перемещаем призрака
    ghost->x = nx;
    ghost->y = ny;
    ghost->dir = direction;

    // Считаем горизонтальные шаги Inky и Clyde
    if (ghost->spawn_stage == 0 &&
        (ghost == &inky || ghost == &clyde)) {

        ghost->spawn_steps++;

        // После двух клеток начинаем двигаться вверх
        if (ghost->spawn_steps >= 2) {
            ghost->spawn_stage = 1;
        }
    }

    return 1;
}

// режим хаотичного движения/движения на рандом, кроме стены
int move_base(int *setka, Ghost *ghost) {
    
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
            if (can_move(setka, nx, ny, count)) {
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

// режим преследования(алгоритм BFS - краткий путь до цели)
int move_hunt(int *setka, Coords *pacman, Ghost *ghost) {

    // посетили ли уже клетку 0 - нет, 1 - да
    int visited[FIELD_MAX_H][FIELD_MAX_W] = {0};

    // откуда пришли в каждую клетку
    int parent_x[FIELD_MAX_H][FIELD_MAX_W];
    int parent_y[FIELD_MAX_H][FIELD_MAX_W];

    // очередь
    int queue_x[FIELD_MAX_H * FIELD_MAX_W];
    int queue_y[FIELD_MAX_H * FIELD_MAX_W];

    int head = 0; //откуда забрали элемент
    int tail = 0; //куда добавили элемент
    
    // позиции, когда начали поиск пути
    int st_g_x = ghost->x;
    int st_g_y = ghost->y;

    int st_p_x = pacman->row;
    int st_p_y = pacman->col;

    // добавляем в очередь и отмечаем, что уже посетили эту клетку
    queue_x[tail] = st_g_x;
    queue_y[tail] = st_g_y;
    tail++;

    visited[st_g_x][st_g_y] = 1;

    int found = 0;

    // обход путя
    while (head < tail) {
        int x = queue_x[head];
        int y = queue_y[head];
        head++;

        // проверка направлений
        for (int d = 0; d < 4; d++) {
            int nx = x + dx[d];
            int ny = y + dy[d];

            // Проверка стен
            if (!can_move(setka, nx, ny, d))
                continue;

            // Проверка посещённых клеток
            if (visited[nx][ny])
                continue;

            // отметить клетку, запомнить в какой были до этого 
            visited[nx][ny] = 1;

            parent_x[nx][ny] = x;
            parent_y[nx][ny] = y;

            // проверка, является ли клетка - клеткой пакмана
            if (nx == st_p_x && ny == st_p_y) {
                found = 1;
                break;
            }

            // добавление в очередь
            queue_x[tail] = nx;
            queue_y[tail] = ny;
            tail++;
        }

        // путь найден
        if (found) {
            break;
        }
    }

    // если путя нет
    if (!found) {
        return 0;
    }

    // Восстанавливаем путь от Пакмана назад
    int path_x = st_p_x;
    int path_y = st_p_y;

    // Идём назад, пока не найдём первую клетку после призрака
    while (parent_x[path_x][path_y] != st_g_x ||
           parent_y[path_x][path_y] != st_g_y) {

        int prev_x = parent_x[path_x][path_y];
        int prev_y = parent_y[path_x][path_y];

        path_x = prev_x;
        path_y = prev_y;
    }

    // Перемещаем призрака на один шаг
    ghost->x = path_x;
    ghost->y = path_y;

    return 1;
}

// режим испуга
int move_scary(int *setka, Ghost *ghost, int rage) {
    if (rage % 2 == 0) {
        int x = ghost->x;
        int y = ghost->y;

        int nx = x + dx[ghost->dir];
        int ny = y + dy[ghost->dir];

        // Если можно двигаться
        if (can_move(setka, nx, ny, ghost->dir)) {
            ghost->x = nx;
            ghost->y = ny;
            return 1;
        }

        // if not free forward
        int dirs[4] = {0, 1, 2, 3};

        // Случайное направление
        for (int i = 0; i < 4; i++) {
            int r = rand() % 4;
            int temp = dirs[i];
            dirs[i] = dirs[r];
            dirs[r] = temp;
        }
        
        for (int i = 0; i < 4; i++) {
            int dir = dirs[i];

            // Чтобы назад не повернул
            if (dir == (ghost->dir + 2) % 4) continue;

            nx = x + dx[dir];
            ny = y + dy[dir];

            if (can_move(setka, nx,ny, ghost->dir)) {
                ghost->dir = dir;
                ghost->x = nx;
                ghost->y = ny;

                return 1;
            }
        }

    }
    return 0;
}

// Итоговая функция обьединяющая весь файл для использования в main
int move_ghost(int *setka, Ghost *ghost, Coords *pacman, int rage, int score) {

    int old_ghost_x = ghost->x;
    int old_ghost_y = ghost->y;

    // Переключение режима с безделья на охоту
    if (ghost->mode_timer < ghost->mode_timer_max*(-1)) ghost->mode_timer = ghost->mode_timer_max;

    // Проверка выхода из стартовой зоны
    if (ghost->spawn_stage < 2 && ghost != &blinky) {
        if (score >= ghost->spawn_score) {
            move_spawn(setka, ghost);
        }
    }
    else {
        // Проверка режима
        if (rage <= 0) {
            if (ghost->mode_timer >= ghost->mode_timer_max / (-2))
                move_hunt(setka, pacman, ghost);
            else
                move_base(setka, ghost);
        }
        else {
            move_scary(setka, ghost, rage);
        }
    }
    // Ставим призрака на новую клетку
    if (old_ghost_x != ghost->x || old_ghost_y != ghost->y) {
        setka[old_ghost_x * FIELD_MAX_W + old_ghost_y] = ghost->nastupil;
        ghost->nastupil = setka[ghost->x * FIELD_MAX_W + ghost->y];
        setka[ghost->x * FIELD_MAX_W + ghost->y] = 6; 
    }

    

    ghost->mode_timer--;
    return 0;
}