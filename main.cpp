#include "GameApp.h"

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    GameApp engine;
    engine.start_game();
    engine.game_loop();
    return 0;
}