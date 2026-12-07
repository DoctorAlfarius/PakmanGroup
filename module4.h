#ifndef MODULE4_H
#define MODULE4_H

#include "types.h"
#include "mode_ghost.h"

// Структура с информацией о текущем кадре (для красивого интерфейса и реплея)
typedef struct {
    int tick;       // Номер текущего шага игры
    int score;      // Очки игрока
    int lives;      // Оставшиеся жизни
    int rage;       // Оставшиеся шаги режима ярости/испуга (0 - обычный режим)
} FrameInfo;

// Отрисовка игрового поля и панели статуса через ncurses
void render_game_screen(const int *setka, const FrameInfo *info);

// Инициализация (очистка) файла replay.txt перед началом новой партии
int replay_init(const char *filename);

// Запись текущего состояния поля и статистики в replay.txt
int replay_write_frame(const char *filename, const int *setka, const FrameInfo *info);

#endif