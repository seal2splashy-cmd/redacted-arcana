#pragma once
#include <string>
#include <vector>

enum class ContainClass { Safe, Euclid, Keter };

struct Anomaly {
    std::string  scpId;          // "SCP-173"
    std::string  codename;       // "THE SCULPTURE"
    ContainClass containClass;
    std::string  gimmick;        // flavor description of the special rule
    int          threshold;      // total score needed to contain
    int          handsAllowed;   // number of hands the player gets
};

std::vector<Anomaly> makeAnomalySequence();  // ordered case files for a full run
