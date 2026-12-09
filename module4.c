#include "module4.h"
#include <stdio.h>
#include <ncurses.h>

// Преобразование числового кода клетки в наглядный символ
static char cell_to_char(int value, int is_rage) {
    switch (value) {
        case 0: return ' ';                     // Пустой проход
        case 1: return '.';                     // Обычная еда
        case 2: return '#';                     // Стена
        case 3: return 'O';                     // Энерджайзер
        case 4: return '=';                     // Дверь в комнату призраков
        case 5: return 'C';                     // Пакман
        case 6: return is_rage ? 'g' : 'G';     // Призрак ('g' - испуган, 'G' - охотится)
        case 7: return '<';                     // Левый телепорт
        case 8: return '>';                     // Правый телепорт
        default: return '?';
    }
}

void render_game_screen(const int *setka, const FrameInfo *info) {
    if (setka == NULL || info == NULL) return;

    clear();

    // Верхняя панель статуса
    printw("=== PAC-MAN | STEP: %d ===\n", info->tick);
    printw("SCORE: %d | LIVES: %d | MODE: %s\n\n",
           info->score,
           info->lives,
           (info->rage > 0) ? "SCARY (RAGE!)" : "HUNT / NORMAL");

    // Отрисовка самой сетки поля
    for (int y = 0; y < FIELD_MAX_H; y++) {
        for (int x = 0; x < FIELD_MAX_W; x++) {
            int cell = setka[y * FIELD_MAX_W + x];
            printw("%c ", cell_to_char(cell, info->rage > 0));
        }
        printw("\n");
    }

    refresh();
}

int replay_init(const char *filename) {
    if (filename == NULL || filename[0] == '\0') return -1;

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return -1;
    }

    fprintf(file, "=== PAC-MAN REPLAY LOG ===\n");
    fclose(file);
    return 0;
}

int replay_write_frame(const char *filename, const int *setka, const FrameInfo *info) {
    if (filename == NULL || filename[0] == '\0' || setka == NULL || info == NULL) {
        return -1;
    }

    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        return -1;
    }

    fprintf(file, "\n--- Tick: %d | Score: %d | Lives: %d | Rage: %d ---\n",
            info->tick, info->score, info->lives, info->rage);

    for (int y = 0; y < FIELD_MAX_H; y++) {
        for (int x = 0; x < FIELD_MAX_W; x++) {
            int cell = setka[y * FIELD_MAX_W + x];
            fputc(cell_to_char(cell, info->rage > 0), file);
            fputc(' ', file);
        }
        fputc('\n', file);
    }

    fclose(file);
    return 0;
}