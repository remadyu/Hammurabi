#ifndef HAMMURABI_CLONE_GAMEAPP_H
#define HAMMURABI_CLONE_GAMEAPP_H

#include "core/GameLogic.h"
#include "core/GameRepository.h"
#include "ui/ConsoleUI.h"

class GameApp {
public:
    GameApp();
    void start_game();
    void game_loop();
    void end_game();

private:
    GameRepository repo_;
    GameLogic logic_;
    ConsoleUI ui_;

    bool running_ = false;
    const int kMaxYears = 10;
};

#endif //HAMMURABI_CLONE_GAMEAPP_H
