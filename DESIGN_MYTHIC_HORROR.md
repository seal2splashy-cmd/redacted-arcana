# Redacted Arcana: Mythic Horror Direction

## The pitch

A poker-combo roguelike set inside a corrupted archive of myths. You are an investigator sent to recover stories that have been erased from history. Each case file is an encounter with a legendary creature whose presence bends the rules of the deck.

The archive presents folklore as evidence: field notes, damaged cards, contradictory witnesses, and redacted records. The horror comes from the feeling that the archive is changing what you remember.

## Design pillars

1. **Readable card combos, unsettling consequences.** Poker hands are the familiar foundation. Mythic entities and relics change how you build and score them.
2. **Every enemy changes a rule.** Encounters should ask for a different plan, not just a larger score.
3. **Power invites danger.** The player can push for stronger occult effects and accept corruption in return.
4. **Folklore with a cosmic-horror lens.** Draw from myths and legends across cultures respectfully, while making the archive's distortions and interpretations fictional.

## Run loop

1. Choose an investigator with one small starting advantage.
2. Select a route through locations such as a drowned village, a sealed museum, or a ruined observatory.
3. Play poker hands to meet an enemy's score threshold before running out of hands.
4. Earn a relic, myth, or piece of evidence after each encounter.
5. Face a boss that tests the deck the player built.
6. Carry a small discovery into the next run.

## Core resources

- **Lumens:** gained from ordinary, controlled hands; spent on safe supplies and card tuning.
- **Whispers:** gained from forbidden plays, bargains, and some enemy effects; spent on powerful rituals.
- **Revelation:** a pressure meter that rises when Whispers are used or the player bargains. At high Revelation, rewards improve, but the archive adds complications. Lowering it costs a hand, a resource, or a useful card.

Keep the first prototype to one pressure meter. Add more resource complexity only after the base encounter loop feels good.

## Card families

- **Playing cards:** the familiar poker deck and the player's main scoring tool.
- **Myths:** persistent run modifiers inspired by legendary beings. Each should have a clear benefit and a distinct drawback.
- **Relics:** one-line passive effects, like a cracked astrolabe that boosts the first hand of each encounter.
- **Rituals:** one-use effects that change a hand, draw, discard, or enemy rule.
- **Evidence:** cards or discoveries that interact with specific myths and locations.
- **Curses:** harmful cards added by enemies. A few should be build-around opportunities rather than dead weight.

## Starter enemies

| Enemy | Rule | Counterplay |
| --- | --- | --- |
| The Drowned Bell | Discarded cards return as Sodden cards with reduced chip value. | Play more cards instead of discarding; find a cleansing relic. |
| The Redcap | Repeating the same poker hand type strengthens it against you. | Rotate between hand types. |
| The Pale Archivist | One card in each hand is concealed until played. | Use card-draw or reveal effects to reduce uncertainty. |
| The Minotaur of the Index | After each hand, it rearranges the remaining cards. | Build flexible hands and use effects that preserve chosen cards. |

## Boss concept: The Sleeper Below

A vast presence under the archive. At the start of each hand, one scoring rule is obscured. Playing a hand raises Revelation; at high Revelation, the obscured rule changes after the player commits. The boss can be defeated through steady scoring or a risky high-Whisper ritual.

## First playable slice

Build this before adding a large card pool:

- Three encounters: The Drowned Bell, The Redcap, and The Sleeper Below.
- Three relics, three myths, and two rituals.
- A visible Revelation meter with two thresholds and brief screen feedback.
- Existing poker scoring and hand limits.
- One route choice between encounters.
- Placeholder card rectangles and text only.

Suggested first effects:

- **Cracked Astrolabe (relic):** first hand each encounter gets a small multiplier bonus.
- **Black Hound (myth):** once per encounter, copy a played card's chips; gain Revelation.
- **The Lantern (ritual):** reveal the concealed card and reduce Revelation slightly.
- **Drowned Thread (curse):** weak card that becomes valuable when played alongside a heart.

## Tone and presentation

Use case-file language for the interface: evidence, containment, breach, and redactions. Let the narration become less reliable as Revelation rises. Early messages are procedural; later messages contradict earlier records or obscure a word. Keep gameplay information legible even when the presentation becomes strange.

## Scope guardrails

- Keep the existing C++ and raylib setup.
- Do not require art assets for the first slice.
- Make each enemy rule explicit in the UI.
- Keep folklore inspirations identifiable and avoid treating cultures as interchangeable monster catalogs.
- Prototype a few effects deeply before adding dozens of cards.
