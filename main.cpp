#include <raylib.h>
#include <string>
#include <cmath>
#include "Deck.h"
#include "Hand.h"
#include "ScoringEngine.h"
#include "CardRenderer.h"
#include "Run.h"

// ─── Phase ───────────────────────────────────────────────────────────────────

enum class Phase { Playing, Scoring, Transition };

// ─── Anomaly panel ───────────────────────────────────────────────────────────

static Color classColor(ContainClass c) {
    switch (c) {
        case ContainClass::Safe:   return Color{60,  200, 100, 220};
        case ContainClass::Euclid: return Color{220, 160, 40,  220};
        case ContainClass::Keter:  return Color{220, 50,  50,  220};
    }
    return WHITE;
}

static const char* classLabel(ContainClass c) {
    switch (c) {
        case ContainClass::Safe:   return "SAFE";
        case ContainClass::Euclid: return "EUCLID";
        case ContainClass::Keter:  return "KETER";
    }
    return "";
}

static void drawAnomalyPanel(const Run& run) {
    const Anomaly& a = run.currentAnomaly();

    // Panel background
    DrawRectangleRounded({ 16, 90, 340, 190 }, 0.06f, 8, Color{10, 10, 22, 210});
    DrawRectangleRounded({ 16, 90, 340, 190 }, 0.06f, 8, Color{0, 180, 80, 18});

    // SCP ID  +  class badge
    DrawText(a.scpId.c_str(), 28, 100, 22, Color{220, 220, 220, 230});
    Color cc = classColor(a.containClass);
    int badgeW = MeasureText(classLabel(a.containClass), 13) + 10;
    DrawRectangleRounded({ 340.0f - badgeW - 8, 102, (float)badgeW, 18 }, 0.3f, 6, cc);
    DrawText(classLabel(a.containClass), 340 - badgeW - 3, 105, 13, Color{10, 10, 20, 255});

    // Codename
    DrawText(a.codename.c_str(), 28, 126, 16, Color{180, 180, 200, 200});

    // Progress bar
    float barW    = 308.0f;
    float barH    = 14.0f;
    float barX    = 28.0f, barY = 152.0f;
    float progress = fminf((float)run.scoreAccum() / (float)a.threshold, 1.0f);

    DrawRectangleRounded({ barX, barY, barW, barH }, 0.5f, 6, Color{30, 30, 50, 255});
    if (progress > 0.001f)
        DrawRectangleRounded({ barX, barY, barW * progress, barH }, 0.5f, 6, Color{0, 200, 140, 220});
    DrawRectangleRounded({ barX, barY, barW, barH }, 0.5f, 6, Color{0, 180, 80, 40});

    // Score label
    std::string scoreLabel = std::to_string(run.scoreAccum()) + " / " + std::to_string(a.threshold);
    int slW = MeasureText(scoreLabel.c_str(), 13);
    DrawText(scoreLabel.c_str(), (int)(barX + barW * 0.5f) - slW / 2, (int)(barY + 17), 13,
             Color{0, 220, 160, 200});

    // Hand pips
    int totalHands = run.currentAnomaly().handsAllowed;
    int usedHands  = totalHands - run.handsRemaining();
    float pipSize  = 12.0f, pipGap = 16.0f;
    float pipStartX = 28.0f, pipY = 198.0f;
    for (int i = 0; i < totalHands; ++i) {
        Color pipCol = (i < usedHands) ? Color{60, 60, 80, 180} : Color{0, 220, 140, 220};
        DrawRectangleRounded({ pipStartX + i * pipGap, pipY, pipSize, pipSize },
                              0.3f, 4, pipCol);
    }
    std::string handsLabel = std::to_string(run.handsRemaining()) + " hand"
                           + (run.handsRemaining() != 1 ? "s" : "") + " remaining";
    DrawText(handsLabel.c_str(), (int)(pipStartX + totalHands * pipGap + 8), (int)pipY + 1,
             13, Color{120, 140, 120, 180});

    // Gimmick (truncated to panel width)
    DrawText("ANOMALOUS PROPERTY:", 28, 222, 12, Color{0, 180, 80, 120});
    DrawText(a.gimmick.c_str(),     28, 237, 11, Color{160, 140, 100, 160});
}

static void drawRunResult(RunState state, float alpha, int screenW, int screenH) {
    unsigned char a = (unsigned char)(fminf(alpha, 1.0f) * 220.0f);
    if (state == RunState::Contained) {
        const char* msg = "ANOMALY CONTAINED";
        int w = MeasureText(msg, 40);
        DrawText(msg, screenW / 2 - w / 2, screenH / 2 - 60, 40, Color{0, 255, 180, a});
        const char* sub = "CASE FILE CLOSED";
        int sw = MeasureText(sub, 20);
        DrawText(sub, screenW / 2 - sw / 2, screenH / 2, 20, Color{0, 200, 140, a});
    } else if (state == RunState::Breached) {
        const char* msg = "CONTAINMENT BREACH";
        int w = MeasureText(msg, 40);
        DrawText(msg, screenW / 2 - w / 2, screenH / 2 - 60, 40, Color{220, 50, 50, a});
        const char* sub = "ALL PERSONNEL EVACUATE";
        int sw = MeasureText(sub, 20);
        DrawText(sub, screenW / 2 - sw / 2, screenH / 2, 20, Color{200, 80, 80, a});
    } else if (state == RunState::Complete) {
        const char* msg = "RUN COMPLETE";
        int w = MeasureText(msg, 40);
        DrawText(msg, screenW / 2 - w / 2, screenH / 2 - 60, 40, Color{255, 220, 80, a});
        const char* sub = "ALL ANOMALIES CONTAINED. WELL DONE, AGENT.";
        int sw = MeasureText(sub, 18);
        DrawText(sub, screenW / 2 - sw / 2, screenH / 2, 18, Color{220, 200, 80, a});
    }
}

