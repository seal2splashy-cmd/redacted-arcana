#pragma once
#include "PlayingCard.h"
#include "Hand.h"
#include "ScoringEngine.h"
#include <raylib.h>
#include <vector>
#include <string>

struct CardAnim {
    Vector2 pos          = { 0, 0 };
    Vector2 targetPos    = { 0, 0 };
    float   tilt         = 0.0f;
    float   hoverLift    = 0.0f;
    float   shimmerPhase = 2.0f;   // >= 1.0 means inactive
    float   shimmerTimer = 1.0f;
    float   selectGlow   = 0.0f;
    float   dealDelay    = 0.0f;
};

class CardRenderer {
public:
    static constexpr float CARD_W = 80.0f;
    static constexpr float CARD_H = 112.0f;

    void init(int handSize, Vector2 deckPos);
    void update(float dt, Vector2 mousePos, const Hand& hand);

    void drawBackground() const;
    void drawHand(const Hand& hand);
    void drawDeckPile(Vector2 pos, int count) const;
    void drawScoreResult(const HandResult& result, Vector2 pos, float alpha) const;
    void drawScanlines() const;
    void drawVignette() const;
    void drawUI(const std::string& hint) const;

    int hoveredIndex() const { return hoveredIndex_; }

private:
    void drawCard(const PlayingCard& card, const CardAnim& anim, bool selected);
    void drawSuitSymbol(Suit suit, Vector2 center, float size, Color col) const;
    void computeHandLayout(int n, std::vector<Vector2>& out) const;

    std::vector<CardAnim> anims_;
    Vector2 deckPos_      = { 1150.0f, 570.0f };
    float   time_         = 0.0f;
    int     hoveredIndex_ = -1;
    int     screenW_      = 1280;
    int     screenH_      = 720;
};
