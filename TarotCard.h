#pragma once
#include <string>

enum class MajorArcana {
    TheFool, TheMagician, TheHighPriestess, TheEmpress, TheEmperor,
    TheHierophant, TheLovers, TheChariot, Strength, TheHermit,
    WheelOfFortune, Justice, TheHangedMan, Death, Temperance,
    TheDevil, TheTower, TheStar, TheMoon, TheSun, Judgement, TheWorld
};

struct TarotCard {
    MajorArcana arcana;
    bool        reversed = false;

    std::string name()        const;
    std::string uprightDesc() const;  // SCP-flavored upright effect hint
    std::string reversedDesc() const; // SCP-flavored reversed effect hint
    std::string displayName() const;  // name + [REVERSED] if applicable
};
