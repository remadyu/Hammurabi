#ifndef HAMMURABI_CLONE_CONSTANTS_H
#define HAMMURABI_CLONE_CONSTANTS_H

namespace GameConsts {
    static constexpr int kMinPrice = 17;
    static constexpr int kMaxPrice = 26;
    static constexpr int kLandMaxProcess = 10;
    static constexpr int kMaxGame = 10;
    static constexpr int kConsumptionOfWheat = 20;
    static constexpr float kRatsLossMin = 0.0f;
    static constexpr float kRatsLossMax = 0.07f;
    static constexpr int kWheatMinProcess = 1;
    static constexpr int kWheatMaxProcess = 6;
    static constexpr int kLooseDeathPopulation = 45;
    static constexpr int kImmigrationDivider = 600;
    static constexpr int kMaxImmigrantAdd = 50;
    static constexpr int kPlagueChanceMax = 15;
    static constexpr int kPlagueDeathPercent = 15;
    static constexpr int kWheatConsumptionForLand = 2;
}

enum GameMarkResults {
    Fail,
    Satisfactorily,
    Good,
    Excellent,
};

#endif //HAMMURABI_CLONE_CONSTANTS_H
