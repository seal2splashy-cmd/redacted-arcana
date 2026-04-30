#include "CardRenderer.h"
#include <rlgl.h>
#include <cmath>
#include <algorithm>
#include <string>

// ─────────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────────

static float lerpF(float a, float b, float t) { return a + (b - a) * t; }

// ─────────────────────────────────────────────
//  Init / layout
// ─────────────────────────────────────────────

void CardRenderer::init(int handSize, Vector2 deckPos) {
    deckPos_ = deckPos;
    anims_.assign(handSize, CardAnim{});

    std::vector<Vector2> targets;
    computeHandLayout(handSize, targets);

    for (int i = 0; i < handSize; ++i) {
        anims_[i].pos        = deckPos_;
        anims_[i].targetPos  = targets[i];
        anims_[i].shimmerTimer = 1.5f + i * 0.35f;
        anims_[i].dealDelay  = i * 0.09f;
    }
}

void CardRenderer::computeHandLayout(int n, std::vector<Vector2>& out) const {
    out.resize(n);
    float spacing = CARD_W + 16.0f;
    float totalW  = spacing * (n - 1);
    float startX  = screenW_ * 0.5f - totalW * 0.5f;
    float baseY   = screenH_ - CARD_H * 0.5f - 50.0f;
    for (int i = 0; i < n; ++i)
        out[i] = { startX + i * spacing, baseY };
}

// ─────────────────────────────────────────────
//  Update
// ─────────────────────────────────────────────

void CardRenderer::update(float dt, Vector2 mousePos, const Hand& hand) {
    time_ += dt;
    hoveredIndex_ = -1;

    std::vector<Vector2> layouts;
    computeHandLayout(hand.size(), layouts);

    for (int i = 0; i < hand.size() && i < (int)anims_.size(); ++i) {
        auto& a = anims_[i];

        if (a.dealDelay > 0.0f) { a.dealDelay -= dt; continue; }

        // Selected cards float 30px above the baseline
        a.targetPos = layouts[i];
        if (hand.isSelected(i)) a.targetPos.y -= 30.0f;

        a.pos.x = lerpF(a.pos.x, a.targetPos.x, 10.0f * dt);
        a.pos.y = lerpF(a.pos.y, a.targetPos.y, 10.0f * dt);

        // Hover check (uses displayed position including lift)
        Rectangle rect = {
            a.pos.x - CARD_W * 0.5f,
            a.pos.y - CARD_H * 0.5f - a.hoverLift,
            CARD_W, CARD_H
        };
        bool hovered = CheckCollisionPointRec(mousePos, rect);
        if (hovered) hoveredIndex_ = i;

        // Tilt & lift
        float targetTilt = 0.0f, targetLift = 0.0f;
        if (hovered) {
            float dx = (mousePos.x - a.pos.x) / (CARD_W * 0.5f);
            dx = fmaxf(-1.0f, fminf(1.0f, dx));
            targetTilt = dx * 8.0f;
            targetLift = 18.0f;
        }
        a.tilt      = lerpF(a.tilt,      targetTilt, 12.0f * dt);
        a.hoverLift = lerpF(a.hoverLift, targetLift, 12.0f * dt);

        // Selection glow
        float targetGlow = hand.isSelected(i) ? 1.0f : 0.0f;
        a.selectGlow = lerpF(a.selectGlow, targetGlow, 10.0f * dt);

        // Shimmer trigger
        a.shimmerTimer -= dt;
        if (a.shimmerTimer <= 0.0f) {
            a.shimmerPhase = 0.0f;
            a.shimmerTimer = 5.0f + GetRandomValue(0, 300) * 0.01f;
        }
        if (a.shimmerPhase < 1.2f) a.shimmerPhase += dt * 1.5f;
    }
}

// ─────────────────────────────────────────────
//  Background / overlays
// ─────────────────────────────────────────────

