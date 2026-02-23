#include "ConsoleUI.h"

#include <format>
#include <iostream>
#include <sstream>
#include <limits>

#include "../core/Constants.h"

ConsoleUI::ConsoleUI(IGameRepository &repo) : repo_(repo) {
    token_ = repo_.subscribe([this](const std::shared_ptr<const GameState> &snap) {
        render(*snap);
    });
}

void ConsoleUI::set_last_input(const InputState &input) {
    last_input_ = input;
}

void ConsoleUI::hud(const GameState &s) {
    std::cout << "HUD:" << std::endl;
    std::cout << " | Популяция=" << s.population << "\t\t|" << std::endl;
    std::cout << " | Пшеница=" << s.wheat << "\t\t|" << std::endl;
    std::cout << " | Количество акров=" << s.land << "\t|" << std::endl;
    std::cout << " | Стоимость акра=" << s.land_price << "\t\t|" << std::endl;
    std::cout << std::endl;
    std::cout << "Каждый житель потребляет " << GameConsts::kConsumptionOfWheat
              << " бушелей пшеницы в год" << std::endl;
    std::cout << "Каждый акр для засева требует "
              << static_cast<float>(1) / static_cast<float>(GameConsts::kWheatConsumptionForLand)
              << " бушелей пшеницы в год" << std::endl;
}

void ConsoleUI::startup_message() const {
    const auto snap = repo_.get_snapshot();

    std::cout << "Добрый день мой повелитель, я ваш паж и сегодня ваш первый день правления!" << std::endl;
    std::cout << "Хочу вас уведомить что наше государство Хаммураби сейчас находится на грани упадка:" << std::endl;
    std::cout << "А именно:" << std::endl;
    std::cout << "В городе проживает " << snap->population << " человек" << std::endl;
    std::cout << "В закромах города " << snap->wheat << " бушелей пшеницы" << std::endl;
    std::cout << "Город занимает " << snap->land << " акров земли" << std::endl;
    std::cout << "Очень надеюсь, что ваше правление приведет к процветанию нашей страны!" << std::endl;
}

void ConsoleUI::death_message(GameState game_state) {
    std::cout << std::format(
        "Вы проиграли, у вас умерло более {}% жителей за 1 год. Это позор, мой повелитель! Я вас изгоняю и займу ваше место!",
        GameConsts::kLooseDeathPopulation
    ) << std::endl;
}

std::string ConsoleUI::trim(const std::string &s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

bool ConsoleUI::str_to_ll(const std::string &s, long long &out) {
    const std::string t = trim(s);
    if (t.empty()) {
        out = 0;
        return true;
    }
    bool neg = false;
    size_t i = 0;
    if (t[0] == '+' || t[0] == '-') {
        neg = (t[0] == '-');
        i = 1;
    }
    if (i >= t.size()) return false;
    long long val = 0;
    for (; i < t.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(t[i]))) return false;
        const int d = t[i] - '0';
        if (val > (std::numeric_limits<long long>::max() - d) / 10) return false;
        val = val * 10 + d;
    }
    out = neg ? -val : val;
    return true;
}

static inline void drain_line() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static inline void reset_stdin() {
    if (!std::cin.good()) std::cin.clear();
    if (std::cin.rdbuf()->in_avail() > 0) {
        drain_line();
    }
}

std::string ConsoleUI::prompt_until_valid(const std::string &field_key, const std::string &label,
                                          const Validation &validator, const GameState *state_ptr) {
    std::string line;
    while (true) {
        std::cout << label << " (введите число, Enter = 0)" << std::endl;
        std::cout << ">>> ";

        if (!std::getline(std::cin, line)) {
            std::cout << std::endl;
            std::cin.clear();
            line = "0";
        }
        line = trim(line);
        if (line.empty()) line = "0";

        auto [ok, message] = validator.validate_field(field_key, line, state_ptr);

        if (ok) {
            std::cout << label << " = " << line << std::endl << std::endl;
            reset_stdin();
            return line;
        }
        std::cout << "Ошибка: " << message << std::endl;
        std::cout << "Попробуй ещё раз, но на этот раз внимательнее." << std::endl << std::endl;
        reset_stdin();
    }
}

void ConsoleUI::end_game(ResultGameStatistic result, GameMarkResults mark_results) {
    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "После 10 раунда игра вычисляет следующие статистики:" << std::endl;
    std::cout << "========================================" << std::endl;

    std::cout << "  Среднегодовой процент умерших от голода P = " << result.average_death_percent << "%" << std::endl;
    std::cout << "  Количество акров земли на одного жителя L = " << result.lend_for_person << std::endl;

    std::string verdict_title;
    std::string verdict_text;

    switch (mark_results) {
        case Fail:
            verdict_title = "Оценка: Плохо";
            verdict_text = "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас их города. "
                    "Теперь вы вынуждены влачить жалкое существование в изгнании";
            break;
        case Satisfactorily:
            verdict_title = "Оценка: Удовлетворительно";
            verdict_text = "Вы правили железной рукой, подобно Нерону и Ивану Грозному. Народ вздохнул с облегчением, "
                    "и никто больше не желает видеть вас правителем";
            break;
        case Good:
            verdict_title = "Оценка: Хорошо";
            verdict_text = "Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, "
                    "но многие хотели бы увидеть вас во главе города снова";
            break;
        case Excellent:
            verdict_title = "Оценка: Отлично";
            verdict_text = "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше";
            break;
    }

    std::cout << std::endl;
    std::cout << verdict_title << std::endl;
    std::cout << verdict_text << std::endl;
    std::cout << std::endl;
    std::cout << "Итоги подсчёта: P=" << result.average_death_percent << "%  L=" << result.lend_for_person << std::endl;
}

