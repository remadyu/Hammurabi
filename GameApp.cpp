#include "GameApp.h"

#include <iostream>
#include "core/Constants.h"

GameApp::GameApp() : repo_(), logic_(repo_), ui_(repo_) {
}

void GameApp::start_game() {
    running_ = true;
    ui_.startup_message();
}

void GameApp::game_loop() {
    while (running_) {
        const auto snap = repo_.get_snapshot();
        const GameState &state = *snap;

        if (logic_.is_game_over()) {
            ui_.show_round_summary_from_repo();
            ConsoleUI::death_message(state);
            running_ = false;
            return;
        }

        if (state.years >= kMaxYears) {
            end_game();
            return;
        }

        logic_.start_round();
        logic_.get_shared_values();

        InputState input = ui_.input_message({});
        ui_.set_last_input(input);
        logic_.next_round(input);

        if (state.years >= 1) {
            ui_.show_round_summary_from_repo();
        }
    }
}

void GameApp::end_game() {
    running_ = false;
    const auto mark_results = logic_.get_result_mark();
    ConsoleUI::end_game(logic_.calculate_end_game_results(), mark_results);
}