void CardRenderer::drawBackground() const {
    DrawRectangleGradientV(0, 0, screenW_, screenH_,
        Color{10, 10, 20, 255}, Color{4, 4, 14, 255});

    // Faint terminal grid
    for (int y = 0; y < screenH_; y += 40)
        DrawLine(0, y, screenW_, y, Color{0, 180, 80, 7});
    for (int x = 0; x < screenW_; x += 40)
        DrawLine(x, 0, x, screenH_, Color{0, 180, 80, 5});
}

void CardRenderer::drawScanlines() const {
    for (int y = 0; y < screenH_; y += 3)
        DrawLine(0, y, screenW_, y, Color{0, 0, 0, 28});
}

void CardRenderer::drawVignette() const {
    const int s = 220;
    DrawRectangleGradientH(0,          0, s,          screenH_, Color{0,0,0,200}, BLANK);
    DrawRectangleGradientH(screenW_-s, 0, s,          screenH_, BLANK, Color{0,0,0,200});
    DrawRectangleGradientV(0,          0, screenW_,   s,         Color{0,0,0,200}, BLANK);
    DrawRectangleGradientV(0, screenH_-s, screenW_,   s,         BLANK, Color{0,0,0,200});
}

void CardRenderer::drawUI(const std::string& hint) const {
    DrawText("SCP FOUNDATION  //  ARCANA DIVISION", 24, 18, 16, Color{0, 200, 80, 160});
    DrawText("THE REDACTED ARCANA",                  24, 42, 32, Color{220, 220, 220, 200});

    int hw = MeasureText(hint.c_str(), 16);
    DrawText(hint.c_str(), screenW_ / 2 - hw / 2, screenH_ - 28, 16, Color{0, 180, 80, 140});
}

// ─────────────────────────────────────────────
//  Deck pile
// ─────────────────────────────────────────────

void CardRenderer::drawDeckPile(Vector2 pos, int count) const {
    if (count <= 0) {
        DrawText("EMPTY", (int)(pos.x - 22), (int)(pos.y + CARD_H * 0.5f + 6),
                 14, Color{100, 100, 120, 180});
        return;
    }
    int layers = std::min(count / 2 + 1, 5);
    for (int i = layers; i >= 0; --i) {
        float ox = i * 0.5f, oy = i * 0.5f;
        DrawRectangleRounded(
            { pos.x - CARD_W*0.5f - ox, pos.y - CARD_H*0.5f - oy, CARD_W, CARD_H },
            0.12f, 8, Color{18, 18, 36, 255});
        // SCP logo hint: two concentric rings
        DrawCircleLines((int)(pos.x - ox), (int)(pos.y - oy), CARD_W * 0.28f, Color{0, 200, 100, 50});
        DrawCircleLines((int)(pos.x - ox), (int)(pos.y - oy), CARD_W * 0.14f, Color{0, 200, 100, 35});
    }
    std::string cnt = std::to_string(count);
    DrawText(cnt.c_str(),
             (int)(pos.x - MeasureText(cnt.c_str(), 14) * 0.5f),
             (int)(pos.y + CARD_H * 0.5f + 6), 14, Color{0, 200, 100, 180});
}

// ─────────────────────────────────────────────
//  Score display
// ─────────────────────────────────────────────

void CardRenderer::drawScoreResult(const HandResult& result, Vector2 pos, float alpha) const {
    unsigned char a = (unsigned char)(std::min(alpha, 1.0f) * 255.0f);

    int nw = MeasureText(result.name.c_str(), 32);
    DrawText(result.name.c_str(), (int)pos.x - nw / 2, (int)pos.y, 32,
             Color{0, 255, 180, a});

    std::string line = std::to_string(result.chips) + " chips  x"
                     + std::to_string((int)result.mult) + "  =  "
                     + std::to_string(result.score) + " pts";
    int lw = MeasureText(line.c_str(), 22);
    DrawText(line.c_str(), (int)pos.x - lw / 2, (int)pos.y + 40, 22,
             Color{255, 210, 80, a});
}

// ─────────────────────────────────────────────
//  Hand
// ─────────────────────────────────────────────

