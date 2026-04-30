#include "TarotCard.h"

std::string TarotCard::name() const {
    switch (arcana) {
        case MajorArcana::TheFool:           return "THE FOOL";
        case MajorArcana::TheMagician:       return "THE MAGICIAN";
        case MajorArcana::TheHighPriestess:  return "THE HIGH PRIESTESS";
        case MajorArcana::TheEmpress:        return "THE EMPRESS";
        case MajorArcana::TheEmperor:        return "THE EMPEROR";
        case MajorArcana::TheHierophant:     return "THE HIEROPHANT";
        case MajorArcana::TheLovers:         return "THE LOVERS";
        case MajorArcana::TheChariot:        return "THE CHARIOT";
        case MajorArcana::Strength:          return "STRENGTH";
        case MajorArcana::TheHermit:         return "THE HERMIT";
        case MajorArcana::WheelOfFortune:    return "WHEEL OF FORTUNE";
        case MajorArcana::Justice:           return "JUSTICE";
        case MajorArcana::TheHangedMan:      return "THE HANGED MAN";
        case MajorArcana::Death:             return "DEATH";
        case MajorArcana::Temperance:        return "TEMPERANCE";
        case MajorArcana::TheDevil:          return "THE DEVIL";
        case MajorArcana::TheTower:          return "THE TOWER";
        case MajorArcana::TheStar:           return "THE STAR";
        case MajorArcana::TheMoon:           return "THE MOON";
        case MajorArcana::TheSun:            return "THE SUN";
        case MajorArcana::Judgement:         return "JUDGEMENT";
        case MajorArcana::TheWorld:          return "THE WORLD";
    }
    return "[REDACTED]";
}

std::string TarotCard::uprightDesc() const {
    switch (arcana) {
        case MajorArcana::TheFool:
            return "SCP-[REDACTED]: Cognitohazard of unknown origin. Exposure grants\n"
                   "temporary immunity to containment failure. Side effects unknown.";
        case MajorArcana::TheMagician:
            return "SCP-███: Grants the wielder full knowledge of the next drawn card.\n"
                   "Object has demonstrated self-awareness during testing.";
        case MajorArcana::TheHighPriestess:
            return "SCP-████-A: Doubles the chip value of all face-down cards.\n"
                   "What it knows, it does not say.";
        case MajorArcana::TheEmpress:
            return "SCP-055-ARCANA: Each Heart played adds +8 chips retroactively.\n"
                   "You will forget you read this.";
        case MajorArcana::TheEmperor:
            return "SCP-179-ARCANA: All Spades played count as having rank Ace.\n"
                   "Structure holds. For now.";
        case MajorArcana::TheHierophant:
            return "SCP-2399-ARCANA: Pair multiplier increased to x4.\n"
                   "Something stirs beneath the storm.";
        case MajorArcana::TheLovers:
            return "SCP-166-ARCANA: If two cards share a suit, gain +20 chips.\n"
                   "Attachment is a containment risk.";
        case MajorArcana::TheChariot:
            return "SCP-682-ARCANA: Score cannot be reduced below 1 this round.\n"
                   "It will not stop. It has never stopped.";
        case MajorArcana::Strength:
            return "SCP-096-ARCANA: Multiplier increases by +1 for each club played.\n"
                   "Please. Do not look at its face.";
        case MajorArcana::TheHermit:
            return "SCP-087-ARCANA: Draw one additional card in secret.\n"
                   "There is always another floor below.";
        case MajorArcana::WheelOfFortune:
            return "SCP-914-ARCANA: Randomly upgrades one played card's chip value.\n"
                   "Setting: Fine. Results: Variable.";
        case MajorArcana::Justice:
            return "SCP-343-ARCANA: If your hand is exactly a Straight, score x2.\n"
                   "Balance will be maintained. One way or another.";
        case MajorArcana::TheHangedMan:
            return "SCP-1425-ARCANA: Skip scoring this round. Next round mult is x3.\n"
                   "Patience is not optional.";
        case MajorArcana::Death:
            return "SCP-001-ARCANA [PENDING]: Discard your hand. Score its total as chips.\n"
                   "The end is the score. The score is the end.";
        case MajorArcana::Temperance:
            return "SCP-500-ARCANA: Converts 1 Whisper into 10 Lumens.\n"
                   "Moderation prevents cascade failure. Mostly.";
        case MajorArcana::TheDevil:
            return "SCP-005-ARCANA: All diamond values doubled. Costs 1 sanity.\n"
                   "The key opens things that should remain closed.";
        case MajorArcana::TheTower:
            return "SCP-106-ARCANA: Destroys lowest card. Remaining cards score x3.\n"
                   "Structural integrity: compromised.";
        case MajorArcana::TheStar:
            return "SCP-179-B-ARCANA: Gain +15 chips per card with rank 7 or higher.\n"
                   "She points outward. Away from here.";
        case MajorArcana::TheMoon:
            return "SCP-1548-ARCANA: Card identities are hidden until scoring.\n"
                   "What you see is not what is there.";
        case MajorArcana::TheSun:
            return "SCP-999-ARCANA: All played cards gain +5 chips. You feel okay.\n"
                   "Anomalously okay. Note this in your report.";
        case MajorArcana::Judgement:
            return "SCP-2000-ARCANA: Restore the last hand you played, fully scored.\n"
                   "Reset is not the same as undo.";
        case MajorArcana::TheWorld:
            return "SCP-2399-FINAL: All hand type bonuses apply simultaneously.\n"
                   "Containment has failed. The world is the score.";
    }
    return "[DATA EXPUNGED]";
}

