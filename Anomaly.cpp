#include "Anomaly.h"

std::vector<Anomaly> makeAnomalySequence() {
    return {
        {
            "CASE 01", "THE DROWNED BELL", ContainClass::Euclid,
            "A bell rings beneath the black water. Discarded cards return sodden; their echoes are weaker.",
            300, 3
        },
        {
            "CASE 02", "THE REDCAP", ContainClass::Euclid,
            "It remembers your habits. Repeating a hand type feeds the thing.",
            500, 3
        },
        {
            "CASE 03", "THE PALE ARCHIVIST", ContainClass::Euclid,
            "One record is missing from every hand. The blank space watches you back.",
            750, 4
        },
        {
            "CASE 04", "THE MINOTAUR OF THE INDEX", ContainClass::Keter,
            "The archive rearranges itself after every hand. No route stays straight.",
            1200, 4
        },
        {
            "CASE 05", "THE SLEEPER BELOW", ContainClass::Keter,
            "The scoring rule is obscured. Each hand raises Revelation; at the threshold, reality shifts.",
            2500, 5
        },
    };
}