void CardRenderer::drawHand(const Hand& hand) {
    // Draw non-hovered cards first so hovered card renders on top
    for (int i = 0; i < hand.size() && i < (int)anims_.size(); ++i)
        if (i != hoveredIndex_)
            drawCard(hand.cards()[i], anims_[i], hand.isSelected(i));

    if (hoveredIndex_ >= 0 && hoveredIndex_ < hand.size())
        drawCard(hand.cards()[hoveredIndex_], anims_[hoveredIndex_],
                 hand.isSelected(hoveredIndex_));
}

// ─────────────────────────────────────────────
//  Single card
// ─────────────────────────────────────────────

void CardRenderer::drawCard(const PlayingCard& card, const CardAnim& anim, bool selected) {
    float cx = anim.pos.x;
    float cy = anim.pos.y - anim.hoverLift;
    Color suitCol = card.suitColor();

    // --- Shadow (not tilted, shifts with lift) ---
    float sd = 4.0f + anim.hoverLift * 0.35f;
    unsigned char shadowA = (unsigned char)fminf(130.0f + anim.hoverLift * 2.5f, 210.0f);
    DrawRectangleRounded(
        { cx - CARD_W*0.5f - anim.tilt*0.3f + sd,
          cy - CARD_H*0.5f + sd, CARD_W, CARD_H },
        0.12f, 8, Color{0, 0, 0, shadowA});

    // --- Enter tilt transform ---
    rlPushMatrix();
    rlTranslatef(cx, cy, 0);
    rlRotatef(anim.tilt, 0, 0, 1);
    rlTranslatef(-cx, -cy, 0);

    // --- Selection glow rings (behind card body) ---
    if (anim.selectGlow > 0.01f) {
        float pulse = 0.55f + 0.45f * sinf(time_ * 5.0f);
        unsigned char ga = (unsigned char)(anim.selectGlow * pulse * 190.0f);
        for (int ring = 5; ring >= 1; --ring) {
            float r = ring * 1.8f;
            unsigned char ra = (unsigned char)((float)ga / (ring * 1.4f + 1.0f));
            DrawRectangleRounded(
                { cx - CARD_W*0.5f - r, cy - CARD_H*0.5f - r,
                  CARD_W + r*2.0f, CARD_H + r*2.0f },
                0.12f, 8, Color{0, 220, 170, ra});
        }
    }

    // --- Card body ---
    Color body = selected ? Color{24, 26, 52, 255} : Color{18, 18, 36, 255};
    DrawRectangleRounded({ cx - CARD_W*0.5f, cy - CARD_H*0.5f, CARD_W, CARD_H },
                          0.12f, 8, body);

    // --- Subtle inner edge highlight (1px lighter inset) ---
    DrawRectangleRounded(
        { cx - CARD_W*0.5f + 1, cy - CARD_H*0.5f + 1, CARD_W - 2, CARD_H - 2 },
        0.11f, 8, Color{255, 255, 255, 10});

    // ── Content ──

    // Top-left: rank
    DrawText(card.rankStr().c_str(),
             (int)(cx - CARD_W*0.5f + 5), (int)(cy - CARD_H*0.5f + 4), 15, suitCol);
    // Small suit below rank
    drawSuitSymbol(card.suit,
                   { cx - CARD_W*0.5f + 11, cy - CARD_H*0.5f + 25 },
                   9.0f, suitCol);

    // Center suit (large)
    drawSuitSymbol(card.suit, { cx, cy - 4.0f }, 26.0f, suitCol);

    // Bottom-right: rank (mirrored position, same orientation — acceptable for prototype)
    int rw = MeasureText(card.rankStr().c_str(), 15);
    DrawText(card.rankStr().c_str(),
             (int)(cx + CARD_W*0.5f - 5 - rw), (int)(cy + CARD_H*0.5f - 21), 15, suitCol);
    drawSuitSymbol(card.suit,
                   { cx + CARD_W*0.5f - 11, cy + CARD_H*0.5f - 33 },
                   9.0f, suitCol);

    // --- Top rim highlight (brightens with tilt magnitude) ---
    float rimA = 40.0f + fabsf(anim.tilt) * 3.5f;
    DrawRectangleGradientV(
        (int)(cx - CARD_W*0.5f), (int)(cy - CARD_H*0.5f),
        (int)CARD_W, 14,
        Color{255, 255, 255, (unsigned char)rimA}, BLANK);

    // Side rim: highlights the edge opposite to the tilt direction
    if (anim.tilt < -1.5f) {
        unsigned char sa = (unsigned char)(-anim.tilt * 3.5f);
        DrawRectangleGradientH(
            (int)(cx + CARD_W*0.5f - 10), (int)(cy - CARD_H*0.5f),
            10, (int)CARD_H, BLANK, Color{255, 255, 255, sa});
    } else if (anim.tilt > 1.5f) {
        unsigned char sa = (unsigned char)(anim.tilt * 3.5f);
        DrawRectangleGradientH(
            (int)(cx - CARD_W*0.5f), (int)(cy - CARD_H*0.5f),
            10, (int)CARD_H, Color{255, 255, 255, sa}, BLANK);
    }

    // --- Shimmer sweep ---
    if (anim.shimmerPhase < 1.0f) {
        float sweepX = (cx - CARD_W*0.5f - 20.0f) + anim.shimmerPhase * (CARD_W + 40.0f);
        int sx = (int)(cx - CARD_W*0.5f), sy = (int)(cy - CARD_H*0.5f);
        BeginScissorMode(sx, sy, (int)CARD_W, (int)CARD_H);
        DrawRectangleGradientH((int)(sweepX - 14), sy, 14, (int)CARD_H,
                               BLANK, Color{255, 255, 255, 38});
        DrawRectangleGradientH((int)sweepX,        sy, 14, (int)CARD_H,
                               Color{255, 255, 255, 38}, BLANK);
        EndScissorMode();
    }

    rlPopMatrix();
}