// ─── main ────────────────────────────────────────────────────────────────────

int main() {
    InitWindow(1280, 720, "ARCANA // CONTAINMENT PROTOCOL");
    SetTargetFPS(60);

    const Vector2 deckPos = { 1150.0f, 570.0f };

    auto deck = makeFull52();
    Hand hand;
    ScoringEngine engine;
    CardRenderer  renderer;
    Run           run;

    auto dealNewHand = [&]() {
        hand.clear();
        if (deck.size() < 8) { deck = makeFull52(); }
        while (!hand.isFull() && !deck.isEmpty())
            hand.addCard(deck.draw());
        renderer.init(hand.size(), deckPos);
    };

    dealNewHand();

    Phase      phase      = Phase::Playing;
    HandResult lastResult = {};
    float      scoreAlpha = 0.0f;
    float      scoreTimer = 0.0f;
    float      transAlpha = 0.0f;
    float      transTimer = 0.0f;
    RunState   transState = RunState::Active;

    while (!WindowShouldClose()) {
        float   dt    = GetFrameTime();
        Vector2 mouse = GetMousePosition();

        renderer.update(dt, mouse, hand);

        // ── Input ──────────────────────────────────────────────────────────
        if (phase == Phase::Playing) {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                int idx = renderer.hoveredIndex();
                if (idx >= 0) hand.toggleSelect(idx);
            }
            if (IsKeyPressed(KEY_SPACE)) {
                auto sel = hand.selectedCards();
                if (!sel.empty()) {
                    lastResult = engine.evaluate(sel);
                    scoreAlpha = 0.0f;
                    scoreTimer = 2.5f;
                    phase      = Phase::Scoring;
                }
            }
        }

        // ── Scoring phase ──────────────────────────────────────────────────
        if (phase == Phase::Scoring) {
            scoreAlpha = fminf(scoreAlpha + dt * 3.5f, 1.0f);
            scoreTimer -= dt;

            if (scoreTimer <= 0.0f) {
                // Submit to run
                run.submitScore(lastResult.score);

                // Remove played cards, draw replacements
                for (int i = hand.size() - 1; i >= 0; --i)
                    if (hand.isSelected(i)) hand.removeCard(i);
                while (!hand.isFull() && !deck.isEmpty())
                    hand.addCard(deck.draw());
                renderer.init(hand.size(), deckPos);

                scoreAlpha = 0.0f;

                RunState rs = run.state();
                if (rs == RunState::Contained || rs == RunState::Breached || rs == RunState::Complete) {
                    transState = rs;
                    transAlpha = 0.0f;
                    transTimer = 2.8f;
                    phase      = Phase::Transition;
                } else {
                    phase = Phase::Playing;
                }
            }
        }

        // ── Transition phase ───────────────────────────────────────────────
        if (phase == Phase::Transition) {
            transAlpha = fminf(transAlpha + dt * 2.5f, 1.0f);
            transTimer -= dt;

            if (transTimer <= 0.0f) {
                if (transState == RunState::Contained) {
                    bool more = run.advance();
                    if (!more) {
                        // Complete — keep showing result until ESC
                    }
                } else if (transState == RunState::Breached) {
                    run.reset();
                    deck = makeFull52();
                }
                // RunState::Complete stays on screen until ESC
                if (run.state() != RunState::Complete) {
                    dealNewHand();
                    transAlpha = 0.0f;
                    phase      = Phase::Playing;
                }
            }
        }

        // ── Draw ───────────────────────────────────────────────────────────
        BeginDrawing();

        renderer.drawBackground();
        renderer.drawDeckPile(deckPos, (int)deck.size());
        renderer.drawHand(hand);

        if (scoreAlpha > 0.01f)
            renderer.drawScoreResult(lastResult, { 640.0f, 200.0f }, scoreAlpha);

        if (run.state() != RunState::Complete)
            drawAnomalyPanel(run);

        if (phase == Phase::Transition || run.state() == RunState::Complete)
            drawRunResult(transState, transAlpha, 1280, 720);

        renderer.drawScanlines();
        renderer.drawVignette();

        std::string hint;
        if (phase == Phase::Playing)
            hint = "CLICK TO SELECT  |  SPACE TO PLAY HAND  |  ESC EXIT";
        else if (phase == Phase::Scoring)
            hint = "[ EVALUATING ANOMALY... ]";
        else
            hint = "[ TRANSITIONING... ]";
        renderer.drawUI(hint);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
