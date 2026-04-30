#include "Anomaly.h"

std::vector<Anomaly> makeAnomalySequence() {
    return {
        {
            "SCP-173", "THE SCULPTURE", ContainClass::Euclid,
            "Face cards (J, Q, K) are inert. They have stopped moving. Blink and they won't.",
            300, 3
        },
        {
            "SCP-049", "THE PLAGUE DOCTOR", ContainClass::Euclid,
            "Hearts carry the pestilence. All Heart cards deal zero chips this round.",
            500, 3
        },
        {
            "SCP-093", "THE RED SEA OBJECT", ContainClass::Euclid,
            "Only red cards (Hearts, Diamonds) contribute chips. The rest are consumed.",
            750, 4
        },
        {
            "SCP-682", "THE HARD-TO-DESTROY REPTILE", ContainClass::Keter,
            "Each hand you play, the threshold increases by 50. It adapts. It always adapts.",
            1200, 4
        },
        {
            "SCP-001", "[PENDING AUTHORIZATION]", ContainClass::Keter,
            "All scoring rules are suspended. Only Royal Flush clears the threshold. Good luck.",
            2500, 5
        },
    };
}