// ─────────────────────────────────────────────
//  Suit symbols
// ─────────────────────────────────────────────

void CardRenderer::drawSuitSymbol(Suit suit, Vector2 c, float size, Color col) const {
    float r = size * 0.38f;

    switch (suit) {
    case Suit::Hearts: {
        DrawCircleV({ c.x - r*0.7f, c.y - r*0.3f }, r, col);
        DrawCircleV({ c.x + r*0.7f, c.y - r*0.3f }, r, col);
        DrawTriangle(
            { c.x,               c.y + size*0.52f },
            { c.x + size*0.52f,  c.y - r*0.1f    },
            { c.x - size*0.52f,  c.y - r*0.1f    },
            col);
        break;
    }
    case Suit::Diamonds: {
        float hw = size * 0.5f, hh = size * 0.62f;
        DrawTriangle({ c.x,       c.y - hh },
                     { c.x + hw,  c.y      },
                     { c.x - hw,  c.y      }, col);
        DrawTriangle({ c.x + hw,  c.y      },
                     { c.x,       c.y + hh },
                     { c.x - hw,  c.y      }, col);
        break;
    }
    case Suit::Clubs: {
        float cr = r * 0.88f;
        DrawCircleV({ c.x,        c.y - cr*0.55f }, cr, col);
        DrawCircleV({ c.x - cr,   c.y + cr*0.4f  }, cr, col);
        DrawCircleV({ c.x + cr,   c.y + cr*0.4f  }, cr, col);
        float sw = r * 0.5f;
        DrawRectangleV({ c.x - sw*0.5f, c.y + cr*0.7f }, { sw, r * 0.9f }, col);
        break;
    }
    case Suit::Spades: {
        float cr = r * 0.72f;
        DrawCircleV({ c.x - cr*0.6f, c.y + cr*0.1f }, cr, col);
        DrawCircleV({ c.x + cr*0.6f, c.y + cr*0.1f }, cr, col);
        DrawTriangle(
            { c.x - size*0.52f, c.y + cr*0.3f  },
            { c.x + size*0.52f, c.y + cr*0.3f  },
            { c.x,              c.y - size*0.52f },
            col);
        float sw = r * 0.5f;
        DrawRectangleV({ c.x - sw*0.5f, c.y + cr*0.7f }, { sw, r * 0.9f }, col);
        break;
    }
    }
}