InputState ConsoleUI::input_message(InputState input_state) const {
    const auto snap = repo_.get_snapshot();

    Validation validator;

    std::cout << "Время принимать решения, повелитель. Введите значения для хода." << std::endl << std::endl;

    auto temp_state = *snap;
    long long tmp = 0;

    hud(temp_state);
    std::string prompt_text = std::format("Купить акров земли [0-{}]", temp_state.wheat / temp_state.land_price);
    std::string s_buy = prompt_until_valid("land_for_buy", prompt_text, validator, &temp_state);
    str_to_ll(s_buy, tmp);
    long long cost = tmp * temp_state.land_price;
    temp_state.wheat -= static_cast<int>(cost);
    temp_state.land += static_cast<int>(tmp);

    hud(temp_state);
    prompt_text = std::format("Продать акров земли [0-{}]", temp_state.land);
    std::string s_sell = prompt_until_valid("land_for_sell", prompt_text, validator, &temp_state);
    str_to_ll(s_sell, tmp);
    temp_state.land -= static_cast<int>(tmp);
    temp_state.wheat += static_cast<int>(tmp * temp_state.land_price);

    hud(temp_state);
    prompt_text = std::format("Сколько жителей накормить [0-{}]", temp_state.population);
    std::string s_food = prompt_until_valid("wheat_for_food", prompt_text, validator, &temp_state);
    str_to_ll(s_food, tmp);
    temp_state.wheat -= static_cast<int>(tmp);

    hud(temp_state);
    prompt_text = std::format("Зерно для посева [0-{}]",
                                 temp_state.land / GameConsts::kWheatConsumptionForLand);
    std::string s_sow = prompt_until_valid("wheat_for_sow", prompt_text, validator, &temp_state);

    if (!str_to_ll(s_buy, tmp)) tmp = 0;
    input_state.land_for_buy = static_cast<int>(tmp);

    if (!str_to_ll(s_sell, tmp)) tmp = 0;
    input_state.land_for_sell = static_cast<int>(tmp);

    if (!str_to_ll(s_food, tmp)) tmp = 0;
    input_state.people_to_feed = static_cast<int>(tmp);

    if (!str_to_ll(s_sow, tmp)) tmp = 0;
    input_state.wheat_for_sow = static_cast<int>(tmp);

    std::cout << "Ваш ход: "
              << "Куплено земли=" << input_state.land_for_buy << "  "
              << "Продано земли=" << input_state.land_for_sell << "  "
              << "Выдано пшена для еды=" << input_state.people_to_feed << "  "
              << "Выдано пшена для засева=" << input_state.wheat_for_sow << std::endl;

    return input_state;
}

void ConsoleUI::show_round_summary_from_repo() const {
    const auto snap = repo_.get_snapshot();
    const GameState *state = snap.get();

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "Мой повелитель, доклад о годе " << state->years << std::endl;
    std::cout << "----------------------------------------" << std::endl;

    if (state->death_from_starvation > 0) {
        std::cout << "  " << state->death_from_starvation << " человек умерли от голода." << std::endl;
    }
    if (state->plague) {
        std::cout << "  " << state->deaths << " всего человек умерло." << std::endl;
    }
    if (state->immigrants > 0) {
        std::cout << "  " << state->immigrants << " человек прибыли в наш великий город." << std::endl;
    }
    if (state->plague) {
        std::cout << "  Чума — жестокая беда." << std::endl;
    } else {
        std::cout << "  Чума не обнаружена." << std::endl;
    }

    std::cout << "  Население сейчас: " << state->population << " человек." << std::endl;
    std::cout << "  Мы собрали " << state->sow_wheat_land << " бушелей пшеницы, по "
              << state->harvest_yield << " бушеля(ей) с акра." << std::endl;

    if (state->destroyed_wheat > 0) {
        std::cout << "  Крысы истребили " << state->destroyed_wheat
                  << " бушелей, оставив " << state->wheat << " в амбарах." << std::endl;
    } else {
        std::cout << "  Крыс не было. В амбарах " << state->wheat << " бушелей." << std::endl;
    }

    std::cout << "  Город сейчас занимает " << state->land << " акров." << std::endl;
    std::cout << "  Стоимость акра в этом году: " << state->land_price << " бушелей." << std::endl;

    std::cout << "----------------------------------------" << std::endl;
    std::cout << "  Предыдущее решение повелителя:" << std::endl;
    std::cout << "    Купить акров: " << last_input_.land_for_buy
              << "  Продать акров: " << last_input_.land_for_sell << std::endl;
    std::cout << "    Съесть бушелей: " << last_input_.people_to_feed
              << "  Засеять бушелей: " << last_input_.wheat_for_sow << std::endl;

    std::cout << std::endl << "Что пожелаешь, повелитель?" << std::endl;
    std::cout << "========================================" << std::endl;
}

void ConsoleUI::render(const GameState &s) const {
}

ConsoleUI::~ConsoleUI() {
    repo_.unsubscribe(token_);
}
