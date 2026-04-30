# CLAUDE.md
# CLAUDE.md — The Redacted Arcana

## Project Overview

A single-player card game blending **Balatro's** scoring engine with **Inscryption's** narrative horror, themed around **SCP / eldritch horror**. The player is a Foundation containment specialist; standard playing cards (52) anchor reality, tarot cards (78) channel it. Each "case file" (run) plays hands against an anomaly. The game itself is implied to be the anomaly being contained.

**Status:** Personal project, early setup phase. No game code written yet.

## Tech Stack

- **Language:** C++ (C++17 or C++20)
- **Graphics/Input library:** raylib
- **Build/IDE:** Visual Studio 2026, Empty C++ Project template
- **Package manager:** vcpkg (planned — for raylib + future deps like JSON, audio)
- **Platform:** Windows (x64), single-platform for now

## Core Design Pillars

1. **Dual-deck system** — Playing cards are the player's hand (poker-style scoring). Tarot cards are equipped as modifiers / bound entities, similar to Balatro's Jokers but with personality and voice lines.
2. **Lumens vs Whispers economy** — Clean poker hands generate Lumens (mundane resource). Forbidden / reversed plays generate Whispers (occult resource that corrupts the deck over time).
3. **Tarot dual-state** — Every tarot card has Upright and Reversed modes. Reversed is more powerful but has a cost (sanity, deck corruption, etc.).
4. **Sacrifice mechanic** — Inscryption-style: feed playing cards to invoke Major Arcana powers.
5. **Meta-narrative horror** — Three acts: clean SCP procedural → containment breach (UI starts redacting itself) → reality breakdown (cards stop working as expected). Persistence between runs is part of the horror.

## Core Scoring Loop (Balatro-inspired)

- Player draws a hand of playing cards
- Plays a poker hand (pair, two pair, straight, flush, etc.)
- Base score = chips × multiplier
- Equipped tarot cards modify chips, mult, or trigger effects
- Score must clear the anomaly's containment threshold

## Planned Class Hierarchy (rough)

- `Card` (abstract base)
  - `PlayingCard` (suit, rank)
  - `TarotCard` (arcana, upright/reversed state, effect callback)
- `Deck<T>` (templated — playing deck and tarot deck)
- `Hand` (current playing hand)
- `ScoringEngine` (evaluates poker hands, applies modifiers)
- `Anomaly` (boss/encounter — has threshold, gimmick, optional dialogue)
- `Run` (game state for a single case file)
- `GameState` (top-level — scenes, persistence, save data)

## Inspirations to Reference

- **Balatro** — scoring math, joker stacking, deck-building loop
- **Inscryption** — sacrifice mechanic, fourth-wall horror, dealer character
- **SCP Foundation** — anomaly framing, redacted document aesthetic
- **Hunt: Showdown / Tarkov** — atmospheric tension (mood reference, not mechanics)

## Coding Preferences

- **Language flavour:** Modern C++ (smart pointers, RAII, `std::variant` over inheritance where it fits, `enum class` always)
- **Style:** Provide full file contents when proposing changes, not partial diffs
- **Comments:** Comment the *why*, not the *what*. Code should be self-documenting where possible.
- **Naming:** `PascalCase` for classes/types, `camelCase` for functions/variables, `UPPER_SNAKE` for constants
- **No engine bloat:** This is intentionally raylib + std lib. Don't pull in heavy dependencies unless I ask.

## Current Setup Status

- [x] Visual Studio 2026 installed
- [x] Node.js + Claude Code CLI installed and on PATH
- [ ] vcpkg installed
- [ ] raylib installed via vcpkg
- [ ] Empty C++ Project created
- [ ] First raylib window rendering
- [ ] `Card` and `Deck` classes scaffolded
- [ ] Poker hand evaluator
- [ ] Basic scoring engine
- [ ] First playable prototype (no art, just card rectangles)

## What I Want From Claude Code

- Help scaffolding the project structure (folders, headers, build config)
- Writing and iterating on game logic (scoring, deck, hand evaluation)
- Designing class architecture as the game grows
- Suggesting tarot card effects and how to implement them cleanly
- **Don't** generate art assets — placeholder rectangles are fine for now
- **Don't** suggest switching engines or languages — I'm committed to C++ + raylib

## Notes / Open Questions

- Save format: probably JSON (nlohmann/json via vcpkg) for save files and tarot card definitions
- How to handle reversed-tarot dual effects cleanly — strategy pattern? two separate effect functions? lambdas stored on the card?
- Whether Major Arcana sacrifice effects should be data-driven (loaded from JSON) or hardcoded