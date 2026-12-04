#include <stdio.h>

// Заголовки модулей (можете выбирать любые названия) 
#include "module1.h"
#include "module2.h"
#include "module3.h"
#include "module4.h"

// Константы (если понадобятся пишите их здесь пж)


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main() {    
    
    bool running = true
  
    // Основной цикл (пока тут проверка нажатия клавиш - на будущее)
    while (running) {
        InputKey key = render_get_input();
        if (key == KEY_QUIT) {
            running = false;
            break;
        }
    }
    return 0;
}
