#pragma once
#include "Anomaly.h"
#include <vector>

enum class RunState { Active, Contained, Breached, Complete };

class Run {
public:
    Run();

    const Anomaly& currentAnomaly() const { return anomalies_[idx_]; }
    RunState       state()          const { return state_; }
    int            handsRemaining() const { return handsLeft_; }
    int            scoreAccum()     const { return scoreAccum_; }
    int            anomalyIndex()   const { return idx_; }
    int            totalAnomalies() const { return (int)anomalies_.size(); }

    // Call after each hand is scored. Updates state.
    void submitScore(int score);

    // Move to the next anomaly after Contained. Returns false if run is over.
    bool advance();

    void reset();

private:
    std::vector<Anomaly> anomalies_;
    int      idx_        = 0;
    int      handsLeft_  = 0;
    int      scoreAccum_ = 0;
    RunState state_      = RunState::Active;
};
