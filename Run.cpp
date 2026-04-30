#include "Run.h"

Run::Run() {
    reset();
}

void Run::reset() {
    anomalies_  = makeAnomalySequence();
    idx_        = 0;
    handsLeft_  = anomalies_[0].handsAllowed;
    scoreAccum_ = 0;
    state_      = RunState::Active;
}

void Run::submitScore(int score) {
    if (state_ != RunState::Active) return;

    scoreAccum_ += score;
    --handsLeft_;

    if (scoreAccum_ >= currentAnomaly().threshold) {
        state_ = RunState::Contained;
    } else if (handsLeft_ <= 0) {
        state_ = RunState::Breached;
    }
    // else still Active — player has more hands
}

bool Run::advance() {
    if (state_ != RunState::Contained) return false;

    ++idx_;
    if (idx_ >= (int)anomalies_.size()) {
        state_ = RunState::Complete;
        return false;
    }

    handsLeft_  = anomalies_[idx_].handsAllowed;
    scoreAccum_ = 0;
    state_      = RunState::Active;
    return true;
}