std::string TarotCard::reversedDesc() const {
    switch (arcana) {
        case MajorArcana::TheFool:
            return "[REVERSED] SCP-[REDACTED]: Cognitohazard intensifies. One random\n"
                   "card in your hand is replaced with an anomalous duplicate.";
        case MajorArcana::TheMagician:
            return "[REVERSED] SCP-███: Knowledge corrupts. Next card drawn has its\n"
                   "chip value set to 0. The object seems pleased.";
        case MajorArcana::TheHighPriestess:
            return "[REVERSED] SCP-████-A: Secrets become hostile. All hidden cards\n"
                   "deal 1 Whisper on draw.";
        case MajorArcana::TheEmpress:
            return "[REVERSED] SCP-055-ARCANA: You forget the effect. Hearts deal\n"
                   "half chips. You will also forget you forgot.";
        case MajorArcana::TheEmperor:
            return "[REVERSED] SCP-179-ARCANA: Authority inverted. All Spades\n"
                   "count as rank Two. The structure was always temporary.";
        case MajorArcana::TheHierophant:
            return "[REVERSED] SCP-2399-ARCANA: Doctrine corrupted. No pair bonuses\n"
                   "this round. The storm grows louder.";
        case MajorArcana::TheLovers:
            return "[REVERSED] SCP-166-ARCANA: Separation costs. Mismatched suits\n"
                   "each subtract 5 chips from total.";
        case MajorArcana::TheChariot:
            return "[REVERSED] SCP-682-ARCANA: No floor on score. It has been\n"
                   "wounded before. It remembers.";
        case MajorArcana::Strength:
            return "[REVERSED] SCP-096-ARCANA: You looked. Multiplier is halved.\n"
                   "It is coming. There is nothing to be done.";
        case MajorArcana::TheHermit:
            return "[REVERSED] SCP-087-ARCANA: You descended too far. Discard\n"
                   "one card at random. The stairwell has no end.";
        case MajorArcana::WheelOfFortune:
            return "[REVERSED] SCP-914-ARCANA: Setting: Rough. One card is\n"
                   "downgraded. The machine does not apologise.";
        case MajorArcana::Justice:
            return "[REVERSED] SCP-343-ARCANA: Balance broken. Score is halved\n"
                   "if you play a straight. He is not pleased.";
        case MajorArcana::TheHangedMan:
            return "[REVERSED] SCP-1425-ARCANA: Sacrifice denied. Skipping is\n"
                   "not permitted. Play or be played.";
        case MajorArcana::Death:
            return "[REVERSED] SCP-001-ARCANA: Death refuses. Your lowest-scoring\n"
                   "card cannot be removed this round.";
        case MajorArcana::Temperance:
            return "[REVERSED] SCP-500-ARCANA: Excess. Gain 20 chips. Gain\n"
                   "2 Whispers. The cure has side effects.";
        case MajorArcana::TheDevil:
            return "[REVERSED] SCP-005-ARCANA: The key turns the wrong way.\n"
                   "All clubs score 0 this round. You did this.";
        case MajorArcana::TheTower:
            return "[REVERSED] SCP-106-ARCANA: The tower stands. For now.\n"
                   "No destruction. No bonus. It is waiting.";
        case MajorArcana::TheStar:
            return "[REVERSED] SCP-179-B-ARCANA: She looks away. Cards with rank\n"
                   "7 or lower each subtract 3 chips.";
        case MajorArcana::TheMoon:
            return "[REVERSED] SCP-1548-ARCANA: The illusion collapses. All cards\n"
                   "revealed. Highest card scores double. Lowest scores zero.";
        case MajorArcana::TheSun:
            return "[REVERSED] SCP-999-ARCANA: The warmth is gone. Each played card\n"
                   "loses 3 chips. File an incident report.";
        case MajorArcana::Judgement:
            return "[REVERSED] SCP-2000-ARCANA: Reset incomplete. One random card\n"
                   "from the last hand returns — damaged.";
        case MajorArcana::TheWorld:
            return "[REVERSED] SCP-2399-FINAL: Containment is the illusion.\n"
                   "Score is halved. The world does not care.";
    }
    return "[DATA EXPUNGED]";
}

std::string TarotCard::displayName() const {
    return reversed ? name() + "  [REVERSED]" : name();
}
