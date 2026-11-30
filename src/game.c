#include "global.h"
#include <float.h>

struct Settings g_settings = {
    "Balatro.pak",
    8,
    4,
    3,
    0,
    5,
    2,
    2,
    2,
    true,
    true,
    false,
    false,
    2,
    1,
    10,
    10,
    0,
    false
};

struct GameState g_game_state;
struct Profile g_profile;

struct DeckType g_deck_types[DECK_TYPE_COUNT + 1] = {
    { DECK_TYPE_RED,       "Red Deck",       0, 0, { "+1 discard", "every round", "" }, "Unlocked from start" },
    { DECK_TYPE_BLUE,      "Blue Deck",      0, 2, { "+1 hand", "every round", "" }, "Discover 20 items" },
    { DECK_TYPE_YELLOW,    "Yellow Deck",    1, 2, { "Start with", "extra $10", "" }, "Discover 50 items" },
    { DECK_TYPE_GREEN,     "Green Deck",     2, 2, { "$2/hand, $1/discard", "no interest", "" }, "Discover 75 items" },
    { DECK_TYPE_BLACK,     "Black Deck",     3, 2, { "+1 Joker slot", "-1 hand", "" }, "Discover 100 items" },
    { DECK_TYPE_MAGIC,     "Magic Deck",     0, 3, { "+1 consumable slot", "2 Fool cards", "" }, "Win with Red Deck" },
    { DECK_TYPE_NEBULA,    "Nebula Deck",    3, 0, { "Telescope effect", "-1 consumable slot", "" }, "Win with Blue Deck" },
    { DECK_TYPE_GHOST,     "Ghost Deck",     6, 2, { "Start with Hex", "Spectrals in shop", "" }, "Win with Yellow Deck" },
    { DECK_TYPE_ABANDONED, "Abandoned Deck", 3, 3, { "No face cards", "in deck", "" }, "Win with Green Deck" },
    { DECK_TYPE_CHECKERED, "Checkered Deck", 1, 3, { "26 Spades", "26 Hearts", "" }, "Win with Black Deck" },
    { DECK_TYPE_ZODIAC,    "Zodiac Deck",    3, 4, { "Start with Tarot Merchant,", "Planet Merchant", "and Overstock" }, "Win on Red Stake" },
    { DECK_TYPE_PAINTED,   "Painted Deck",   4, 3, { "+2 hand size", "-1 Joker slot", "" }, "Win on Green Stake" },
    { DECK_TYPE_ANAGLYPH,  "Anaglyph Deck",  2, 4, { "Double Tags", "not yet ported", "" }, "Win on Black Stake" },
    { DECK_TYPE_PLASMA,    "Plasma Deck",    4, 2, { "Balance Chips/Mult", "x2 Blind size", "" }, "Win on Blue Stake" },
    { DECK_TYPE_ERRATIC,   "Erratic Deck",   2, 3, { "Random ranks", "and suits", "" }, "Win on Orange Stake" },
    { DECK_TYPE_CHALLENGE, "Challenge Deck", 0, 4, { "", "", "" }, "" }
};

static int g_new_run_deck_type = DECK_TYPE_RED;
static int g_new_run_stake = 1;
static int g_new_run_challenge = 0;

char *g_card_suits[4] = {
    "Hearts",
    "Clubs",
    "Diamonds",
    "Spades"
};

struct BossBlindType g_boss_blind_types[BOSS_BLIND_COUNT] = {
    { BOSS_BLIND_HOOK,          "The Hook",       "Discards 2 random cards after hand", "Discards 2 random", "cards after hand", 1, 2.0f, 5, false },
    { BOSS_BLIND_OX,            "The Ox",         "Most played hand sets money to $0", "Most played hand", "sets money to $0", 6, 2.0f, 5, false },
    { BOSS_BLIND_HOUSE,         "The House",      "First hand is drawn face down", "First hand drawn", "face down", 2, 2.0f, 5, false },
    { BOSS_BLIND_WALL,          "The Wall",       "Extra large blind", "Extra large", "blind", 2, 4.0, 5, false },
    { BOSS_BLIND_WHEEL,         "The Wheel",      "1 in 7 cards drawn face down", "1 in 7 cards", "drawn face down", 2, 2.0f, 5, false },
    { BOSS_BLIND_ARM,           "The Arm",        "Decrease played hand level by 1", "Played hand", "loses 1 level", 2, 2.0f, 5, false },
    { BOSS_BLIND_CLUB,          "The Club",       "All Club cards are debuffed", "All Club cards", "are debuffed", 1, 2.0f, 5, false },
    { BOSS_BLIND_FISH,          "The Fish",       "Cards drawn face down after hand", "Drawn face down", "after each hand", 2, 2.0f, 5, false },
    { BOSS_BLIND_PSYCHIC,       "The Psychic",    "Must play 5 cards", "Must play", "5 cards", 1, 2.0, 5, false },
    { BOSS_BLIND_GOAD,          "The Goad",       "All Spade cards are debuffed", "All Spade cards", "are debuffed", 1, 2.0f, 5, false },
    { BOSS_BLIND_WATER,         "The Water",      "Start with 0 discards", "Start with", "0 discards", 2, 2.0f, 5, false },
    { BOSS_BLIND_WINDOW,        "The Window",     "All Diamond cards are debuffed", "All Diamond cards", "are debuffed", 1, 2.0f, 5, false },
    { BOSS_BLIND_MANACLE,       "The Manacle",    "-1 hand size", "-1", "hand size", 1, 2.0f, 5, false },
    { BOSS_BLIND_EYE,           "The Eye",        "No repeat hand types", "No repeat", "hand types", 3, 2.0f, 5, false },
    { BOSS_BLIND_MOUTH,         "The Mouth",      "Only one hand type this round", "Only one hand", "type this round", 2, 2.0f, 5, false },
    { BOSS_BLIND_PLANT,         "The Plant",      "All face cards are debuffed", "All face cards", "are debuffed", 4, 2.0f, 5, false },
    { BOSS_BLIND_SERPENT,       "The Serpent",    "Always draw 3 cards after hand", "Always draw", "3 cards", 5, 2.0f, 5, false },
    { BOSS_BLIND_PILLAR,        "The Pillar",     "Cards played this Ante debuffed", "Cards played", "this Ante debuffed", 1, 2.0f, 5, false },
    { BOSS_BLIND_NEEDLE,        "The Needle",     "Play only 1 hand", "Play only", "1 hand", 2, 1.0f, 5, false },
    { BOSS_BLIND_HEAD,          "The Head",       "All Heart cards are debuffed", "All Heart cards", "are debuffed", 1, 2.0f, 5, false },
    { BOSS_BLIND_TOOTH,         "The Tooth",      "Lose $1 per card played", "Lose $1 per", "card played", 3, 2.0f, 5, false },
    { BOSS_BLIND_FLINT,         "The Flint",      "Base Chips and Mult are halved", "Base Chips/Mult", "are halved", 2, 2.0f, 5, false },
    { BOSS_BLIND_MARK,          "The Mark",       "Face cards are drawn face down", "Face cards drawn", "face down", 2, 2.0f, 5, false },
    { BOSS_BLIND_AMBER_ACORN,   "Amber Acorn",    "Flips and shuffles all Jokers", "Flips/shuffles", "all Jokers", 8, 2.0f, 8, true },
    { BOSS_BLIND_VERDANT_LEAF,  "Verdant Leaf",   "All cards debuffed until Joker sold", "All cards debuffed", "until Joker sold", 8, 2.0f, 8, true },
    { BOSS_BLIND_VIOLET_VESSEL, "Violet Vessel",  "Very large blind", "Very large", "blind", 8, 6.0f, 8, true },
    { BOSS_BLIND_CRIMSON_HEART, "Crimson Heart",  "Random Joker disabled every hand", "Random Joker", "disabled each hand", 8, 2.0f, 8, true },
    { BOSS_BLIND_CERULEAN_BELL, "Cerulean Bell",  "Forces 1 card selected", "Forces 1 card", "selected", 8, 2.0f, 8, true }
};

struct BlindTagType g_blind_tag_types[BLIND_TAG_COUNT] = {
    { "Uncommon Tag",     { "Shop has a free", "Uncommon Joker", "" }, 0, 0, 1 },
    { "Rare Tag",         { "Shop has a free", "Rare Joker", "" }, 1, 0, 1 },
    { "Negative Tag",     { "Next base edition shop", "Joker is free and", "becomes Negative" }, 2, 0, 2 },
    { "Foil Tag",         { "Next base edition shop", "Joker is free and", "becomes Foil" }, 3, 0, 1 },
    { "Holographic Tag",  { "Next base edition shop", "Joker is free and", "becomes Holographic" }, 0, 1, 1 },
    { "Polychrome Tag",   { "Next base edition shop", "Joker is free and", "becomes Polychrome" }, 1, 1, 1 },
    { "Investment Tag",   { "After defeating", "the Boss Blind,", "gain $25" }, 2, 1, 1 },
    { "Voucher Tag",      { "Adds one Voucher", "to the next shop", "" }, 3, 1, 1 },
    { "Boss Tag",         { "Rerolls the", "Boss Blind", "" }, 0, 2, 1 },
    { "Standard Tag",     { "Gives a free", "Mega Standard Pack", "" }, 1, 2, 2 },
    { "Charm Tag",        { "Gives a free", "Mega Arcana Pack", "" }, 2, 2, 1 },
    { "Meteor Tag",       { "Gives a free", "Mega Celestial Pack", "" }, 3, 2, 2 },
    { "Buffoon Tag",      { "Gives a free", "Mega Buffoon Pack", "" }, 4, 2, 2 },
    { "Handy Tag",        { "Gives $1 per played", "hand this run", "" }, 1, 3, 2 },
    { "Garbage Tag",      { "Gives $1 per unused", "discard this run", "" }, 2, 3, 2 },
    { "Ethereal Tag",     { "Gives a free", "Spectral Pack", "" }, 3, 3, 2 },
    { "Coupon Tag",       { "Initial cards and", "booster packs in next", "shop are free" }, 4, 0, 1 },
    { "Double Tag",       { "Gives a copy of the", "next selected Tag", "Double Tag excluded" }, 5, 0, 1 },
    { "Juggle Tag",       { "+3 hand size", "next round", "" }, 5, 1, 1 },
    { "D6 Tag",           { "Rerolls in next shop", "start at $0", "" }, 5, 3, 1 },
    { "Top-up Tag",       { "Create up to 2", "Common Jokers", "Must have room" }, 4, 1, 2 },
    { "Speed Tag",        { "Gives $5 per skipped", "Blind this run", "" }, 0, 3, 1 },
    { "Orbital Tag",      { "Upgrade a poker hand", "by 3 levels", "" }, 5, 2, 2 },
    { "Economy Tag",      { "Doubles your money", "Max of $40", "" }, 4, 3, 1 }
};

char *g_poker_hand_names[GAME_POKER_HAND_COUNT] =
{
    "",                 // GAME_POKER_HAND_NONE
    "High card",        // GAME_POKER_HAND_HIGH_CARD
    "Pair",             // GAME_POKER_HAND_PAIR
    "Two pair",         // GAME_POKER_HAND_TWO_PAIR
    "Three of a kind",  // GAME_POKER_HAND_THREE_OF_A_KIND
    "Straight",         // GAME_POKER_HAND_STRAIGHT
    "Flush",            // GAME_POKER_HAND_FLUSH
    "Full house",       // GAME_POKER_HAND_FULL_HOUSE
    "Four of a kind",   // GAME_POKER_HAND_FOUR_OF_A_KIND
    "Straight flush",   // GAME_POKER_HAND_STRAIGHT_FLUSH
    "Five of a kind",   // GAME_POKER_HAND_FIVE_OF_A_KIND
    "Flush house",      // GAME_POKER_HAND_FLUSH_HOUSE
    "Flush five"        // GAME_POKER_HAND_FLUSH_FIVE
};

struct JokerType g_joker_types[JOKER_TYPE_COUNT] = {
    { JOKER_TYPE_JOKER            ,"Joker",                 2, JOKER_RARITY_COMMON,   true , 0, 0, { "#2+4#- Mult", "", "", "", "", ""}},
    { JOKER_TYPE_GREEDY_JOKER     ,"Greedy Joker",          5, JOKER_RARITY_COMMON,   true , 6, 1, { "Played cards with #5Diamond#-", "suit give #2+3#- Mult", "when scored", "", "", ""}},
    { JOKER_TYPE_LUSTY_JOKER      ,"Lusty Joker",           5, JOKER_RARITY_COMMON,   true , 7, 1, { "Played cards with #3Heart#-", "suit give #2+3#- Mult", "when scored", "", "", ""}},
    { JOKER_TYPE_WRATHFUL_JOKER   ,"Wrathful Joker",        5, JOKER_RARITY_COMMON,   true , 8, 1, { "Played cards with Spade", "suit give #2+3#- Mult", "when scored", "", "", ""}},
    { JOKER_TYPE_GLUTTONOUS_JOKER ,"Gluttonous Joker",      5, JOKER_RARITY_COMMON,   true , 9, 1, { "Played cards with Club", "suit give #2+3#- Mult", "when scored", "", "", ""}},
    { JOKER_TYPE_JOLLY_JOKER      ,"Jolly Joker",           3, JOKER_RARITY_COMMON,   true , 2, 0, { "#2+8#- Mult if played", "hand contains a #5Pair#-", "", "", "", ""}},
    { JOKER_TYPE_ZANY_JOKER       ,"Zany Joker",            4, JOKER_RARITY_COMMON,   true , 3, 0, { "#2+12#- Mult if played", "hand contains a", "#5Three of a Kind#-", "", "", ""}},
    { JOKER_TYPE_MAD_JOKER        ,"Mad Joker",             4, JOKER_RARITY_COMMON,   true , 4, 0, { "#2+10#- Mult if played", "hand contains a", "#5Two Pair#-", "", "", ""}},
    { JOKER_TYPE_CRAZY_JOKER      ,"Crazy Joker",           4, JOKER_RARITY_COMMON,   true , 5, 0, { "#2+12#- Mult if played", "hand contains a", "#5Straight#-", "", "", ""}},
    { JOKER_TYPE_DROLL_JOKER      ,"Droll Joker",           4, JOKER_RARITY_COMMON,   true , 6, 0, { "#2+10#- Mult if played", "hand contains a #5Flush#-", "", "", "", ""}},
    { JOKER_TYPE_SLY_JOKER        ,"Sly Joker",             3, JOKER_RARITY_COMMON,   true , 0, 14,{ "#3+50#- Chips if played", "hand contains a #5Pair#-", "", "", "", ""}},
    { JOKER_TYPE_WILY_JOKER       ,"Wily Joker",            4, JOKER_RARITY_COMMON,   true , 1, 14,{ "#3+100#- Chips if played", "hand contains a", "#5Three of a Kind#-", "", "", ""}},
    { JOKER_TYPE_CLEVER_JOKER     ,"Clever Joker",          4, JOKER_RARITY_COMMON,   true , 2, 14,{ "#3+80#- Chips if played", "hand contains a", "#5Two Pair#-", "", "", ""}},
    { JOKER_TYPE_DEVIOUS_JOKER    ,"Devious Joker",         4, JOKER_RARITY_COMMON,   true , 3, 14,{ "#3+100#- Chips if played", "hand contains a", "#5Straight#-", "", "", ""}},
    { JOKER_TYPE_CRAFTY_JOKER     ,"Crafty Joker",          4, JOKER_RARITY_COMMON,   true , 4, 14,{ "#3+80#- Chips if played", "hand contains a #5Flush#-", "", "", "", ""}},
    { JOKER_TYPE_HALF_JOKER       ,"Half Joker",            5, JOKER_RARITY_COMMON,   true , 7, 0, { "#2+20#- Mult if played", " hand contains #53#- or", "fewer cards", "", "", ""}},
    { JOKER_TYPE_JOKER_STENCIL    ,"Joker Stencil",         8, JOKER_RARITY_UNCOMMON, true , 2, 5, { "#1#cx1#- Mult for each", "empty #5Joker#- slot.", "Joker Stencil included", "", "(Currently #1#cx#j#-)", ""}},
    { JOKER_TYPE_FOUR_FINGERS ,"Four Fingers", 7, JOKER_RARITY_UNCOMMON, true , 6, 6, { "All #5Flushes#- and #5Straights#-", "can be made with 4 cards", "", "", "", ""}},
    { JOKER_TYPE_MIME             ,"Mime",                  5, JOKER_RARITY_UNCOMMON, true , 4, 1, { "Retrigger all card", "#5held in hand#- abilities", "", "", "", ""}},
    { JOKER_TYPE_CREDIT_CARD      ,"Credit Card",           1, JOKER_RARITY_COMMON,   true , 5, 1, { "Go up to #2-$20#- in debt", "", "", "", "", ""}},
    { JOKER_TYPE_CEREMONIAL_DAGGER,"Ceremonial Dagger",     6, JOKER_RARITY_UNCOMMON, true , 5, 5, { "When #5Blind#- is selected,", "destroy Joker to the", "right and permanently", "add #5double#- its", "sell value to this #2Mult#-", "(Currently #2+#j#- Mult)"}},
    { JOKER_TYPE_BANNER           ,"Banner",                5, JOKER_RARITY_COMMON,   true , 1, 2, { "#3+30#- Chips for each", "remaining #5discard#-", "", "", "", ""}},
    { JOKER_TYPE_MYSTIC_SUMMIT    ,"Mystic Summit",         5, JOKER_RARITY_COMMON,   true , 2, 2, { "#2+15#- Mult when", "#50#- discards remaining", "", "", "", ""}},
    { JOKER_TYPE_MARBLE_JOKER     ,"Marble Joker",          6, JOKER_RARITY_UNCOMMON, true , 3, 2, { "Adds one #5Stone#- card", "to the deck when", "#5Blind#- is selected", "", "", ""}},
    { JOKER_TYPE_LOYALTY_CARD ,"Loyalty Card", 5, JOKER_RARITY_UNCOMMON, true , 4, 2, { "#c#1x4#- Mult every", "#56#- hands played", "#j", "", "", ""}},
    { JOKER_TYPE_8_BALL       ,"8 Ball", 5, JOKER_RARITY_COMMON, true , 0, 5, { "#41 in 4#- chance for each", "played #58#- to create", "a #6Tarot#- card when scored", "", "", ""}},
    { JOKER_TYPE_MISPRINT         ,"Misprint",              4, JOKER_RARITY_COMMON,   true , 6, 2, { "#2+0-23#- Mult", "", "", "", "", ""}},
    { JOKER_TYPE_DUSK             ,"Dusk",                  5, JOKER_RARITY_UNCOMMON, true , 4, 7, { "Retrigger all played", "cards in #5final#-", "#5hand#- of the round", "", "", ""}},
    { JOKER_TYPE_RAISED_FIST      ,"Raised Fist",           5, JOKER_RARITY_COMMON,   true , 8, 2, { "Adds #5double#- the rank", "of #5lowest#- ranked", "card held in hand", "to Mult", "", ""}},
    { JOKER_TYPE_CHAOS_THE_CLOWN  ,"Chaos the Clown",       4, JOKER_RARITY_COMMON,   true , 1, 0, { "#51#- free #4Reroll#- per shop", "", "", "", "", ""}},
    { JOKER_TYPE_FIBONACCI        ,"Fibonacci",             8, JOKER_RARITY_UNCOMMON, true , 1, 5, { "Each played #5Ace#-, #52#-, #53#-,", "#55#-, or #58#- gives", "#2+8#- Mult when scored", "", "", ""}},
    { JOKER_TYPE_STEEL_JOKER  ,"Steel Joker", 7, JOKER_RARITY_UNCOMMON, true , 7, 2, { "Gives #c#1x0.2#- Mult for each", "#5Steel Card#- in your", "#5full deck#-", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_SCARY_FACE       ,"Scary Face",            4, JOKER_RARITY_COMMON,   true , 2, 3, { "Played #5face#- cards give", " #3+30#- Chips when scored", "", "", "", ""}},
    { JOKER_TYPE_ABSTRACT_JOKER   ,"Abstract Joker",        4, JOKER_RARITY_COMMON,   true , 3, 3, { "#2+3#- Mult for each", "Joker card", "(Currently #2+#j#- Mult)", "", "", ""}},
    { JOKER_TYPE_DELAYED_GRAT ,"Delayed Gratification", 4, JOKER_RARITY_COMMON, true , 4, 3, { "Earn #5$2#- per #5discard#-", "if no discards are used", "by end of the round", "", "", ""}},
    { JOKER_TYPE_HACK             ,"Hack",                  6, JOKER_RARITY_UNCOMMON, true,  5, 2, { "Retrigger each played", "#52#-, #53#-, #54#-, or #55#-", "", "", "", ""}},
    { JOKER_TYPE_PAREIDOLIA       ,"Pareidolia",            5, JOKER_RARITY_UNCOMMON, true , 6, 3, { "All cards are considered", "#5face#- cards", "", "", "", ""}},
    { JOKER_TYPE_GROS_MICHEL      ,"Gros Michel",           5, JOKER_RARITY_COMMON,   true , 7, 6, { "#2+15#- Mult", "#41 in 6#- chance this", "is destroyed at", "the end of round.", "", ""}},
    { JOKER_TYPE_EVEN_STEVEN      ,"Even Steven",           4, JOKER_RARITY_COMMON,   true , 8, 3, { "Played cards with", "#5even#- rank give", "#2+4#- Mult when scored", "", "", ""}},
    { JOKER_TYPE_ODD_TODD         ,"Odd Todd",              4, JOKER_RARITY_COMMON,   true , 9, 3, { "Played cards with", "#5odd#- rank give", "#3+31#- Chips when scored", "", "", ""}},
    { JOKER_TYPE_SCHOLAR          ,"Scholar",               4, JOKER_RARITY_COMMON,   true , 0, 4, { "Played #5Aces#- give", "#3+20#- Chips and", "#2+4#- Mult when scored", "", "", ""}},
    { JOKER_TYPE_BUSINESS_CARD    ,"Business Card",         4, JOKER_RARITY_COMMON,   true , 1, 4, { "Played #5face#- cards have", " a #41 in 2#- chance", "to give #5$2#- when scored", "", "", ""}},
    { JOKER_TYPE_SUPERNOVA        ,"Supernova",             5, JOKER_RARITY_COMMON,   true , 2, 4, { "Adds the number of times", "#5poker hand#- has been", "played this run to Mult", "", "", ""}},
    { JOKER_TYPE_RIDE_THE_BUS     ,"Ride the Bus",          6, JOKER_RARITY_COMMON,   true,  1, 6, { "This Joker gains", "#2+1#- Mult per #5consecutive#-", "hand played without", "a scoring #5face#- card", "(Currently #2+#j#- Mult)", ""}},
    { JOKER_TYPE_SPACE_JOKER      ,"Space Joker",           5, JOKER_RARITY_UNCOMMON, true , 3, 5, { "#41 in 4#- chance to", "upgrade level of", "played #5poker hand#-", "", "", ""}},
    { JOKER_TYPE_EGG          ,"Egg", 4, JOKER_RARITY_COMMON, true , 0, 10, { "Gains #5$3#- of", "sell value at", "end of round", "", "", ""}},
    { JOKER_TYPE_BURGLAR          ,"Burglar",               6, JOKER_RARITY_UNCOMMON, true , 1, 10,{ "When #5Blind#- is selected,", " gain #3+3#- Hands and", "lose #5all discards#-", "", "", ""}},
    { JOKER_TYPE_BLACKBOARD   ,"Blackboard", 6, JOKER_RARITY_UNCOMMON, true , 2, 10, { "#c#1x3#- Mult if all", "cards held in hand", "are #5Spades#- or #5Clubs#-", "", "", ""}},
    { JOKER_TYPE_RUNNER       ,"Runner", 5, JOKER_RARITY_COMMON, true , 3, 10, { "Gains #3+15#- Chips", "if played hand", "contains a #5Straight#-", "(Currently #3+#j#- Chips)", "", ""}},
    { JOKER_TYPE_ICE_CREAM        ,"Ice Cream",             5, JOKER_RARITY_COMMON,   true , 4, 10,{ "#3+#j#- Chips", "#3-5#- Chips for", "every hand played", "", "", ""}},
    { JOKER_TYPE_DNA              ,"DNA",                   8, JOKER_RARITY_RARE,     true , 5, 10,{ "If #5first hand#- of round has", "only #51#- card, add a", "permanent copy to deck", "and draw it to #5hand#-", "", ""}},
    { JOKER_TYPE_SPLASH           ,"Splash",                3, JOKER_RARITY_COMMON,   true , 6, 10,{ "Every #5played card#-", "counts in scoring", "", "", "", ""}},
    { JOKER_TYPE_BLUE_JOKER       ,"Blue Joker",            5, JOKER_RARITY_COMMON,   true,  7, 10,{ "#3+2#- Chips for each", "remaining card in #5deck#-", "", "(Currently #3+#j#- Chips)", "", ""}},
    { JOKER_TYPE_SIXTH_SENSE  ,"Sixth Sense", 6, JOKER_RARITY_UNCOMMON, true , 8, 10, { "If #5first hand#- of round is", "a single #56#-, destroy it and", "create a #7Spectral#- card", "(Must have room)", "", ""}},
    { JOKER_TYPE_CONSTELLATION,"Constellation", 6, JOKER_RARITY_UNCOMMON, true , 9, 10, { "This Joker gains", "#c#1x0.1#- Mult every time", "a #7Planet#- card is used", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_HIKER            ,"Hiker",                 5, JOKER_RARITY_UNCOMMON, true,  0, 11,{ "Every played #5card#-", "permanently gains", "#2+5#- Chips when scored", "", "", ""}},
    { JOKER_TYPE_FACELESS_JOKER   ,"Faceless Joker",        4, JOKER_RARITY_COMMON,   true , 1, 11,{ "Earn #5$5#- if #53#- or more", "#5face cards#- are", "discarded at", "the same time", "", ""}},
    { JOKER_TYPE_GREEN_JOKER      ,"Green Joker",           4, JOKER_RARITY_COMMON,   true , 2, 11,{ "#2+1#- Mult per hand played", "#2-1#- Mult per discard", "(Currently #2+#j#- Mult)", "", "", ""}},
    { JOKER_TYPE_SUPERPOSITION    ,"Superposition",         4, JOKER_RARITY_COMMON,   true , 3, 11,{ "Create a #6Tarot#- card", "if poker hand contains", "an #5Ace#- and a #5Straight#-", "", "", ""}},
    { JOKER_TYPE_TO_DO_LIST       ,"To Do List",            4, JOKER_RARITY_COMMON,   true , 4, 11,{ "Earn #5$4#- if", " poker hand is a", "#5#j#-", "", "(poker hand changes", "at end of round)"}},
    { JOKER_TYPE_CAVENDISH        ,"Cavendish",             4, JOKER_RARITY_COMMON,   true , 5, 11,{ "#c#1x3#- Mult", "#41 in 1000#- chance this", "card is destroyed", "at the end of round", "", ""}},
    { JOKER_TYPE_CARD_SHARP   ,"Card Sharp", 6, JOKER_RARITY_UNCOMMON, true , 6, 11, { "#c#1x3#- Mult if played", "#5poker hand#- has already", "been played this round", "", "", ""}},
    { JOKER_TYPE_RED_CARD     ,"Red Card", 5, JOKER_RARITY_COMMON, true , 7, 11, { "This Joker gains", "#2+3#- Mult when any", "#5Booster Pack#- is skipped", "(Currently #2+#j#- Mult)", "", ""}},
    { JOKER_TYPE_MADNESS      ,"Madness", 7, JOKER_RARITY_UNCOMMON, true , 8, 11, { "When #5Small Blind#- or #5Big Blind#-", "is selected, gain #c#1x0.5#- Mult", "and #2destroy#- a random #5Joker#-", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_SQUARE_JOKER ,"Square Joker", 4, JOKER_RARITY_COMMON, true , 9, 11, { "This Joker gains #3+4#- Chips", "if played hand has", "exactly #54#- cards", "(Currently #3+#j#- Chips)", "", ""}},
    { JOKER_TYPE_SEANCE       ,"Seance", 6, JOKER_RARITY_UNCOMMON, true , 0, 12, { "If #5poker hand#- is a", "#5Straight Flush#-, create a", "random #7Spectral#- card", "(Must have room)", "", ""}},
    { JOKER_TYPE_RIFF_RAFF        ,"Riff-raff",             6, JOKER_RARITY_COMMON,   true , 1, 12,{ "When #5Blind#- is selected,", " create #52#- #3Common#- #5Jokers#-", "", "", "", ""}},
    { JOKER_TYPE_VAMPIRE      ,"Vampire", 7, JOKER_RARITY_UNCOMMON, true , 2, 12, { "This Joker gains #c#1x0.1#- Mult", "per scoring #5Enhanced#- card played,", "removes card #5Enhancement#-", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_SHORTCUT     ,"Shortcut", 7, JOKER_RARITY_UNCOMMON, true , 3, 12, { "Allows #5Straights#- to be", "made with gaps of #51#- rank", "(ex: #510 8 6 5 3#-)", "", "", ""}},
    { JOKER_TYPE_HOLOGRAM     ,"Hologram", 7, JOKER_RARITY_UNCOMMON, true , 4, 12, { "This Joker gains #c#1x0.25#- Mult", "every time a #5playing card#-", "is added to your deck", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_VAGABOND         ,"Vagabond",              8, JOKER_RARITY_RARE,     true , 5, 12,{ "Create a #6Tarot#- card", "if hand is played", "with #5$4#- or less", "", "", ""}},
    { JOKER_TYPE_BARON            ,"Baron",                 8, JOKER_RARITY_RARE,     true , 6, 12,{ "Each #5King#- held", "in hand gives", "#c#1x1.5#- Mult", "", "", ""}},
    { JOKER_TYPE_CLOUD_9      ,"Cloud 9", 7, JOKER_RARITY_UNCOMMON, true , 7, 12, { "Earn #5$1#- for each", "#59#- in your #5full deck#-", "at end of round", "(Currently #5$#j#-)", "", ""}},
    { JOKER_TYPE_ROCKET           ,"Rocket",                6, JOKER_RARITY_UNCOMMON, true , 8, 12,{ "Earn #5$#j#- at end", "of round. Payout", "increases by #5$2#-", "when #5Boss Blind#-", "is defeated", ""}},
    { JOKER_TYPE_OBELISK      ,"Obelisk", 8, JOKER_RARITY_RARE, true , 9, 12, { "This Joker gains #c#1x0.2#- Mult", "per #5consecutive#- hand played", "without playing your", "most played #5poker hand#-", "(Currently #c#1x#j#- Mult)", ""}},
    { JOKER_TYPE_MIDAS_MASK       ,"Midas Mask",            7, JOKER_RARITY_UNCOMMON, true , 0, 13,{ "All played #5face#- cards", "become #5Gold#- cards", "when scored", "", "", ""}},
    { JOKER_TYPE_LUCHADOR     ,"Luchador", 5, JOKER_RARITY_UNCOMMON, true , 1, 13, { "Sell this card to", "disable the current", "#5Boss Blind#-", "", "", ""}},
    { JOKER_TYPE_PHOTOGRAPH       ,"Photograph",            5, JOKER_RARITY_COMMON,   true , 2, 13,{ "First played #5face#-", "card gives #c#1x2#- Mult", "when scored", "", "", ""}},
    { JOKER_TYPE_GIFT_CARD    ,"Gift Card", 6, JOKER_RARITY_UNCOMMON, true , 3, 13, { "Add #5$1#- of sell value", "to every #5Joker#- and", "#5Consumable#- card at", "end of round", "", ""}},
    { JOKER_TYPE_TURTLE_BEAN  ,"Turtle Bean", 6, JOKER_RARITY_UNCOMMON, true , 4, 13, { "#5+#j#- hand size,", "reduces by #21#-", "each round", "", "", ""}},
    { JOKER_TYPE_EROSION      ,"Erosion", 6, JOKER_RARITY_UNCOMMON, true , 5, 13, { "#2+4#- Mult for each", "card below #552#-", "in your full deck", "(Currently #2+#j#- Mult)", "", ""}},
    { JOKER_TYPE_RESERVED_PARKING,"Reserved Parking", 6, JOKER_RARITY_COMMON, true , 6, 13, { "Each #5face#- card", "held in hand has", "a #41 in 2#- chance", "to give #5$1#-", "", ""}},
    { JOKER_TYPE_MAIL_IN_REBATE,"Mail-In Rebate", 4, JOKER_RARITY_COMMON, true , 7, 13, { "Earn #5$5#- for each", "discarded #5#j#-, rank", "changes every round", "", "", ""}},
    { JOKER_TYPE_TO_THE_MOON      ,"To the Moon",           5, JOKER_RARITY_UNCOMMON, true , 8, 13,{ "Earn an extra #5$1#-", "of interest for", "every #5$5#- you have", "at end of round", "", ""}},
    { JOKER_TYPE_HALLUCINATION,"Hallucination", 4, JOKER_RARITY_COMMON, true , 9, 13, { "#41 in 2#- chance to create", "a #6Tarot#- card when any", "#5Booster Pack#- is opened", "(Must have room)", "", ""}},
    { JOKER_TYPE_FORTUNE_TELLER,"Fortune Teller", 6, JOKER_RARITY_COMMON, true , 7, 5, { "#2+1#- Mult per #6Tarot#-", "card used this run", "(Currently #2+#j#-)", "", "", ""}},
    { JOKER_TYPE_JUGGLER          ,"Juggler",               4, JOKER_RARITY_COMMON,   true , 0,  1,{ "#5+1#- hand size", "", "", "", "", ""}},
    { JOKER_TYPE_DRUNKARD         ,"Drunkard",              4, JOKER_RARITY_COMMON,   true , 1,  1,{ "#2+1#- discard", "each round", "", "", "", ""}},
    { JOKER_TYPE_STONE_JOKER  ,"Stone Joker", 6, JOKER_RARITY_UNCOMMON, true , 9, 0, { "Gives #3+25#- Chips for", "each #5Stone Card#-", "in your #5full deck#-", "(Currently #3+#j#- Chips)", "", ""}},
    { JOKER_TYPE_GOLDEN_JOKER     ,"Golden Joker",          6, JOKER_RARITY_COMMON,   true,  9,  2,{ "Earn #5$4#-", "at end of round", "", "", "", ""}},
    { JOKER_TYPE_LUCKY_CAT    ,"Lucky Cat", 6, JOKER_RARITY_UNCOMMON, true , 5, 14, { "This Joker gains", "#c#1x0.25#- Mult every time", "a #5Lucky#- card", "#4successfully#- triggers", "(Currently #c#1x#j#- Mult)", ""}},
    { JOKER_TYPE_BASEBALL_CARD,"Baseball Card", 8, JOKER_RARITY_RARE, true , 6, 14, { "#5Uncommon#- Jokers", "each give #c#1x1.5#- Mult", "", "", "", ""}},
    { JOKER_TYPE_BULL             ,"Bull",                  6, JOKER_RARITY_UNCOMMON, true , 7, 14,{ "#3+2#- Chips for each", "#5$1#- you have", "(Currently #3+#j#- Chips)", "", "", ""}},
    { JOKER_TYPE_DIET_COLA    ,"Diet Cola", 6, JOKER_RARITY_UNCOMMON, true , 8, 14, { "Sell this card to", "create a free", "#5Double Tag#-", "", "", ""}},
    { JOKER_TYPE_TRADING_CARD ,"Trading Card", 6, JOKER_RARITY_UNCOMMON, true , 9, 14, { "If #5first discard#- of round", "has only #51#- card, destroy", "it and earn #5$3#-", "", "", ""}},
    { JOKER_TYPE_FLASH_CARD   ,"Flash Card", 5, JOKER_RARITY_UNCOMMON, true , 0, 15, { "This Joker gains #2+2#- Mult", "per #5reroll#- in the shop", "(Currently #2+#j#- Mult)", "", "", ""}},
    { JOKER_TYPE_POPCORN          ,"Popcorn",               5, JOKER_RARITY_COMMON,   true , 1, 15,{ "#2+#j#- Mult", "#2-4#- Mult per", "round played", "", "", ""}},
    { JOKER_TYPE_SPARE_TROUSERS   ,"Spare Trousers",        6, JOKER_RARITY_UNCOMMON, true , 4, 15,{ "This Joker gains", "#2+2#- Mult if played hand", "contains a #5Two Pair#-", "(Currently #2+#j#- Mult)", "", ""}},
    { JOKER_TYPE_ANCIENT_JOKER    ,"Ancient Joker",         8, JOKER_RARITY_RARE,     true , 7, 15,{ "Each played card with", "#5#j#- gives", "#c#1x1.5#- Mult when scored", "", "(suit changes at", "end of round)"}},
    { JOKER_TYPE_RAMEN        ,"Ramen", 6, JOKER_RARITY_UNCOMMON, true , 2, 15, { "#c#1x#j#- Mult,", "loses #c#1x0.01#- Mult", "per card discarded", "", "", ""}},
    { JOKER_TYPE_WALKIE_TALKIE    ,"Walkie Talkie",         4, JOKER_RARITY_COMMON,   true , 8, 15,{ "Each played #510#- or #54#-", "gives #3+10#- Chips and", "#2+4#- Mult when scored", "", "", ""}},
    { JOKER_TYPE_SELTZER      ,"Seltzer", 6, JOKER_RARITY_UNCOMMON, true , 3, 15, { "Retrigger all", "cards played for", "the next #5#j#- hands", "", "", ""}},
    { JOKER_TYPE_CASTLE       ,"Castle", 6, JOKER_RARITY_UNCOMMON, true , 9, 15, { "This Joker gains #3+3#- Chips", "per discarded #5#k#- card,", "suit changes every round", "(Currently #3+#j#- Chips)", "", ""}},
    { JOKER_TYPE_SMILEY_FACE      ,"Smiley Face",           4, JOKER_RARITY_COMMON,   true,  6, 15,{ "Played #5face#- cards", "give #2+5#- Mult", "when scored", "", "", ""}},
    { JOKER_TYPE_CAMPFIRE     ,"Campfire", 9, JOKER_RARITY_RARE, true , 5, 15, { "This Joker gains #c#1x0.25#- Mult", "for each card #5sold#-, resets", "when #5Boss Blind#- is defeated", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_GOLDEN_TICKET,"Golden Ticket", 5, JOKER_RARITY_COMMON, true , 5, 3, { "Played #5Gold#- cards", "earn #5$4#- when scored", "", "", "", ""}},
    { JOKER_TYPE_MR_BONES     ,"Mr. Bones", 5, JOKER_RARITY_UNCOMMON, true , 3, 4, { "Prevents Death", "if chips scored", "are at least #525%#- of", "required chips", "#2self destructs#-", ""}},
    { JOKER_TYPE_ACROBAT          ,"Acrobat",               6, JOKER_RARITY_UNCOMMON, true,  2,  1,{ "#1#cx3#- Mult on", "#5final hand#-", "of round", "", "", ""}},
    { JOKER_TYPE_SOCK_AND_BUSKIN  ,"Sock and Buskin",       6, JOKER_RARITY_UNCOMMON, true,  3,  1,{ "Retrigger all played", "#5face#- cards", "", "", "", ""}},
    { JOKER_TYPE_SWASHBUCKLER     ,"Swashbuckler",          4, JOKER_RARITY_COMMON,   true,  9,  5,{ "Adds the sell value", "of all other owned", "#5Jokers#- to Mult", "", "(Currently #2+#j#- Mult)", ""}},
    { JOKER_TYPE_TROUBADOUR       ,"Troubadour",             6, JOKER_RARITY_UNCOMMON, true,  0,  2,{ "#5+2#- hand size,", "#3-1#- hand per round", "", "", "", ""}},
    { JOKER_TYPE_CERTIFICATE  ,"Certificate", 6, JOKER_RARITY_UNCOMMON, true , 8, 8, { "When round begins,", "add a random #5playing card#-", "with a random #5seal#-", "to your hand", "", ""}},
    { JOKER_TYPE_SMEARED_JOKER    ,"Smeared Joker",         7, JOKER_RARITY_UNCOMMON, true , 4,  6,{ "#5Hearts#- and #5Diamonds#-", "count as the same suit,", "#5Spades#- and #5Clubs#-", "count as the same suit", "", ""}},
    { JOKER_TYPE_THROWBACK    ,"Throwback", 6, JOKER_RARITY_UNCOMMON, true , 5, 7, { "#c#1x0.25#- Mult for each", "#5Blind#- skipped this run", "(Currently #c#1x#j#- Mult)", "", "", ""}},
    { JOKER_TYPE_HANGING_CHAD     ,"Hanging Chad",          4, JOKER_RARITY_COMMON  , true , 9,  6,{ "Retrigger #5first#- played", "card used in scoring", "#52#- additional times", "", "", ""}},
    { JOKER_TYPE_ROUGH_GEM        ,"Rough Gem",             7, JOKER_RARITY_UNCOMMON, true , 9,  7,{ "Played cards with", "#5Diamond#- suit earn", "#5$1#- when scored ", "", "", ""}},
    { JOKER_TYPE_BLOODSTONE       ,"Bloodstone",            7, JOKER_RARITY_UNCOMMON, true , 0,  8,{ "#41 in 2#- chance for", "played cards with", "#5Heart#- suit to give", "#1#cx1.5#- Mult when scored", "", ""}},
    { JOKER_TYPE_ARROWHEAD        ,"Arrowhead",             7, JOKER_RARITY_UNCOMMON, true , 1,  8,{ "Played cards with", "#5Spade#- suit give", "#3+50#- Chips when scored", "", "", ""}},
    { JOKER_TYPE_ONYX_AGATE       ,"Onyx Agate",            7, JOKER_RARITY_UNCOMMON, true , 2,  8,{ "Played cards with", "#5Club#- suit give", "#2+7#- Mult when scored", "", "", ""}},
    { JOKER_TYPE_GLASS_JOKER  ,"Glass Joker", 6, JOKER_RARITY_UNCOMMON, true , 1, 3, { "This Joker gains #c#1x0.75#- Mult", "for every #5Glass Card#-", "that is destroyed", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_SHOWMAN      ,"Showman", 5, JOKER_RARITY_UNCOMMON, true , 6, 5, { "#5Joker#-, #6Tarot#-, #7Planet#-,", "and #7Spectral#- cards may", "appear multiple times", "", "", ""}},
    { JOKER_TYPE_FLOWERPOT    ,"Flower Pot", 6, JOKER_RARITY_UNCOMMON, true , 0, 6, { "#c#1x3#- Mult if poker", "hand contains a", "#5Diamond#- card, #5Club#- card,", "#5Heart#- card, and #5Spade#- card", "", ""}},
    { JOKER_TYPE_BLUEPRINT        ,"Blueprint",            10, JOKER_RARITY_RARE,     true , 0,  3,{ "Copies ability of", "#5Joker#- to the right", "", "", "", ""}},
    { JOKER_TYPE_WEE_JOKER    ,"Wee Joker", 8, JOKER_RARITY_RARE, true , 0, 0, { "This Joker gains", "#3+8#- Chips when each", "played #52#- is scored", "(Currently #3+#j#- Chips)", "", ""}},
    { JOKER_TYPE_MERRY_ANDY   ,"Merry Andy", 7, JOKER_RARITY_UNCOMMON, true , 8, 0, { "#2+3#- discards each", "round,", "#2-1#- hand size", "", "", ""}},
    { JOKER_TYPE_OOPS_ALL_6S      ,"Oops! All 6s",          4, JOKER_RARITY_UNCOMMON, true , 5,  6,{ "Doubles all #5listed#-", "probabilities", "", "", "", ""}},
    { JOKER_TYPE_THE_IDOL     ,"The Idol", 6, JOKER_RARITY_UNCOMMON, true , 6, 7, { "Each played #5#j#-", "gives #c#1x2#- Mult", "when scored", "Card changes every round", "", ""}},
    { JOKER_TYPE_SEEING_DOUBLE,"Seeing Double", 6, JOKER_RARITY_UNCOMMON, true , 4, 4, { "#c#1x2#- Mult if played", "hand has a scoring", "#5Club#- card and a scoring", "card of any other #5suit#-", "", ""}},
    { JOKER_TYPE_MATADOR      ,"Matador", 7, JOKER_RARITY_UNCOMMON, true , 4, 5, { "Earn #5$8#- if played", "hand triggers the", "#5Boss Blind#- ability", "", "", ""}},
    { JOKER_TYPE_HIT_THE_ROAD ,"Hit the Road", 8, JOKER_RARITY_RARE, true , 8, 5, { "This Joker gains", "#c#1x0.5#- Mult for every", "#5Jack#- discarded this round", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_THE_DUO          ,"The Duo",               8, JOKER_RARITY_RARE,     true,  5,  4,{ "#1#cx2#- Mult if played", "hand contains a #5Pair#-", "", "", "", ""}},
    { JOKER_TYPE_THE_TRIO         ,"The Trio",              8, JOKER_RARITY_RARE,     true,  6,  4,{ "#1#cx3#- Mult if played", "hand contains a", "#5Three of a Kind#-", "", "", ""}},
    { JOKER_TYPE_THE_FAMILY       ,"The Family",            8, JOKER_RARITY_RARE,     true,  7,  4,{ "#1#cx4#- Mult if played", "hand contains a", "#5Four of a Kind#-", "", "", ""}},
    { JOKER_TYPE_THE_ORDER        ,"The Order",             8, JOKER_RARITY_RARE,     true,  8,  4,{ "#1#cx3#- Mult if played", "hand contains a", "#5Straight#-", "", "", ""}},
    { JOKER_TYPE_THE_TRIBE        ,"The Tribe",             8, JOKER_RARITY_RARE,     true,  9,  4,{ "#1#cx2#- Mult if played", "hand contains a", "#5Flush#-", "", "", ""}},
    { JOKER_TYPE_STUNTMAN         ,"Stuntman",              7, JOKER_RARITY_RARE,     true,  8,  6,{ "#3+250#- Chips,", "#5-2#- hand size", "", "", "", ""}},
    { JOKER_TYPE_INVISIBLE_JOKER,"Invisible Joker", 8, JOKER_RARITY_RARE, true , 1, 7, { "After #52#- rounds,", "sell this card to", "#5Duplicate#- a random #5Joker#-", "(Currently #j/2)", "", ""}},
    { JOKER_TYPE_BRAINSTORM       ,"Brainstorm",           10, JOKER_RARITY_RARE,     true,  7,  7,{ "Copies the ability", "of leftmost #5Joker#-", "", "", "", ""}},
    { JOKER_TYPE_SATELLITE    ,"Satellite", 6, JOKER_RARITY_UNCOMMON, true , 8, 7, { "Earn #5$1#- at end of", "round per unique #7Planet#-", "card used this run", "(Currently #5$#j#-)", "", ""}},
    { JOKER_TYPE_SHOOT_THE_MOON,"Shoot the Moon", 5, JOKER_RARITY_COMMON, true , 2, 6, { "Each #5Queen#-", "held in hand", "gives #2+13#- Mult", "", "", ""}},
    { JOKER_TYPE_DRIVERS_LICENSE,"Driver's License", 7, JOKER_RARITY_RARE, true , 0, 7, { "#c#1x3#- Mult if you have", "at least #516#- Enhanced", "cards in your full deck", "(Currently #5#j#-)", "", ""}},
    { JOKER_TYPE_CARTOMANCER  ,"Cartomancer", 6, JOKER_RARITY_UNCOMMON, true , 7, 3, { "Create a #6Tarot#- card", "when #5Blind#- is selected", "(Must have room)", "", "", ""}},
    { JOKER_TYPE_ASTRONOMER   ,"Astronomer", 8, JOKER_RARITY_UNCOMMON, true , 2, 7, { "All #7Planet#- cards and", "#7Celestial Packs#- in", "the shop are #5free#-", "", "", ""}},
    { JOKER_TYPE_BURNT_JOKER  ,"Burnt Joker", 8, JOKER_RARITY_RARE, true , 3, 7, { "Upgrade the level of", "the first discarded", "#5poker hand#- each round", "", "", ""}},
    { JOKER_TYPE_BOOTSTRAPS   ,"Bootstraps", 7, JOKER_RARITY_UNCOMMON, true , 9, 8, { "#2+2#- Mult for every", "#5$5#- you have", "(Currently #2+#j#- Mult)", "", "", ""}},
    { JOKER_TYPE_CANIO        ,"Caino", 20, JOKER_RARITY_LEGENDARY, true , 3, 8, { "This Joker gains", "#c#1x1#- Mult when a", "#5face#- card is destroyed", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_TRIBOULET    ,"Triboulet", 20, JOKER_RARITY_LEGENDARY, true , 4, 8, { "Played #5Kings#- and", "#5Queens#- each give", "#c#1x2#- Mult when scored", "", "", ""}},
    { JOKER_TYPE_YORICK       ,"Yorick", 20, JOKER_RARITY_LEGENDARY, true , 5, 8, { "This Joker gains", "#c#1x1#- Mult every #523#-", "cards discarded", "(Currently #c#1x#j#- Mult)", "", ""}},
    { JOKER_TYPE_CHICOT       ,"Chicot", 20, JOKER_RARITY_LEGENDARY, true , 6, 8, { "Disables effect of", "every #5Boss Blind#-", "", "", "", ""}},
    { JOKER_TYPE_PARKEO       ,"Perkeo", 20, JOKER_RARITY_LEGENDARY, true , 7, 8, { "Creates a #6Negative#- copy of", "#51#- random #5consumable#-", "card in your possession", "at the end of the shop", "", ""}},
};

struct PlanetType g_planet_types[PLANET_TYPE_COUNT] = {
    { PLANET_TYPE_PLUTO   , "Pluto",    GAME_POKER_HAND_HIGH_CARD,       1, 10, 8, 3},
    { PLANET_TYPE_MERCURY , "Mercury",  GAME_POKER_HAND_PAIR,            1, 15, 0, 3},
    { PLANET_TYPE_URANUS  , "Uranus",   GAME_POKER_HAND_TWO_PAIR,        1, 20, 6, 3},
    { PLANET_TYPE_VENUS   , "Venus",    GAME_POKER_HAND_THREE_OF_A_KIND, 2, 20, 1, 3},
    { PLANET_TYPE_SATURN  , "Saturn",   GAME_POKER_HAND_STRAIGHT,        4, 30, 5, 3},
    { PLANET_TYPE_JUPITER , "Jupiter",  GAME_POKER_HAND_FLUSH,           2, 15, 4, 3},
    { PLANET_TYPE_EARTH   , "Earth",    GAME_POKER_HAND_FULL_HOUSE,      2, 25, 2, 3},
    { PLANET_TYPE_MARS    , "Mars",     GAME_POKER_HAND_FOUR_OF_A_KIND,  3, 30, 3, 3},
    { PLANET_TYPE_NEPTUNE , "Neptune",  GAME_POKER_HAND_STRAIGHT_FLUSH,  4, 40, 7, 3},
    { PLANET_TYPE_PLANET_X, "Planet X", GAME_POKER_HAND_FIVE_OF_A_KIND,  3, 35, 9, 2},
    { PLANET_TYPE_CERES    ,"Ceres",    GAME_POKER_HAND_FLUSH_HOUSE,     4, 40, 8, 2},
    { PLANET_TYPE_ERIS     ,"Eris",     GAME_POKER_HAND_FLUSH_FIVE,      3, 50, 3, 2}
};

struct TarotType g_tarot_types[TAROT_TYPE_COUNT] = {
    { TAROT_TYPE_FOOL         , "The Fool",             0, 0, 0, 0, { "Creates a copy of the", "last Tarot or", "Planet card used.", "(#5#t#-)" } },
    { TAROT_TYPE_MAGICIAN     , "The Magician",         1, 2, 1, 0, { "Enhances #52#- selected", "cards to #5Lucky Cards#-", "", "" } },
    { TAROT_TYPE_PRIESTESS    , "The High Priestess",   0, 0, 2, 0, { "Creates up to #52#- random", "Planet cards", "", "" } },
    { TAROT_TYPE_EMPRESS      , "The Empress",          1, 2, 3, 0, { "Enhances #52#- selected", "cards to Mult Cards", "", "" } },
    { TAROT_TYPE_EMPEROR      , "The Emperor",          0, 0, 4, 0, { "Creates up to", "#52#- random #6Tarot#- cards", "", "" } },
    { TAROT_TYPE_HIEROPHANT   , "The Hierophant",       1, 2, 5, 0, { "Enhances #52#- selected", "cards to #5Bonus Cards#-", "", "" } },
    { TAROT_TYPE_LOVERS       , "The Lovers",           1, 1, 6, 0, { "Enhances #51#- selected", "card into a #5Wild Card#-", "", "" } },
    { TAROT_TYPE_CHARIOT      , "The Chariot",          1, 1, 7, 0, { "Enhances #51#- selected", "card into a #5Steel Card#-", "", "" } },
    { TAROT_TYPE_JUSTICE      , "Justice",              1, 1, 8, 0, { "Enhances #51#- selected", "card into a #5Glass Card#-", "", "" } },
    { TAROT_TYPE_HERMIT       , "The Hermit",           0, 0, 9, 0, { "Doubles money", "", "(Max of #5$20#-)", "" } },
    { TAROT_TYPE_WHEEL_FORTUNE, "The Wheel Fortune",    0, 0, 0, 1, { "#41 in 4#- chance to add", "Foil, Holographic,", "or Polychrome edition", "to a random #5Joker#-" } },
    { TAROT_TYPE_STRENGTH     , "Strength",             1, 2, 1, 1, { "Increases rank of up", "to #52#- selected cards by #51#-", "", "" } },
    { TAROT_TYPE_HANGED_MAN   , "Hanged Man",           1, 2, 2, 1, { "Destroys up to", "#52#- selected cards", "", "" } },
    { TAROT_TYPE_DEATH        , "Death",                2, 2, 3, 1, { "Select #52#- cards,", "convert the #5left#- card", "into the #5right#- card", "" } },
    { TAROT_TYPE_TEMPERANCE   , "Temperance",           0, 0, 4, 1, { "Gives the total", "sell value of all", "current #5Jokers#-", "(Max of #5$50#-)" } },
    { TAROT_TYPE_DEVIL        , "The Devil",            1, 1, 5, 1, { "Enhances #51#- selected", "card into a #5Gold Card#-", "", "" } },
    { TAROT_TYPE_TOWER        , "The Tower",            1, 1, 6, 1, { "Enhances #51#- selected", "card into a #5Stone Card#-", "", "" } },
    { TAROT_TYPE_STAR         , "The Star",             1, 3, 7, 1, { "Converts up to #53#-", "selected cards", "to #5Diamonds#-", "" } },
    { TAROT_TYPE_MOON         , "The Moon",             1, 3, 8, 1, { "Converts up to #53#-", "selected cards", "to #5Clubs#-", "" } },
    { TAROT_TYPE_SUN          , "The Sun",              1, 3, 9, 1, { "Converts up to #53#-", "selected cards", "to #5Hearts#-", "" } },
    { TAROT_TYPE_JUDGEMENT    , "Judgement",            0, 0, 0, 2, { "Creates a random", "#5Joker#- card", "", "" } },
    { TAROT_TYPE_WORLD        , "The World",            1, 3, 1, 2, { "Converts up to #53#-", "selected cards", "to #5Spades#-", "" } }
};

struct SpectralType g_spectral_types[SPECTRAL_TYPE_COUNT] = {
    { SPECTRAL_TYPE_FAMILIAR   , "Familiar",     0, 0, 0, 4, { "Destroy #51#- random card", "add #53#- random Enhanced", "face cards to your hand", "" } },
    { SPECTRAL_TYPE_GRIM       , "Grim",         0, 0, 1, 4, { "Destroy #51#- random card", "add #52#- random Enhanced", "Aces to your hand", "" } },
    { SPECTRAL_TYPE_INCANTATION, "Incantation",  0, 0, 2, 4, { "Destroy #51#- random card", "add #54#- random Enhanced", "numbered cards to your hand", "" } },
    { SPECTRAL_TYPE_TALISMAN   , "Talisman",     1, 1, 3, 4, { "Add a #5Gold Seal#-", "to #51#- selected card", "in your hand", "" } },
    { SPECTRAL_TYPE_AURA       , "Aura",         1, 1, 4, 4, { "Add Foil, Holographic", "or Polychrome edition", "to #51#- selected card", "" } },
    { SPECTRAL_TYPE_WRAITH     , "Wraith",       0, 0, 5, 4, { "Creates a random", "#5Rare Joker#-", "sets money to #5$0#-", "" } },
    { SPECTRAL_TYPE_SIGIL      , "Sigil",        0, 0, 6, 4, { "Converts all cards", "in hand to a single", "random #5suit#-", "" } },
    { SPECTRAL_TYPE_OUIJA      , "Ouija",        0, 0, 7, 4, { "Converts all cards", "in hand to a single", "random #5rank#-", "#2-1#- hand size" } },
    { SPECTRAL_TYPE_ECTOPLASM  , "Ectoplasm",    0, 0, 8, 4, { "Add #5Negative#- to", "a random Joker,", "#2-1#- hand size", "" } },
    { SPECTRAL_TYPE_IMMOLATE   , "Immolate",     0, 0, 9, 4, { "Destroys #55#- random", "cards in hand,", "gain #5$20#-", "" } },
    { SPECTRAL_TYPE_ANKH       , "Ankh",         0, 0, 0, 5, { "Create a copy of a", "random #5Joker#-, destroy", "all other Jokers", "" } },
    { SPECTRAL_TYPE_DEJA_VU    , "Deja Vu",      1, 1, 1, 5, { "Add a #5Red Seal#-", "to #51#- selected card", "in your hand", "" } },
    { SPECTRAL_TYPE_HEX        , "Hex",          0, 0, 2, 5, { "Add #5Polychrome#- to", "a random Joker, destroy", "all other Jokers", "" } },
    { SPECTRAL_TYPE_TRANCE     , "Trance",       1, 1, 3, 5, { "Add a #5Blue Seal#-", "to #51#- selected card", "in your hand", "" } },
    { SPECTRAL_TYPE_MEDIUM     , "Medium",       1, 1, 4, 5, { "Add a #5Purple Seal#-", "to #51#- selected card", "in your hand", "" } },
    { SPECTRAL_TYPE_CRYPTID    , "Cryptid",      1, 1, 5, 5, { "Create #52#- copies of", "#51#- selected card", "in your hand", "" } },
    { SPECTRAL_TYPE_SOUL       , "The Soul",     0, 0, 2, 2, { "Creates a", "#5Legendary Joker#-", "(Must have room)", "" } },
    { SPECTRAL_TYPE_BLACK_HOLE , "Black Hole",   0, 0, 9, 3, { "Upgrade every", "#5poker hand#-", "by #51#- level", "" } }
};

struct BoosterPackType g_booster_types[BOOSTER_PACK_TYPE_COUNT][BOOSTER_PACK_SIZE_COUNT][BOOSTER_PACK_MAX_IMAGES] = {
    {
        {
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 6, "Standard Pack", { "Choose 1 of up to 3", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 6, "Standard Pack", { "Choose 1 of up to 3", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 2, 2, 6, "Standard Pack", { "Choose 1 of up to 3", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_NORMAL, 3, 3, 6, "Standard Pack", { "Choose 1 of up to 3", "Playing cards to", "add to your deck" }}
        },
        {
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 0, 0, 7, "Jumbo Standard Pack", { "Choose 1 of up to 5", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 1, 1, 7, "Jumbo Standard Pack", { "Choose 1 of up to 5", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 2, 0, 7, "Jumbo Standard Pack", { "Choose 1 of up to 5", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_JUMBO, 3, 1, 7, "Jumbo Standard Pack", { "Choose 1 of up to 5", "Playing cards to", "add to your deck" }}
        },
        {
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 0, 2, 7, "Mega Standard Pack", { "Choose 2 of up to 5", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 1, 3, 7, "Mega Standard Pack", { "Choose 2 of up to 5", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 2, 2, 7, "Mega Standard Pack", { "Choose 2 of up to 5", "Playing cards to", "add to your deck" }},
            {BOOSTER_PACK_TYPE_STANDARD, BOOSTER_PACK_SIZE_MEGA, 3, 3, 7, "Mega Standard Pack", { "Choose 2 of up to 5", "Playing cards to", "add to your deck" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 0, "Arcana Pack", { "Choose #51#- of up", "to #53#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 0, "Arcana Pack", { "Choose #51#- of up", "to #53#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 2, 2, 0, "Arcana Pack", { "Choose #51#- of up", "to #53#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_NORMAL, 3, 3, 0, "Arcana Pack", { "Choose #51#- of up", "to #53#- #6Tarot#- cards", "to be used immediately" }}
        },
        {
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 0, 0, 2, "Jumbo Arcana Pack", { "Choose #51#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 1, 1, 2, "Jumbo Arcana Pack", { "Choose #51#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 2, 0, 2, "Jumbo Arcana Pack", { "Choose #51#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_JUMBO, 3, 1, 2, "Jumbo Arcana Pack", { "Choose #51#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }}
        },
        {
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 0, 2, 2, "Mega Arcana Pack", { "Choose #52#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 1, 3, 2, "Mega Arcana Pack", { "Choose #52#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 2, 2, 2, "Mega Arcana Pack", { "Choose #52#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_ARCANA, BOOSTER_PACK_SIZE_MEGA, 3, 3, 2, "Mega Arcana Pack", { "Choose #52#- of up", "to #55#- #6Tarot#- cards", "to be used immediately" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 1, "Celestial Pack", { "Choose #51#- of up", "to #53#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 1, "Celestial Pack", { "Choose #51#- of up", "to #53#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 2, 2, 1, "Celestial Pack", { "Choose #51#- of up", "to #53#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_NORMAL, 3, 3, 1, "Celestial Pack", { "Choose #51#- of up", "to #53#- #7Planet#- cards", "to be used immediately" }}
        },
        {
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 0, 0, 3, "Jumbo Celestial Pack", { "Choose #51#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 1, 1, 3, "Jumbo Celestial Pack", { "Choose #51#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 2, 0, 3, "Jumbo Celestial Pack", { "Choose #51#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_JUMBO, 3, 1, 3, "Jumbo Celestial Pack", { "Choose #51#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }}
        },
        {
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 0, 2, 3, "Mega Celestial Pack", { "Choose #52#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 1, 3, 3, "Mega Celestial Pack", { "Choose #52#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 2, 2, 3, "Mega Celestial Pack", { "Choose #52#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_CELESTIAL, BOOSTER_PACK_SIZE_MEGA, 3, 3, 3, "Mega Celestial Pack", { "Choose #52#- of up", "to #55#- #7Planet#- cards", "to be used immediately" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 8, "Buffoon Pack", { "Choose #51#- of up", "to #52#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 8, "Buffoon Pack", { "Choose #51#- of up", "to #52#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 2, 0, 8, "Buffoon Pack", { "Choose #51#- of up", "to #52#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_NORMAL, 3, 1, 8, "Buffoon Pack", { "Choose #51#- of up", "to #52#- Joker cards", "" }}
        },
        {
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 0, 2, 8, "Jumbo Buffoon Pack", { "Choose #51#- of up", "to #54#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 1, 2, 8, "Jumbo Buffoon Pack", { "Choose #51#- of up", "to #54#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 2, 2, 8, "Jumbo Buffoon Pack", { "Choose #51#- of up", "to #54#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_JUMBO, 3, 2, 8, "Jumbo Buffoon Pack", { "Choose #51#- of up", "to #54#- Joker cards", "" }}
        },
        {
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 0, 3, 8, "Mega Buffoon Pack", { "Choose #52#- of up", "to #54#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 1, 3, 8, "Mega Buffoon Pack", { "Choose #52#- of up", "to #54#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 2, 3, 8, "Mega Buffoon Pack", { "Choose #52#- of up", "to #54#- Joker cards", "" }},
            {BOOSTER_PACK_TYPE_BUFFOON, BOOSTER_PACK_SIZE_MEGA, 3, 3, 8, "Mega Buffoon Pack", { "Choose #52#- of up", "to #54#- Joker cards", "" }}
        }
    },
    {
        {
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 0, 0, 4, "Spectral Pack", { "Choose #51#- of up", "to #52#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 1, 1, 4, "Spectral Pack", { "Choose #51#- of up", "to #52#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 2, 0, 4, "Spectral Pack", { "Choose #51#- of up", "to #52#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_NORMAL, 3, 1, 4, "Spectral Pack", { "Choose #51#- of up", "to #52#- #3Spectral#- cards", "to be used immediately" }}
        },
        {
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 0, 2, 4, "Jumbo Spectral Pack", { "Choose #51#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 1, 2, 4, "Jumbo Spectral Pack", { "Choose #51#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 2, 2, 4, "Jumbo Spectral Pack", { "Choose #51#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_JUMBO, 3, 2, 4, "Jumbo Spectral Pack", { "Choose #51#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }}
        },
        {
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 0, 3, 4, "Mega Spectral Pack", { "Choose #52#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 1, 3, 4, "Mega Spectral Pack", { "Choose #52#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 2, 3, 4, "Mega Spectral Pack", { "Choose #52#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }},
            {BOOSTER_PACK_TYPE_SPECTRAL, BOOSTER_PACK_SIZE_MEGA, 3, 3, 4, "Mega Spectral Pack", { "Choose #52#- of up", "to #54#- #3Spectral#- cards", "to be used immediately" }}
        }
    }
};

double g_booster_packs_weights[BOOSTER_PACK_TYPE_COUNT][BOOSTER_PACK_SIZE_COUNT] = {
    // BOOSTER_PACK_SIZE_NORMAL, BOOSTER_PACK_SIZE_JUMBO, BOOSTER_PACK_SIZE_MEGA
    {4, 2, 0.5},        // BOOSTER_PACK_TYPE_STANDARD
    {4, 2, 0.5},        // BOOSTER_PACK_TYPE_ARCANA
    {4, 2, 0.5},        // BOOSTER_PACK_TYPE_CELESTIAL
    {1.2, 0.6, 0.15},   // BOOSTER_PACK_TYPE_BUFFOON
    {0.6, 0.3, 0.07}    // BOOSTER_PACK_TYPE_SPECTRAL
};

double g_booster_packs_weights_total = 0.0;

const char *g_enhancement_names[CARD_ENHANCEMENT_COUNT] = {
    "None",
    "Bonus Card",
    "Mult Card",
    "Wild Card",
    "Glass Card",
    "Steel Card",
    "Stone Card",
    "Gold Card",
    "Lucky Card"
};

const char *g_enhancement_hint[CARD_ENHANCEMENT_COUNT] = {
    "",
    "#d#1Bonus Card#-",
    "#d#1Mult Card#-",
    "#d#1Wild Card#-",
    "#d#1Glass Card#-",
    "#d#1Steel Card#-",
    "#d#1Stone Card#-",
    "#d#1Gold Card#-",
    "#d#1Lucky Card#-"
};

const char *g_edition_names[CARD_EDITION_COUNT] = {
    "Standard",
    "Foil",
    "Holographic",
    "Polychrome",
    "Negative"
};

const char *g_edition_hint[CARD_EDITION_COUNT] = {
    "",
    "#d#1Foil#- (#3+50#- Chips)",
    "#d#1Holographic#- (#2+10#- Mult)",
    "#d#1Polychrome#- (#1#cx1.5#- Mult)",
    "#d#1Negative#-"
};

const char *g_rarity_hint[JOKER_RARITY_COUNT] = {
    "#e#1Common#-",
    "#f#1Uncommon#-",
    "#g#1Rare#-",
    "#d#1Legendary#-"
};

const char *g_short_rank_name[CARD_RANK_COUNT] = {
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "J",
    "Q",
    "K",
    "A"
};

int game_stake()
{
    return CLAMP(g_game_state.stake, 1, STAKE_COUNT);
}

bool game_joker_is_off(const struct Joker *joker)
{
    return joker->disabled || ((joker->stickers & STICKER_PERISHABLE) && joker->perish_left == 0);
}

static bool game_eternal_compat(int type)
{
    switch (type)
    {
        case JOKER_TYPE_GROS_MICHEL:
        case JOKER_TYPE_CAVENDISH:
        case JOKER_TYPE_ICE_CREAM:
        case JOKER_TYPE_POPCORN:
        case JOKER_TYPE_RAMEN:
        case JOKER_TYPE_TURTLE_BEAN:
        case JOKER_TYPE_SELTZER:
        case JOKER_TYPE_DIET_COLA:
        case JOKER_TYPE_MR_BONES:
        case JOKER_TYPE_INVISIBLE_JOKER:
        case JOKER_TYPE_LUCHADOR:
            return false;
        default:
            return true;
    }
}

static bool game_perishable_compat(int type)
{
    switch (type)
    {
        case JOKER_TYPE_CEREMONIAL_DAGGER:
        case JOKER_TYPE_RIDE_THE_BUS:
        case JOKER_TYPE_RUNNER:
        case JOKER_TYPE_CONSTELLATION:
        case JOKER_TYPE_GREEN_JOKER:
        case JOKER_TYPE_RED_CARD:
        case JOKER_TYPE_MADNESS:
        case JOKER_TYPE_SQUARE_JOKER:
        case JOKER_TYPE_VAMPIRE:
        case JOKER_TYPE_HOLOGRAM:
        case JOKER_TYPE_ROCKET:
        case JOKER_TYPE_OBELISK:
        case JOKER_TYPE_LUCKY_CAT:
        case JOKER_TYPE_FLASH_CARD:
        case JOKER_TYPE_SPARE_TROUSERS:
        case JOKER_TYPE_CASTLE:
        case JOKER_TYPE_GLASS_JOKER:
        case JOKER_TYPE_WEE_JOKER:
            return false;
        default:
            return true;
    }
}

void game_stake_roll_stickers(struct Joker *joker)
{
    joker->stickers = 0;
    joker->perish_left = 0;
    if (game_challenge_all_eternal() && game_eternal_compat(joker->type)) joker->stickers |= STICKER_ETERNAL;
    int stake = game_stake();
    if (stake < 4) return;

    int poll = game_util_rand(1, 100);
    if (poll > 70)
    {
        if (game_eternal_compat(joker->type)) joker->stickers |= STICKER_ETERNAL;
    }
    else if (stake >= 7 && poll > 40 && !(joker->stickers & STICKER_ETERNAL) && game_perishable_compat(joker->type))
    {
        joker->stickers |= STICKER_PERISHABLE;
        joker->perish_left = PERISHABLE_ROUNDS;
    }
    if (stake >= 8 && game_util_rand(1, 100) > 70)
    {
        joker->stickers |= STICKER_RENTAL;
        joker->value = 2;
    }
}

void game_end_round_stickers()
{
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        struct Joker *joker = &g_game_state.jokers.jokers[i];
        bool pop = false;
        if (joker->stickers & STICKER_RENTAL)
        {
            g_game_state.wealth -= RENTAL_COST;
            pop = true;
        }
        if ((joker->stickers & STICKER_PERISHABLE) && joker->perish_left > 0)
        {
            joker->perish_left--;
            pop = true;
        }
        if (pop) event_add_pop_joker(i, VARIABLE_TIME(30));
    }
}

int game_blind_reward(int blind)
{
    if (game_challenge_blind_reward_blocked(blind)) return 0;
    if (blind == GAME_BLIND_SMALL) return game_stake() >= 2 ? 0 : 3;
    if (blind == GAME_BLIND_LARGE) return 4;
    if (blind == GAME_BLIND_BOSS)
    {
        return (g_game_state.boss_blind_type >= 0 && g_game_state.boss_blind_type < BOSS_BLIND_COUNT) ?
            g_boss_blind_types[g_game_state.boss_blind_type].reward : 5;
    }
    return 0;
}

double game_get_ante_base_score()
{
    static const double ante_score[3][39] = {
        {
            100, 300, 800, 2000, 5000, 11000, 20000, 35000, 50000, 110000,
            560000, 7200000, 300000000, 47000000000.0, 2.9e13, 7.7e16,
            8.6e20, 4.2e25, 9.2e30, 9.2e36, 4.3e43, 9.7e50, 1.0e59,
            5.8e67, 1.6e77, 2.4e87, 1.9e98, 8.4e109, 2.0e122,
            2.7e135, 2.1e149, 9.9e163, 2.7e179, 4.4e195, 4.4e212,
            2.8e230, 1.1e249, 2.7e268, 4.5e288
        },
        {
            100, 300, 900, 2600, 8000, 20000, 36000, 60000, 100000, 230000,
            1100000, 14000000, 600000000, 94000000000.0, 5.8e13, 1.5e17,
            1.7e21, 8.4e25, 1.8e31, 1.8e37, 8.6e43, 1.9e51, 2.1e59,
            1.1e68, 3.3e77, 4.9e87, 3.9e98, 1.6e110, 4.0e122,
            5.5e135, 4.3e149, 1.9e164, 5.4e179, 8.9e195, 8.9e212,
            5.6e230, 2.2e249, 5.5e268, 9.0e288
        },
        {
            100, 300, 1000, 3200, 9000, 25000, 60000, 110000, 200000, 460000,
            2200000, 29000000, 1200000000, 1.8e11, 1.1e14, 3.0e17,
            3.4e21, 1.6e26, 3.7e31, 3.7e37, 1.7e44, 3.8e51, 4.2e59,
            2.3e68, 6.6e77, 9.8e87, 7.8e98, 3.3e110, 8.1e122,
            1.1e136, 8.6e149, 3.9e164, 1.0e180, 1.7e196, 1.7e213,
            1.1e231, 4.4e249, 1.1e269, 1.8e289
        }
    };

    int stake_scaling = game_stake() >= 6 ? 2 : (game_stake() >= 3 ? 1 : 0);
    int scaling = CLAMP(MAX(g_game_state.ante_score_scaling, stake_scaling), 0, 2);
    int ante = CLAMP(g_game_state.ante, 0, 38);
    if (g_game_state.ante > 38) return DBL_MAX;
    return ante_score[scaling][ante];
}

void game_select_new_boss_blind()
{
    int candidates[BOSS_BLIND_COUNT];
    int candidate_count = 0;
    bool showdown = g_game_state.ante > 0 && g_game_state.ante % 8 == 0;

    for (int i = 0; i < BOSS_BLIND_COUNT; i++)
    {
        struct BossBlindType *boss = &g_boss_blind_types[i];
        if (boss->showdown != showdown) continue;
        if (g_game_state.ante < boss->min_ante) continue;
        if (game_challenge_bans_boss(i)) continue;
        candidates[candidate_count++] = i;
    }

    if (candidate_count == 0)
    {
        for (int i = 0; i < BOSS_BLIND_COUNT; i++)
        {
            if (g_boss_blind_types[i].showdown == showdown && !game_challenge_bans_boss(i))
            {
                candidates[candidate_count++] = i;
            }
        }
    }

    g_game_state.boss_blind_type = candidate_count > 0 ? candidates[game_util_rand(0, candidate_count - 1)] : BOSS_BLIND_HOOK;
}

static int game_get_next_blind_tag()
{
    int candidates[BLIND_TAG_COUNT];
    int candidate_count = 0;
    for (int i = 0; i < BLIND_TAG_COUNT; i++)
    {
        if (g_game_state.ante < g_blind_tag_types[i].min_ante) continue;
        if (game_challenge_bans_tag(i)) continue;
        candidates[candidate_count++] = i;
    }
    return candidate_count > 0 ? candidates[game_util_rand(0, candidate_count - 1)] : 0;
}

static void game_select_new_blind_tags()
{
    g_game_state.blind_tags[GAME_BLIND_SMALL] = game_get_next_blind_tag();
    g_game_state.blind_tags[GAME_BLIND_LARGE] = game_get_next_blind_tag();
    g_game_state.blind_tags[GAME_BLIND_BOSS] = -1;
}

void game_init_joker(struct Joker *joker)
{
    joker->param1 = 0;
    joker->param2 = 0;
    joker->repeat = 0;
    joker->value = g_joker_types[joker->type].value;
    joker->disabled = false;
    joker->face_down = false;
    joker->stickers = (game_challenge_all_eternal() && game_eternal_compat(joker->type)) ? STICKER_ETERNAL : 0;
    joker->perish_left = 0;
    game_init_draw_object(&(joker->draw));
    switch(joker->type)
    {
        case JOKER_TYPE_LOYALTY_CARD:
            joker->param1 = 5;
            break;
        case JOKER_TYPE_POPCORN:
            joker->param1 = 5;
            break;
        case JOKER_TYPE_ANCIENT_JOKER:
            joker->param1 = game_util_rand(0, 3);
            break;
        case JOKER_TYPE_TO_DO_LIST:
            joker->param1 = game_util_get_random_poker_hand();
            break;
        case JOKER_TYPE_ICE_CREAM:
            joker->param1 = 20;
            break;
        case JOKER_TYPE_LUCKY_CAT:
            joker->param1 = 100;
            break;
        case JOKER_TYPE_ROCKET:
            joker->param1 = 1;
            break;
        case JOKER_TYPE_SELTZER:
            joker->param1 = 10;
            break;
        case JOKER_TYPE_TURTLE_BEAN:
            joker->param1 = 5;
            break;
        case JOKER_TYPE_CONSTELLATION:
        case JOKER_TYPE_HOLOGRAM:
        case JOKER_TYPE_OBELISK:
        case JOKER_TYPE_MADNESS:
        case JOKER_TYPE_VAMPIRE:
        case JOKER_TYPE_GLASS_JOKER:
        case JOKER_TYPE_CAMPFIRE:
        case JOKER_TYPE_HIT_THE_ROAD:
        case JOKER_TYPE_CANIO:
            joker->param1 = 100;
            break;
        case JOKER_TYPE_YORICK:
            joker->param1 = 100;
            joker->param2 = 23;
            break;
        case JOKER_TYPE_RAMEN:
            joker->param1 = 200;
            break;
        case JOKER_TYPE_MAIL_IN_REBATE:
            joker->param1 = game_util_rand(0, CARD_RANK_ACE);
            break;
        case JOKER_TYPE_CASTLE:
            joker->param2 = game_util_rand(0, 3);
            break;
        case JOKER_TYPE_THE_IDOL:
            joker->param1 = game_util_rand(0, CARD_RANK_ACE);
            joker->param2 = game_util_rand(0, 3);
            break;
        case JOKER_TYPE_GREEN_JOKER:
            joker->param1 = 0;
            break;
        default:
            break;
    }
}

static int s_bonus_rarity[MAX_ITEM_TYPES];
static int s_bonus_pack[MAX_BOOSTERS][2];
static bool s_coupon;

static bool game_tag_take(int tag)
{
    for (int i = 0; i < g_game_state.active_tag_count; i++)
    {
        if (g_game_state.active_tags[i] != tag) continue;
        for (int j = i + 1; j < g_game_state.active_tag_count; j++) g_game_state.active_tags[j - 1] = g_game_state.active_tags[j];
        g_game_state.active_tag_count--;
        return true;
    }
    return false;
}

static void game_tag_remove_at(int index)
{
    for (int j = index + 1; j < g_game_state.active_tag_count; j++) g_game_state.active_tags[j - 1] = g_game_state.active_tags[j];
    g_game_state.active_tag_count--;
}

static int game_tag_take_edition()
{
    for (int i = 0; i < g_game_state.active_tag_count; i++)
    {
        int edition = -1;
        switch (g_game_state.active_tags[i])
        {
            case TAG_NEGATIVE: edition = CARD_EDITION_NEGATIVE; break;
            case TAG_FOIL: edition = CARD_EDITION_FOIL; break;
            case TAG_HOLOGRAPHIC: edition = CARD_EDITION_HOLOGRAPHIC; break;
            case TAG_POLYCHROME: edition = CARD_EDITION_POLYCHROME; break;
        }
        if (edition < 0) continue;
        game_tag_remove_at(i);
        return edition;
    }
    return -1;
}

int game_tags_take_investment()
{
    int n = 0;
    while (game_tag_take(TAG_INVESTMENT)) n++;
    return n;
}

static void game_tag_orbital()
{
    int hands[GAME_POKER_HAND_COUNT], n = 0;
    for (int h = GAME_POKER_HAND_HIGH_CARD; h < GAME_POKER_HAND_COUNT; h++)
    {
        if (h == GAME_POKER_HAND_FIVE_OF_A_KIND && !g_game_state.five_of_a_kind_enabled) continue;
        if (h == GAME_POKER_HAND_FLUSH_HOUSE && !g_game_state.flush_house_enabled) continue;
        if (h == GAME_POKER_HAND_FLUSH_FIVE && !g_game_state.flush_five_enabled) continue;
        hands[n++] = h;
    }
    int hand = hands[game_util_rand(0, n - 1)];
    for (int i = 0; i < PLANET_TYPE_COUNT; i++)
    {
        if (g_planet_types[i].poker_hand != hand) continue;
        g_game_state.poker_hand_base_chips[hand] += g_planet_types[i].chips * 3;
        g_game_state.poker_hand_base_mult[hand] += g_planet_types[i].mult * 3;
        break;
    }
    g_game_state.poker_hand_level[hand] += 3;
}

static void game_tag_top_up()
{
    for (int k = 0; k < 2 && game_util_is_joker_slot_available(); k++)
    {
        int excluded[200], excluded_count = 0;
        for (int j = 0; j < g_game_state.jokers.joker_count; j++) excluded[excluded_count++] = g_game_state.jokers.jokers[j].type;

        struct Joker joker;
        memset(&joker, 0, sizeof(joker));
        joker.type = game_util_get_new_joker_type(excluded, excluded_count, true);
        game_init_joker(&joker);
        game_stake_roll_stickers(&joker);
        joker.edition = CARD_EDITION_BASE;
        game_add_joker(&joker);
        profile_discover_joker(joker.type);
    }
    game_set_joker_position();
}

static void game_tag_apply_now(int tag)
{
    switch (tag)
    {
        case TAG_SPEED:
            g_game_state.wealth += g_game_state.skipped_blinds * 5;
            break;
        case TAG_ECONOMY:
            g_game_state.wealth += CLAMP(g_game_state.wealth, 0, 40);
            break;
        case TAG_BOSS:
            game_select_new_boss_blind();
            break;
        case TAG_HANDY:
            for (int i = GAME_POKER_HAND_HIGH_CARD; i < GAME_POKER_HAND_COUNT; i++) g_game_state.wealth += g_game_state.stats.poker_hands_played[i];
            break;
        case TAG_GARBAGE:
            g_game_state.wealth += g_game_state.unused_discards;
            break;
        case TAG_ORBITAL:
            game_tag_orbital();
            break;
        case TAG_TOP_UP:
            game_tag_top_up();
            break;
        default:
            if (g_game_state.active_tag_count < MAX_ACTIVE_TAGS) g_game_state.active_tags[g_game_state.active_tag_count++] = tag;
            break;
    }
}

static void game_apply_skip_tag(int tag_type)
{
    if (tag_type < 0 || tag_type >= BLIND_TAG_COUNT) return;

    g_game_state.skipped_blinds++;
    game_tag_apply_now(tag_type);
    if (tag_type != TAG_DOUBLE && game_tag_take(TAG_DOUBLE)) game_tag_apply_now(tag_type);
}

static void game_tags_enter_shop()
{
    struct GameState *gs = &g_game_state;
    gs->shop_tags.bonus_items = 0;
    gs->shop_tags.bonus_boosters = 0;
    gs->shop_tags.d6 = false;
    gs->tag_hand_bonus = 0;
    gs->extra_vouchers = 0;
    s_coupon = false;

    int i = 0;
    while (i < gs->active_tag_count)
    {
        int tag = gs->active_tags[i];
        int pack_type = -1, pack_size = BOOSTER_PACK_SIZE_MEGA;
        bool used = true;
        switch (tag)
        {
            case TAG_UNCOMMON:
            case TAG_RARE:
                if (gs->shop.total_items + gs->shop_tags.bonus_items < MAX_ITEM_TYPES && gs->shop_tags.bonus_items < 2)
                {
                    s_bonus_rarity[gs->shop_tags.bonus_items++] = tag == TAG_RARE ? JOKER_RARITY_RARE : JOKER_RARITY_UNCOMMON;
                }
                else used = false;
                break;
            case TAG_VOUCHER: gs->extra_vouchers++; break;
            case TAG_COUPON: s_coupon = true; break;
            case TAG_D6: gs->shop_tags.d6 = true; break;
            case TAG_STANDARD: pack_type = BOOSTER_PACK_TYPE_STANDARD; break;
            case TAG_CHARM: pack_type = BOOSTER_PACK_TYPE_ARCANA; break;
            case TAG_METEOR: pack_type = BOOSTER_PACK_TYPE_CELESTIAL; break;
            case TAG_BUFFOON: pack_type = BOOSTER_PACK_TYPE_BUFFOON; break;
            case TAG_ETHEREAL: pack_type = BOOSTER_PACK_TYPE_SPECTRAL; pack_size = BOOSTER_PACK_SIZE_NORMAL; break;
            default: used = false; break;
        }
        if (pack_type >= 0)
        {
            if (gs->shop_tags.bonus_boosters < 3 && gs->shop.total_boosters + gs->shop_tags.bonus_boosters < MAX_BOOSTERS)
            {
                s_bonus_pack[gs->shop_tags.bonus_boosters][0] = pack_type;
                s_bonus_pack[gs->shop_tags.bonus_boosters][1] = pack_size;
                gs->shop_tags.bonus_boosters++;
            }
            else used = false;
        }
        if (used) game_tag_remove_at(i);
        else i++;
    }
}

double game_get_current_blind_score()
{
    return game_get_blind_score(g_game_state.blind);
}

double game_get_blind_score(int blind)
{
    double score = game_get_ante_base_score();
    if (g_game_state.deck_type == DECK_TYPE_PLASMA) score *= 2.0;

    if (blind == GAME_BLIND_BOSS &&
        g_game_state.boss_blind_type >= 0 &&
        g_game_state.boss_blind_type < BOSS_BLIND_COUNT)
    {
        return score * g_boss_blind_types[g_game_state.boss_blind_type].score_mult;
    }

    return score * (1.0 + (double)blind * 0.5);
}

void game_set_card_name(struct Card *card, char *name)
{
    char rank[10];

    if (card->enhancement == CARD_ENHANCEMENT_STONE)
    {
        strcpy(name, "Stone Card");
        return;
    }

    switch (card->rank)
    {
        case CARD_RANK_JACK:
            strcpy(rank, "Jack");
            break;
        case CARD_RANK_QUEEN:
            strcpy(rank, "Queen");
            break;
        case CARD_RANK_KING:
            strcpy(rank, "King");
            break;
        case CARD_RANK_ACE:
            strcpy(rank, "Ace");
            break;
        default:
            sprintf(rank, "%d", card->rank + 2);
    }

    char suit[10];

    switch (card->suit)
    {
        case CARD_SUIT_HEARTS:
            strcpy(suit, "Hearts");
            break;
        case CARD_SUIT_DIAMONDS:
            strcpy(suit, "Diamonds");
            break;
        case CARD_SUIT_CLUBS:
            strcpy(suit, "Clubs");
            break;
        case CARD_SUIT_SPADES:
            strcpy(suit, "Spades");
            break;
    }

    sprintf(name, T("%s of %s"), T(rank), T(suit));
}

int game_poker_hand_sort_by_rank(const void *a, const void *b)
{
    struct CardIndex card_a = *((struct CardIndex *)a);
    struct CardIndex card_b = *((struct CardIndex *)b);

    if (card_a.card == NULL) return 1;
    if (card_b.card == NULL) return -1;

    int rank_a = card_a.card->enhancement == CARD_ENHANCEMENT_STONE ? -1 : card_a.card->rank;
    int rank_b = card_b.card->enhancement == CARD_ENHANCEMENT_STONE ? -1 : card_b.card->rank;

    return rank_a - rank_b;
}

// Get selected cards poker hand
//
// cards -> Array of card pointers to get the poker hand from
// card_count -> Length of the array of card pointers
// scoring_cards -> Array of indexes, used as an output
// scoring_cards_count -> Length of the array of indexes, used as an output

int game_get_selected_poker_hand(struct Card *cards[], int card_count, int scoring_cards[], int *scoring_cards_count)
{
    int i;
    bool skip = false;

    struct CardIndex selected_cards[5];
    int current_select_card = 0;

    // get selected cards
    for(i = 0; i < card_count; i++)
    {
        selected_cards[current_select_card].card = cards[i];
        selected_cards[current_select_card++].index = i;
    }
    for(i = card_count; i < 5; i++)
    {
        selected_cards[current_select_card].card = NULL;
        selected_cards[current_select_card++].index = -1;
    }

    // sort selected cards by rank
    qsort((void*)selected_cards, 5, sizeof(struct CardIndex), game_poker_hand_sort_by_rank);

    // Set by default the scoring cards to all cards if card_count is 5
    if (card_count == 5)
    {
        for (int i = 0; i < 5; i++)
        {
            scoring_cards[i] = i;
        }
        *scoring_cards_count = 5;
    }

    // Check for flush five
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!game_util_are_cards_same_suit(cards, 5)) skip = true;
        if (!skip) return GAME_POKER_HAND_FLUSH_FIVE;
    }

    // Check for five of a kind
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!skip) return GAME_POKER_HAND_FIVE_OF_A_KIND;
    }

    // Check for flush five
    // XXYYY or XXXYY
    if (card_count == 5)
    {
        if (((game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
              game_util_are_2_cards_same_rank(selected_cards[2].card, selected_cards[3].card) &&
              game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card)) ||
            (game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
             game_util_are_2_cards_same_rank(selected_cards[1].card, selected_cards[2].card) &&
             game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card))) &&
            game_util_are_cards_same_suit(cards, 5))
        {
            return GAME_POKER_HAND_FLUSH_FIVE;
        }
    }

    // Check for straight flush
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_cards_rank_consecutive(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!skip && game_util_are_cards_same_suit(cards, 5)) return GAME_POKER_HAND_STRAIGHT_FLUSH;
    }

    if (game_util_has_joker_type(JOKER_TYPE_FOUR_FINGERS) || game_util_has_joker_type(JOKER_TYPE_SHORTCUT))
    {
        int fidx[5], fn, sidx[5], sn;
        if (game_util_find_flush(cards, card_count, fidx, &fn))
        {
            struct Card *group[5];
            for (int k = 0; k < fn; k++) group[k] = cards[fidx[k]];
            if (game_util_find_straight(group, fn, sidx, &sn))
            {
                for (int k = 0; k < sn; k++) scoring_cards[k] = fidx[sidx[k]];
                *scoring_cards_count = sn;
                return GAME_POKER_HAND_STRAIGHT_FLUSH;
            }
        }
    }

    // Check for four of a kind
    if (card_count >= 4)
    {
        int same_rank_count = 0;
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                if (same_rank_count == 0) same_rank_count = 2; else same_rank_count++;

                if (same_rank_count == 4)
                {
                    scoring_cards[0] = selected_cards[i-3].index;
                    scoring_cards[1] = selected_cards[i-2].index;
                    scoring_cards[2] = selected_cards[i-1].index;
                    scoring_cards[3] = selected_cards[i].index;
                    *scoring_cards_count = 4;

                    if (selected_cards[0].card->enhancement == CARD_ENHANCEMENT_STONE)
                    {
                        scoring_cards[4] = selected_cards[0].index;
                        *scoring_cards_count = 5;
                    }

                    return GAME_POKER_HAND_FOUR_OF_A_KIND;
                }
            }
            else
            {
                same_rank_count = 0;
            }
        }
    }

    // Check for flush
    if (card_count == 5)
    {
        if (game_util_are_cards_same_suit(cards, 5))
        {
            return GAME_POKER_HAND_FLUSH;
        }
    }

    if (game_util_has_joker_type(JOKER_TYPE_FOUR_FINGERS))
    {
        int fidx[5], fn;
        if (game_util_find_flush(cards, card_count, fidx, &fn))
        {
            for (int k = 0; k < fn; k++) scoring_cards[k] = fidx[k];
            *scoring_cards_count = fn;
            return GAME_POKER_HAND_FLUSH;
        }
    }

    // Check for full house
    // XXYYY or XXXYY
    if (card_count == 5)
    {
        if ((game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
        game_util_are_2_cards_same_rank(selected_cards[2].card, selected_cards[3].card) &&
        game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card)) ||
      (game_util_are_2_cards_same_rank(selected_cards[0].card, selected_cards[1].card) &&
       game_util_are_2_cards_same_rank(selected_cards[1].card, selected_cards[2].card) &&
       game_util_are_2_cards_same_rank(selected_cards[3].card, selected_cards[4].card)))
        {
            return GAME_POKER_HAND_FULL_HOUSE;
        }
    }

    // Check for straight
    if (card_count == 5)
    {
        skip = false;
        for(i = 1; i < 5; i++)
        {
            if (!game_util_are_cards_rank_consecutive(selected_cards[i].card, selected_cards[i-1].card))
            {
                skip = true;
                break;
            }
        }
        if (!skip) return GAME_POKER_HAND_STRAIGHT;
    }

    if (game_util_has_joker_type(JOKER_TYPE_FOUR_FINGERS) || game_util_has_joker_type(JOKER_TYPE_SHORTCUT))
    {
        int sidx[5], sn;
        if (game_util_find_straight(cards, card_count, sidx, &sn))
        {
            for (int k = 0; k < sn; k++) scoring_cards[k] = sidx[k];
            *scoring_cards_count = sn;
            return GAME_POKER_HAND_STRAIGHT;
        }
    }

    // Check for three of a kind
    if (card_count >= 3)
    {
        int same_rank_count = 0;
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                if (same_rank_count == 0) same_rank_count = 2; else same_rank_count++;

                if (same_rank_count == 3)
                {
                    scoring_cards[0] = selected_cards[i-2].index;
                    scoring_cards[1] = selected_cards[i-1].index;
                    scoring_cards[2] = selected_cards[i].index;
                    *scoring_cards_count = 3;

                    for(int j = 0; j < card_count - 3; j++)
                    {
                        if (selected_cards[j].card->enhancement == CARD_ENHANCEMENT_STONE)
                        {
                            scoring_cards[*scoring_cards_count] = selected_cards[j].index;
                            *scoring_cards_count = *scoring_cards_count + 1;
                        }
                    }

                    return GAME_POKER_HAND_THREE_OF_A_KIND;
                }
            }
            else
            {
                same_rank_count = 0;
            }
        }
    }

    // Check for two pairs
    if (card_count >= 4)
    {
        int same_rank_count = 0;
        int pair_count = 0;
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                if (same_rank_count == 0) same_rank_count = 2; else same_rank_count++;

                if (same_rank_count == 2 && pair_count == 1)
                {
                    scoring_cards[2] = selected_cards[i-1].index;
                    scoring_cards[3] = selected_cards[i].index;
                    *scoring_cards_count = 4;

                    if (selected_cards[0].card->enhancement == CARD_ENHANCEMENT_STONE)
                    {
                        scoring_cards[4] = selected_cards[0].index;
                        *scoring_cards_count = 5;
                    }

                    return GAME_POKER_HAND_TWO_PAIR;
                }
            }
            else
            {
                if (same_rank_count == 2)
                {
                    if (pair_count == 0)
                    {
                        scoring_cards[0] = selected_cards[i-2].index;
                        scoring_cards[1] = selected_cards[i-1].index;
                    }
                    pair_count++;
                }
                same_rank_count = 0;
            }
        }
    }

    // Check for pair
    if (card_count >= 2)
    {
        for(i = 1; i < card_count; i++)
        {
            if (game_util_are_2_cards_same_rank(selected_cards[i].card, selected_cards[i-1].card))
            {
                scoring_cards[0] = selected_cards[i-1].index;
                scoring_cards[1] = selected_cards[i].index;
                *scoring_cards_count = 2;

                for(int j = 0; j < card_count - 2; j++)
                {
                    if (selected_cards[j].card->enhancement == CARD_ENHANCEMENT_STONE)
                    {
                        scoring_cards[*scoring_cards_count] = selected_cards[j].index;
                        *scoring_cards_count = *scoring_cards_count + 1;
                    }
                }

                return GAME_POKER_HAND_PAIR;
            }
        }
    }

    // Check high card
    if (card_count > 0)
    {
        scoring_cards[0] = selected_cards[card_count-1].index;
        *scoring_cards_count = 1;

        for(int j = 0; j < card_count - 1; j++)
        {
            if (selected_cards[j].card->enhancement == CARD_ENHANCEMENT_STONE)
            {
                scoring_cards[*scoring_cards_count] = selected_cards[j].index;
                *scoring_cards_count = *scoring_cards_count + 1;
            }
        }

        return GAME_POKER_HAND_HIGH_CARD;
    }

    return GAME_POKER_HAND_NONE;
}

void game_discard_card(int i)
{
    for(int j = i+1; j < g_game_state.hand.card_count; j++)
    {
        g_game_state.hand.cards[j - 1] = g_game_state.hand.cards[j];
    }

    g_game_state.hand.card_count--;
}

void game_set_card_hand_positions()
{
    // set cards positions in hand
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        g_game_state.hand.cards[i]->draw.initial_x = g_game_state.hand.cards[i]->draw.final_x = g_game_state.hand.cards[i]->draw.x = DRAW_HAND_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_HAND_WIDTH / ((float)g_game_state.hand.card_count + 1.0f);
        g_game_state.hand.cards[i]->draw.initial_y = g_game_state.hand.cards[i]->draw.final_y = g_game_state.hand.cards[i]->draw.y = g_game_state.hand.cards[i]->selected ? game_get_hand_y() - 10.0f : game_get_hand_y();
    }
}

bool game_buy_booster()
{
    struct BoosterPack *booster = &(g_game_state.shop.boosters[g_game_state.highlighted_item].booster);
    if (!game_util_can_buy(game_util_get_booster_price(booster))) return false;
    automated_event_push(AUTOMATED_EVENT_OPEN_BOOSTER, 0);
    return true;
}

float g_hand_y = DRAW_HAND_Y;

void game_set_hand_y(float y)
{
    g_hand_y = y;
}

float game_get_hand_y()
{
    return g_hand_y;
}

void game_set_initial_position(struct DrawObject *draw)
{
    draw->initial_x = draw->x;
    draw->initial_y = draw->y;
}

void game_set_card_hand_initial_positions()
{
    // set cards positions in hand
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        g_game_state.hand.cards[i]->draw.initial_x = g_game_state.hand.cards[i]->draw.x;
        g_game_state.hand.cards[i]->draw.initial_y = g_game_state.hand.cards[i]->draw.y;
    }
}

void game_set_card_hand_final_positions()
{
    // set cards positions in hand
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        g_game_state.hand.cards[i]->draw.final_x = DRAW_HAND_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_HAND_WIDTH / ((float)g_game_state.hand.card_count + 1.0f);
        g_game_state.hand.cards[i]->draw.final_y = g_game_state.hand.cards[i]->selected ? game_get_hand_y() - 10.0f : game_get_hand_y();
    }
}

void game_draw_card_into_hand()
{
    struct Card *card = g_game_state.current_deck.cards[g_game_state.current_deck.card_count - 1];
    card->selected = false;
    card->face_down = false;

    if (game_util_is_boss_blind_active(BOSS_BLIND_HOUSE) &&
        g_game_state.hands_played_in_round == 0)
    {
        card->face_down = true;
    }
    if (game_util_is_boss_blind_active(BOSS_BLIND_FISH) &&
        g_game_state.hands_played_in_round > 0)
    {
        card->face_down = true;
    }
    if (game_util_is_boss_blind_active(BOSS_BLIND_WHEEL) &&
        game_util_chance_occurs(1, 7))
    {
        card->face_down = true;
    }
    if (game_util_is_boss_blind_active(BOSS_BLIND_MARK) &&
        game_util_is_card_face(card))
    {
        card->face_down = true;
    }
    if (game_challenge() && game_challenge()->flipped_cards && game_util_chance_occurs(1, game_challenge()->flipped_cards))
    {
        card->face_down = true;
    }

    g_game_state.hand.cards[g_game_state.hand.card_count] = card;
    g_game_state.hand.cards[g_game_state.hand.card_count]->draw.x = g_game_state.hand.cards[g_game_state.hand.card_count]->draw.initial_x = 400;
    g_game_state.hand.cards[g_game_state.hand.card_count]->draw.y = g_game_state.hand.cards[g_game_state.hand.card_count]->draw.initial_y = 200;
    g_game_state.hand.card_count++;
    g_game_state.current_deck.card_count--;

    // game_set_card_hand_positions();
}

void game_ingame_discard_played_hand()
{
    g_game_state.played_hand.card_count = 0;
}

bool game_shop_buy_highlighted_item(bool use_item)
{
    if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_CARD)
    {
        if (use_item) return false;

        struct Card *card = &(g_game_state.shop.items[g_game_state.highlighted_item].info.card);
        int price = game_util_get_card_buy_price(card);
        if (!game_util_can_buy(price)) return false;

        g_game_state.wealth -= price;
        game_challenge_purchased();
        audio_play_sfx(AUDIO_SFX_COIN);
        automated_event_set(AUTOMATED_EVENT_BUY_SHOP_CARD, 0);
        return true;
    }

    if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_JOKER)
    {
        if (g_game_state.shop.items[g_game_state.highlighted_item].info.joker.edition != CARD_EDITION_NEGATIVE && !game_util_is_joker_slot_available()) return false;

        struct Joker *joker = &(g_game_state.shop.items[g_game_state.highlighted_item].info.joker);

        if (!game_util_can_buy(game_util_get_joker_buy_price(joker))) return false;

        g_game_state.wealth -= game_util_get_joker_buy_price(joker);
        game_challenge_purchased();
        audio_play_sfx(AUDIO_SFX_COIN);

        if (!use_item) automated_event_set(AUTOMATED_EVENT_BUY_JOKER, 0);

        return true;
    }
    else if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_PLANET)
    {
        if (!use_item && !game_util_is_consumable_slot_available()) return false;

        struct Planet *planet = &(g_game_state.shop.items[g_game_state.highlighted_item].info.planet);

        if (!game_util_can_buy(game_util_get_planet_buy_price(planet))) return false;

        g_game_state.wealth -= game_util_get_planet_buy_price(planet);
        game_challenge_purchased();
        audio_play_sfx(use_item ? AUDIO_SFX_TAROT : AUDIO_SFX_COIN);

        if (!use_item) automated_event_set(AUTOMATED_EVENT_BUY_CONSUMABLE, 0);
        if (use_item) automated_event_set(AUTOMATED_EVENT_USE_PLANET, 0);

        return true;
    }
    else if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_TAROT)
    {
        if (!use_item && !game_util_is_consumable_slot_available()) return false;

        struct Tarot *tarot = &(g_game_state.shop.items[g_game_state.highlighted_item].info.tarot);

        if (!use_item)
        {
            if (!game_util_can_buy(game_util_get_tarot_buy_price(tarot))) return false;
            g_game_state.wealth -= game_util_get_tarot_buy_price(tarot);
            game_challenge_purchased();
            audio_play_sfx(AUDIO_SFX_COIN);
            automated_event_set(AUTOMATED_EVENT_BUY_CONSUMABLE, 0);
        }

        if (use_item)
        {
            if (!game_util_can_tarot_be_used(tarot->type)) return false;
            if (!game_util_can_buy(game_util_get_tarot_buy_price(tarot))) return false;
            g_game_state.wealth -= game_util_get_tarot_buy_price(tarot);
            game_challenge_purchased();
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_TAROT, 0);
        }

        return true;
    }
    else if (g_game_state.shop.items[g_game_state.highlighted_item].type == ITEM_TYPE_SPECTRAL)
    {
        if (!use_item && !game_util_is_consumable_slot_available()) return false;

        struct Spectral *spectral = &(g_game_state.shop.items[g_game_state.highlighted_item].info.spectral);

        if (!use_item)
        {
            if (!game_util_can_buy(game_util_get_spectral_buy_price(spectral))) return false;
            g_game_state.wealth -= game_util_get_spectral_buy_price(spectral);
            game_challenge_purchased();
            audio_play_sfx(AUDIO_SFX_COIN);
            automated_event_set(AUTOMATED_EVENT_BUY_CONSUMABLE, 0);
        }

        if (use_item)
        {
            if (!game_util_can_spectral_be_used(spectral->type)) return false;
            if (!game_util_can_buy(game_util_get_spectral_buy_price(spectral))) return false;
            g_game_state.wealth -= game_util_get_spectral_buy_price(spectral);
            game_challenge_purchased();
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_SPECTRAL, 0);
        }

        return true;
    }

    return false;
}

void game_discard_selected_cards()
{
    if (g_game_state.selected_cards_count > 0 && g_game_state.current_discards > 0)
    {
        g_game_state.current_poker_hand = GAME_POKER_HAND_NONE;
        g_game_state.current_base_chips = 0;
        g_game_state.current_base_mult = 0;

        unlock_event(UL_EVT_DISCARD, 0);
        g_game_state.stats.cards_discarded += g_game_state.selected_cards_count;

        automated_event_set(AUTOMATED_EVENT_DISCARD, 0);
        g_game_state.current_discards--;
        if (game_challenge() && game_challenge()->discard_cost) g_game_state.wealth -= game_challenge()->discard_cost;
    }
}

void game_set_shop_item_position()
{
    int total = game_shop_item_total();
    for(int i = 0; i < total; i++)
    {
        if (g_game_state.shop.items[i].available)
        {
            struct DrawObject *draw = NULL;
            switch (g_game_state.shop.items[i].type)
            {
                case ITEM_TYPE_JOKER:
                {
                    draw = &(g_game_state.shop.items[i].info.joker.draw);
                    break;
                }
                case ITEM_TYPE_PLANET:
                {
                    draw = &(g_game_state.shop.items[i].info.planet.draw);
                    break;
                }
                case ITEM_TYPE_TAROT:
                {
                    draw = &(g_game_state.shop.items[i].info.tarot.draw);
                    break;
                }
                case ITEM_TYPE_SPECTRAL:
                {
                    draw = &(g_game_state.shop.items[i].info.spectral.draw);
                    break;
                }
                case ITEM_TYPE_CARD:
                {
                    draw = &(g_game_state.shop.items[i].info.card.draw);
                    break;
                }
            }
            game_init_draw_object(draw);
            draw->initial_x = draw->final_x = draw->x = DRAW_SHOP_SINGLE_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_SHOP_SINGLE_WIDTH / ((float)total + 1.0f);
            draw->initial_y = draw->final_y = draw->y = DRAW_SHOP_SINGLE_Y;
        }
    }
}

void game_set_shop_booster_position()
{
    int total = game_shop_booster_total();
    int bonus = g_game_state.shop_tags.bonus_boosters;
    float area_x = DRAW_SHOP_BOOSTER_X + 27.5f * bonus;
    float area_w = DRAW_SHOP_BOOSTER_WIDTH + 55.0f * bonus;
    for(int i = 0; i < total; i++)
    {
        if (g_game_state.shop.boosters[i].available)
        {
            struct DrawObject *draw = &(g_game_state.shop.boosters[i].booster.draw);
            game_init_draw_object(draw);
            draw->initial_x = draw->final_x = draw->x = area_x - (BOOSTER_WIDTH / 2.0f) + (i + 1) * area_w / ((float)total + 1.0f);
            draw->initial_y = draw->final_y = draw->y = DRAW_SHOP_BOOSTER_Y;
        }
    }
}

void game_set_initial_final_shop_booster_item_position()
{
    for (int i = 0; i < g_game_state.shop.booster_item_count; i++)
    {
        if (g_game_state.shop.booster_items[i].available)
        {
            struct DrawObject *draw = NULL;
            switch (g_game_state.shop.booster_items[i].type)
            {
                case ITEM_TYPE_CARD:
                    draw = &(g_game_state.shop.booster_items[i].info.card.draw);
                    break;
                case ITEM_TYPE_JOKER:
                    draw = &(g_game_state.shop.booster_items[i].info.joker.draw);
                    break;
                case ITEM_TYPE_PLANET:
                    draw = &(g_game_state.shop.booster_items[i].info.planet.draw);
                    break;
                case ITEM_TYPE_TAROT:
                    draw = &(g_game_state.shop.booster_items[i].info.tarot.draw);
                    break;
                case ITEM_TYPE_SPECTRAL:
                    draw = &(g_game_state.shop.booster_items[i].info.spectral.draw);
                    break;
            }
            game_init_draw_object(draw);
            draw->final_x = game_util_get_item_position(i, g_game_state.shop.booster_item_count, DRAW_BOOSTER_ITEMS_X, DRAW_BOOSTER_ITEMS_WIDTH, CARD_WIDTH);
            draw->final_y = DRAW_BOOSTER_ITEMS_Y;
            struct DrawObject *pack = &g_game_state.shop.boosters[CLAMP(g_game_state.highlighted_item, 0, MAX_BOOSTERS - 1)].booster.draw;
            draw->initial_x = draw->x = pack->x;
            draw->initial_y = draw->y = pack->y;
        }
    }
    event_add(EVENT_ARRANGE_CARDS, 0, EVENT_CARD_LOCATION_BOOSTER_ITEMS, 0, 0, 0, 26);
    for (int i = 0; i < g_game_state.shop.booster_item_count && i < 4; i++)
    {
        struct DrawObject *draw = NULL;
        switch (g_game_state.shop.booster_items[i].type)
        {
            case ITEM_TYPE_CARD: draw = &(g_game_state.shop.booster_items[i].info.card.draw); break;
            case ITEM_TYPE_JOKER: draw = &(g_game_state.shop.booster_items[i].info.joker.draw); break;
            case ITEM_TYPE_PLANET: draw = &(g_game_state.shop.booster_items[i].info.planet.draw); break;
            case ITEM_TYPE_TAROT: draw = &(g_game_state.shop.booster_items[i].info.tarot.draw); break;
            case ITEM_TYPE_SPECTRAL: draw = &(g_game_state.shop.booster_items[i].info.spectral.draw); break;
        }
        if (draw) event_add_juice_item(draw, 0.15f, 18 + 3 * i);
    }
}

void game_init_booster_items()
{
    switch(g_game_state.shop.opened_booster.type)
    {
        case BOOSTER_PACK_TYPE_ARCANA:
        {
            int excluded_tarots[200];
            int excluded_tarots_count = 0;
            int excluded_arcana_spectrals[200];
            int excluded_arcana_spectrals_count = 0;

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 3;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 5;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                if (game_voucher_has(VOUCHER_OMEN_GLOBE) && game_util_rand(1, 100) <= 20)
                {
                    g_game_state.shop.booster_items[i].type = ITEM_TYPE_SPECTRAL;
                    g_game_state.shop.booster_items[i].info.spectral.type = game_util_get_new_spectral_type(excluded_arcana_spectrals, excluded_arcana_spectrals_count, true);
                    g_game_state.shop.booster_items[i].info.spectral.edition = CARD_EDITION_BASE;
                    excluded_arcana_spectrals[excluded_arcana_spectrals_count++] = g_game_state.shop.booster_items[i].info.spectral.type;
                    continue;
                }
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_TAROT;
                g_game_state.shop.booster_items[i].info.tarot.type =  game_util_get_new_tarot_type(excluded_tarots, excluded_tarots_count);
                g_game_state.shop.booster_items[i].info.tarot.edition = CARD_EDITION_BASE;
                profile_discover_tarot(g_game_state.shop.booster_items[i].info.tarot.type);

                excluded_tarots[excluded_tarots_count++] = g_game_state.shop.booster_items[i].info.tarot.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_BUFFOON:
        {
            int excluded_joker_types[200];
            int excluded_joker_types_count = 0;
            for(int j = 0; j < g_game_state.jokers.joker_count; j++)
            {
                excluded_joker_types[excluded_joker_types_count++] = g_game_state.jokers.jokers[j].type;
            }

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 2;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 4;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_JOKER;
                g_game_state.shop.booster_items[i].info.joker.type = game_util_get_new_joker_type(excluded_joker_types, excluded_joker_types_count, false);
                g_game_state.shop.booster_items[i].info.joker.edition = game_util_get_shop_joker_edition();
                game_init_joker(&(g_game_state.shop.booster_items[i].info.joker));
                game_stake_roll_stickers(&(g_game_state.shop.booster_items[i].info.joker));
                profile_discover_joker(g_game_state.shop.booster_items[i].info.joker.type);

                excluded_joker_types[excluded_joker_types_count++] = g_game_state.shop.booster_items[i].info.joker.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_CELESTIAL:
        {
            int excluded_planets[200];
            int excluded_planets_count = 0;
            int telescope_planet = -1;
            if ((g_game_state.deck_type == DECK_TYPE_NEBULA || game_voucher_has(VOUCHER_TELESCOPE)) &&
                g_game_state.stats.most_played_poker_hand != GAME_POKER_HAND_NONE)
            {
                telescope_planet = game_util_get_planet_type_of_poker_hand(g_game_state.stats.most_played_poker_hand);
            }

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 3;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 5;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_PLANET;
                if (i == 0 && telescope_planet >= 0)
                    g_game_state.shop.booster_items[i].info.planet.type = telescope_planet;
                else
                    g_game_state.shop.booster_items[i].info.planet.type = game_util_get_new_planet_type(excluded_planets, excluded_planets_count);
                g_game_state.shop.booster_items[i].info.planet.edition = CARD_EDITION_BASE;
                profile_discover_planet(g_game_state.shop.booster_items[i].info.planet.type);

                excluded_planets[excluded_planets_count++] = g_game_state.shop.booster_items[i].info.planet.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_SPECTRAL:
        {
            int excluded_spectrals[200];
            int excluded_spectrals_count = 0;

            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 2;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 4;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_SPECTRAL;
                g_game_state.shop.booster_items[i].info.spectral.type = game_util_get_new_spectral_type(excluded_spectrals, excluded_spectrals_count, true);
                g_game_state.shop.booster_items[i].info.spectral.edition = CARD_EDITION_BASE;
                profile_discover_spectral(g_game_state.shop.booster_items[i].info.spectral.type);

                excluded_spectrals[excluded_spectrals_count++] = g_game_state.shop.booster_items[i].info.spectral.type;
            }
            break;
        }
        case BOOSTER_PACK_TYPE_STANDARD:
        {
            g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 3;
            if (g_game_state.shop.opened_booster.size != BOOSTER_PACK_SIZE_NORMAL) g_game_state.shop.booster_total_items = g_game_state.shop.booster_item_count = 5;
            for(int i = 0; i < g_game_state.shop.booster_item_count; i++)
            {
                g_game_state.shop.booster_items[i].available = true;
                g_game_state.shop.booster_items[i].type = ITEM_TYPE_CARD;
                g_game_state.shop.booster_items[i].info.card.rank = rand() % 13;
                g_game_state.shop.booster_items[i].info.card.suit = rand() % 4;
                g_game_state.shop.booster_items[i].info.card.edition = game_util_get_random_booster_card_edition();
                int enhancement = (rand() % (CARD_ENHANCEMENT_COUNT + 3)) - 3;
                g_game_state.shop.booster_items[i].info.card.enhancement = MAX(0, enhancement);
                g_game_state.shop.booster_items[i].info.card.extra_chips = 0;
                g_game_state.shop.booster_items[i].info.card.seal = (rand() % 100 < 20) ? (rand() % (CARD_SEAL_COUNT - 1) + 1) : CARD_SEAL_NONE;
                g_game_state.shop.booster_items[i].info.card.selected = false;
            }
            break;
        }
    }

    game_set_initial_final_shop_booster_item_position();

    g_game_state.highlighted_item = 0;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BOOSTER_ITEMS;
}

void game_set_initial_final_shop_item_position()
{
    for(int i = 0; i < g_game_state.shop.item_count; i++)
    {
        if (g_game_state.shop.items[i].available)
        {
            switch (g_game_state.shop.items[i].type)
            {
                case ITEM_TYPE_JOKER:
                {
                    g_game_state.shop.items[i].info.joker.draw.initial_x = g_game_state.shop.items[i].info.joker.draw.x;
                    g_game_state.shop.items[i].info.joker.draw.final_x = game_util_get_item_position(i, g_game_state.shop.item_count, DRAW_SHOP_SINGLE_X, DRAW_SHOP_SINGLE_WIDTH, CARD_WIDTH); // DRAW_SHOP_SINGLE_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_SHOP_SINGLE_WIDTH / ((float)g_game_state.shop.item_count + 1.0f);
                    g_game_state.shop.items[i].info.joker.draw.final_y = DRAW_SHOP_SINGLE_Y;
                    g_game_state.shop.items[i].info.joker.draw.initial_y = g_game_state.shop.items[i].info.joker.draw.y;
                    g_game_state.shop.items[i].info.joker.draw.angle = 0.0f;
                    g_game_state.shop.items[i].info.joker.draw.scale = 1.0f;
                    g_game_state.shop.items[i].info.joker.draw.white_factor = 0.0f;
                    g_game_state.shop.items[i].info.joker.draw.alpha = 1.0f;
                }
                    break;
                default:
                    break;
            }
        }
    }
}

void game_sell_consumable()
{
    automated_event_set(AUTOMATED_EVENT_SELL_CONSUMABLE, 0);
}

bool game_use_consumable()
{
    if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_PLANET)
    {
        audio_play_sfx(AUDIO_SFX_TAROT);
        automated_event_set(AUTOMATED_EVENT_USE_PLANET, 0);
    }
    else if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_TAROT)
    {
        struct Tarot *tarot = &(g_game_state.consumables.items[g_game_state.highlighted_item].tarot);
        if (!game_util_can_tarot_be_used(tarot->type))
        {
            return false;
        }
        audio_play_sfx(AUDIO_SFX_TAROT);
        automated_event_set(AUTOMATED_EVENT_USE_TAROT, 0);
    }
    else if (g_game_state.consumables.items[g_game_state.highlighted_item].type == ITEM_TYPE_SPECTRAL)
    {
        struct Spectral *spectral = &(g_game_state.consumables.items[g_game_state.highlighted_item].spectral);
        if (!game_util_can_spectral_be_used(spectral->type))
        {
            return false;
        }
        audio_play_sfx(AUDIO_SFX_TAROT);
        automated_event_set(AUTOMATED_EVENT_USE_SPECTRAL, 0);
    }

    return true;
}

bool game_use_booster_item()
{
    switch (g_game_state.shop.booster_items[g_game_state.highlighted_item].type)
    {
        case ITEM_TYPE_CARD:
        {
            audio_play_sfx(AUDIO_SFX_CARD);
            automated_event_push(AUTOMATED_EVENT_ADD_BOOSTER_CARD, 0);
            break;
        }
        case ITEM_TYPE_JOKER:
        {
            if (g_game_state.shop.booster_items[g_game_state.highlighted_item].info.joker.edition != CARD_EDITION_NEGATIVE && !game_util_is_joker_slot_available()) return false;

            audio_play_sfx(AUDIO_SFX_COIN);
            automated_event_set(AUTOMATED_EVENT_BUY_JOKER, 0);
            break;
        }
        case ITEM_TYPE_PLANET:
        {
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_PLANET, 0);
            break;
        }
        case ITEM_TYPE_TAROT:
        {
            struct Tarot *tarot = &(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.tarot);
            if (!game_util_can_tarot_be_used(tarot->type))
            {
                return false;
            }
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_TAROT, 0);
            break;
        }
        case ITEM_TYPE_SPECTRAL:
        {
            struct Spectral *spectral = &(g_game_state.shop.booster_items[g_game_state.highlighted_item].info.spectral);
            if (!game_util_can_spectral_be_used(spectral->type))
            {
                return false;
            }
            audio_play_sfx(AUDIO_SFX_TAROT);
            automated_event_set(AUTOMATED_EVENT_USE_SPECTRAL, 0);
            break;
        }
    }

    return true;
}

void game_sell_joker()
{
    if (g_game_state.jokers.jokers[g_game_state.highlighted_item].stickers & STICKER_ETERNAL) return;
    automated_event_set(AUTOMATED_EVENT_SELL_JOKER, 0);
}

void game_keep_only_joker(int keep, struct Joker *kept)
{
    static struct Joker survivors[64];
    int count = 0;
    survivors[count++] = *kept;
    for (int i = 0; i < g_game_state.jokers.joker_count && count < 64; i++)
    {
        if (i != keep && (g_game_state.jokers.jokers[i].stickers & STICKER_ETERNAL)) survivors[count++] = g_game_state.jokers.jokers[i];
    }
    g_game_state.jokers.negative_count = 0;
    for (int i = 0; i < count; i++)
    {
        g_game_state.jokers.jokers[i] = survivors[i];
        if (survivors[i].edition == CARD_EDITION_NEGATIVE) g_game_state.jokers.negative_count++;
    }
    g_game_state.jokers.joker_count = count;
}

void game_remove_joker(int index)
{
    game_ghost_joker(&g_game_state.jokers.jokers[index]);
    if (g_game_state.jokers.jokers[index].edition == CARD_EDITION_NEGATIVE) g_game_state.jokers.negative_count--;
    for(int j = index+1; j < g_game_state.jokers.joker_count; j++)
    {
        g_game_state.jokers.jokers[j - 1] = g_game_state.jokers.jokers[j];
    }
    g_game_state.jokers.joker_count--;
}

void game_set_initial_final_joker_position()
{
    for(int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        g_game_state.jokers.jokers[i].draw.initial_x = g_game_state.jokers.jokers[i].draw.x;
        g_game_state.jokers.jokers[i].draw.final_x = game_util_get_item_position(i, g_game_state.jokers.joker_count, DRAW_JOKERS_X, DRAW_JOKERS_WIDTH, CARD_WIDTH); // DRAW_JOKERS_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_JOKERS_WIDTH / ((float)g_game_state.jokers.joker_count + 1.0f);
        g_game_state.jokers.jokers[i].draw.final_y = DRAW_JOKERS_Y;
        g_game_state.jokers.jokers[i].draw.initial_y = g_game_state.jokers.jokers[i].draw.y;
        g_game_state.jokers.jokers[i].draw.angle = 0.0f;
        g_game_state.jokers.jokers[i].draw.scale = 1.0f;
    }
}

void game_set_joker_position()
{
    for(int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        g_game_state.jokers.jokers[i].draw.initial_x = g_game_state.jokers.jokers[i].draw.final_x = g_game_state.jokers.jokers[i].draw.x = game_util_get_item_position(i, g_game_state.jokers.joker_count, DRAW_JOKERS_X, DRAW_JOKERS_WIDTH, CARD_WIDTH); //DRAW_JOKERS_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_JOKERS_WIDTH / ((float)g_game_state.jokers.joker_count + 1.0f);
        g_game_state.jokers.jokers[i].draw.initial_y = g_game_state.jokers.jokers[i].draw.final_y = g_game_state.jokers.jokers[i].draw.y = DRAW_JOKERS_Y;
        g_game_state.jokers.jokers[i].draw.angle = 0.0f;
        g_game_state.jokers.jokers[i].draw.scale = 1.0f;
    }
}

void game_set_initial_final_consumable_position()
{
    struct DrawObject *draw = NULL;
    for(int i = 0; i < g_game_state.consumables.item_count; i++)
    {
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_PLANET)
            draw = &(g_game_state.consumables.items[i].planet.draw);
        else if (g_game_state.consumables.items[i].type == ITEM_TYPE_TAROT)
            draw = &(g_game_state.consumables.items[i].tarot.draw);
        else
            draw = &(g_game_state.consumables.items[i].spectral.draw);
        draw->initial_x = draw->x;
        draw->final_x = game_util_get_item_position(i, g_game_state.consumables.item_count, DRAW_CONSUMABLES_X, DRAW_CONSUMABLES_WIDTH, CARD_WIDTH); //DRAW_CONSUMABLES_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_CONSUMABLES_WIDTH / ((float)g_game_state.consumables.item_count + 1.0f);
        draw->final_y = DRAW_JOKERS_Y;
        draw->initial_y = draw->y;
        draw->angle = 0.0f;
        draw->scale = 1.0f;
    }
}

void game_set_card_played_hand_final_position()
{
    for(int i = 0; i < g_game_state.played_hand.card_count; i++)
    {
        g_game_state.played_hand.cards[i]->draw.initial_x = g_game_state.played_hand.cards[i]->draw.x;
        g_game_state.played_hand.cards[i]->draw.initial_y = g_game_state.played_hand.cards[i]->draw.y;
        g_game_state.played_hand.cards[i]->draw.final_x = DRAW_HAND_X - (CARD_WIDTH / 2.0f) + (i + 1) * DRAW_HAND_WIDTH / ((float)g_game_state.played_hand.card_count + 1.0f);
        g_game_state.played_hand.cards[i]->draw.final_y = (g_game_state.played_hand.cards[i]->selected ? DRAW_SCORING_CARDS_Y : DRAW_PLAYED_CARDS_Y);
    }
}

void game_move_selected_cards_to_played_cards()
{
    struct Card *new_hand[MAX_CARDS];
    int count = 0;
    g_game_state.played_hand.card_count = 0;
    for(int i = 0; i < g_game_state.hand.card_count; i++)
    {
        if (g_game_state.hand.cards[i]->selected)
        {
            g_game_state.hand.cards[i]->selected = false;
            g_game_state.hand.cards[i]->face_down = false;
            g_game_state.played_hand.cards[g_game_state.played_hand.card_count++] = g_game_state.hand.cards[i];
        }
        else
        {
            new_hand[count++] = g_game_state.hand.cards[i];
        }
    }

    g_game_state.selected_cards_count = 0;
    for(int i = 0; i < count; i++)
    {
        g_game_state.hand.cards[i] = new_hand[i];
    }
    g_game_state.hand.card_count = count;
}

void game_set_scoring_cards_in_played_hand()
{
    int scoring_cards[5];
    int scoring_card_count = 0;

    struct Card *cards[5];
    for(int i = 0; i < g_game_state.played_hand.card_count; i++)
    {
        cards[i] = g_game_state.played_hand.cards[i];
    }

    g_game_state.current_poker_hand = game_get_selected_poker_hand(cards, g_game_state.played_hand.card_count, scoring_cards, &scoring_card_count);
    if (game_util_has_joker_type(JOKER_TYPE_SPLASH))
    {
        for(int i = 0; i < g_game_state.played_hand.card_count; i++)
        {
            g_game_state.played_hand.cards[i]->selected = true;
        }
        g_game_state.scoring_card_count = g_game_state.played_hand.card_count;
    }
    else
    {
        for(int i = 0; i < scoring_card_count; i++)
        {
            g_game_state.played_hand.cards[scoring_cards[i]]->selected = true;
        }
        g_game_state.scoring_card_count = scoring_card_count;
    }
}

int game_cmp_sort_by_rank(const void *a, const void *b)
{
    int rank_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->rank;
    int rank_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->rank;
    int suit_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->suit;
    int suit_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->suit;
    int r_a = (int)(*(struct Card **)a)->draw.r;
    int r_b = (int)(*(struct Card **)b)->draw.r;
    return (rank_a == rank_b ? (suit_a == suit_b ? r_b - r_a : suit_b - suit_a) : rank_b - rank_a);
}

void game_sort_hand_by_rank()
{
    qsort(g_game_state.hand.cards, g_game_state.hand.card_count, sizeof(struct Card*), game_cmp_sort_by_rank);
}

int game_cmp_sort_by_suit(const void *a, const void *b)
{
    int suit_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->suit;
    int suit_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->suit;
    int rank_a = (*(struct Card **)a)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)a)->rank;
    int rank_b = (*(struct Card **)b)->enhancement == CARD_ENHANCEMENT_STONE ? -1 : (*(struct Card **)b)->rank;
    int r_a = (int)(*(struct Card **)a)->draw.r;
    int r_b = (int)(*(struct Card **)b)->draw.r;
    return suit_a == suit_b ? (rank_a == rank_b ? r_b - r_a : rank_b - rank_a) : suit_b - suit_a;
}

void game_sort_hand_by_suit()
{
    qsort(g_game_state.hand.cards, g_game_state.hand.card_count, sizeof(struct Card*), game_cmp_sort_by_suit);
}

void game_sort_hand()
{
    switch (g_game_state.sort_criteria)
    {
        case SORT_CRITERIA_RANK:
            game_sort_hand_by_rank();
            break;
        case SORT_CRITERIA_SUIT:
            game_sort_hand_by_suit();
            break;
    }
}

void game_start_ingame()
{
    g_game_state.tag_hand_bonus = 0;
    while (game_tag_take(TAG_JUGGLE)) g_game_state.tag_hand_bonus += 3;
    g_game_state.stage = GAME_STAGE_INGAME;
    g_game_state.sub_stage = GAME_SUBSTAGE_INGAME_PICK_HAND;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
    game_util_copy_deck(&g_game_state.full_deck, &g_game_state.current_deck);
    game_util_shuffle_deck(&g_game_state.current_deck);
    if (g_certificate_card)
    {
        for (int i = 0; i < g_game_state.current_deck.card_count; i++)
        {
            if (g_game_state.current_deck.cards[i] != g_certificate_card) continue;
            struct Card *last = g_game_state.current_deck.cards[g_game_state.current_deck.card_count - 1];
            g_game_state.current_deck.cards[g_game_state.current_deck.card_count - 1] = g_certificate_card;
            g_game_state.current_deck.cards[i] = last;
            break;
        }
        g_certificate_card = NULL;
    }
    g_game_state.hand.card_count = 0;
    g_game_state.played_hand.card_count = 0;
    g_game_state.highlighted_item = 0;
    g_game_state.selected_cards_count = 0;
    g_game_state.current_poker_hand = GAME_POKER_HAND_NONE;
    g_game_state.score = 0;
    g_game_state.current_base_chips = 0;
    g_game_state.current_base_mult = 0;
    g_game_state.show_highlighted_card = true;
    g_game_state.cash_out_value = 0;
    g_game_state.cash_out_blind = -1;
    g_game_state.cash_out_hands = -1;
    g_game_state.cash_out_interest = -1;
    g_game_state.cash_out_jokers = -1;
    g_game_state.cash_out_done = false;
    game_cash_out_anim_reset();
    g_game_state.round++;

    g_game_state.hands_played_in_round = 0;
    g_game_state.boss_played_hand_mask = 0;
    g_game_state.discards_this_round = 0;
    g_game_state.boss_disabled = false;
    memset(g_game_state.round_hand_count, 0, sizeof(g_game_state.round_hand_count));
    g_game_state.boss_verdant_leaf_joker_sold = false;
    g_game_state.boss_forced_selected_card_index = -1;
    g_game_state.boss_forced_selected_card = NULL;
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        g_game_state.jokers.jokers[i].disabled = false;
        g_game_state.jokers.jokers[i].face_down = false;
    }

    g_game_state.score_number.show_score_number = false;
    g_game_state.cash_out_panel_y = SCREEN_HEIGHT;

    g_game_state.moving_card = false;

    g_game_state.current_hands = game_util_get_hands();
    g_game_state.current_discards = game_util_get_discards();
    if (game_util_is_boss_blind_active(BOSS_BLIND_WATER)) g_game_state.current_discards = 0;
    if (game_util_is_boss_blind_active(BOSS_BLIND_NEEDLE)) g_game_state.current_hands = 1;

    game_set_hand_y(DRAW_HAND_Y);

    automated_event_push(AUTOMATED_EVENT_DRAW, 1, game_util_get_hand_size());
}

void game_init_full_deck()
{
    int card_count = 0;
    for(int suit = 0; suit < 4; suit++)
    {
        for(int rank = 0; rank < 13; rank++)
        {
            g_game_state.all_cards.cards[card_count].rank = rank;
            g_game_state.all_cards.cards[card_count].suit = suit;
            g_game_state.all_cards.cards[card_count].extra_chips = 0;
            g_game_state.all_cards.cards[card_count].enhancement = CARD_ENHANCEMENT_NONE; // rand() % CARD_ENHANCEMENT_COUNT;
            g_game_state.all_cards.cards[card_count].edition =  CARD_EDITION_BASE;
            g_game_state.all_cards.cards[card_count].seal = CARD_SEAL_NONE;
            g_game_state.all_cards.cards[card_count].played_this_ante = false;
            g_game_state.all_cards.cards[card_count].face_down = false;
            g_game_state.all_cards.cards[card_count].perma_debuff = false;
            game_init_draw_object(&(g_game_state.all_cards.cards[card_count].draw));
            g_game_state.full_deck.cards[card_count] = &(g_game_state.all_cards.cards[card_count]);
            card_count++;
        }
    }

    g_game_state.all_cards.card_count = card_count;
    g_game_state.full_deck.card_count = card_count;
}

void game_start_shop(bool init);

bool game_init_load_file_values()
{
    char buffer[128];

    game_draw_loading_text("Loading \"settings.ini\"", COLOR_WHITE, COLOR_BLACK);
    if (!ini_open("settings.ini"))
    {
        game_draw_loading_text("Could not open \"settings.ini\"", COLOR_TEXT_YELLOW, COLOR_BLACK);
        return true;
    }

    enum IniTokenType token_type;
    do
    {
        token_type = ini_read_token(buffer, 128);
        if (token_type == INI_TOKEN_KEY)
        {
            if (!strcmp(buffer, "archive_file_name"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                strcpy(g_settings.archive_file_name, buffer);
            }
            else if (!strcmp(buffer, "hand_size"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.hand_size = CLAMP(value, 1, 100);
            }
            else if (!strcmp(buffer, "hands"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.hands = CLAMP(value, 1, 100);
            }
            else if (!strcmp(buffer, "discards"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.discards = CLAMP(value, 1, 100);
            }
            else if (!strcmp(buffer, "wealth"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.wealth = CLAMP(value, 0, 10000);
            }
            else if (!strcmp(buffer, "joker_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.joker_slots = CLAMP(value, 0, 100);
            }
            else if (!strcmp(buffer, "consumable_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.consumable_slots = CLAMP(value, 0, MAX_CONSUMABLES - 1);
            }
            else if (!strcmp(buffer, "shop_item_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.shop_item_slots = CLAMP(value, 0, MAX_ITEM_TYPES - 1);
            }
            else if (!strcmp(buffer, "shop_booster_slots"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.shop_booster_slots = CLAMP(value, 0, MAX_ITEM_TYPES - 1);
            }
            else if (!strcmp(buffer, "audio"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.audio = !strcmp(buffer, "true") || !strcmp(buffer, "1");
            }
            else if (!strcmp(buffer, "move_cards"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.move_cards = !(!strcmp(buffer, "false") || !strcmp(buffer, "0"));
            }
            else if (!strcmp(buffer, "debug_tools"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.debug_tools = !strcmp(buffer, "true") || !strcmp(buffer, "1");
            }
            else if (!strcmp(buffer, "overclock"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.overclock = (!strcmp(buffer, "true") || !strcmp(buffer, "1"));
            }
            else if (!strcmp(buffer, "ante_score_scaling"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.ante_score_scaling = CLAMP(value, 1, 3);
            }
            else if (!strcmp(buffer, "speed"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.speed = CLAMP(value, 1, 5);
            }
            else if (!strcmp(buffer, "screen"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.screen = (!strcmp(buffer, "1") || !strcmp(buffer, "true")) ? 1 : 0;
            }
            else if (!strcmp(buffer, "stake_stickers"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                g_settings.stake_stickers = !strcmp(buffer, "true") || !strcmp(buffer, "1");
            }
            else if (!strcmp(buffer, "video_mode"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
            }
            else if (!strcmp(buffer, "music_volume"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.music_volume = CLAMP(value, 0, 10);
            }
            else if (!strcmp(buffer, "sfx_volume"))
            {
                token_type = ini_read_token(buffer, 128);
                if (token_type != INI_TOKEN_VALUE) return false;
                int value = atoi(buffer);
                g_settings.sfx_volume = CLAMP(value, 0, 10);
            }
        }
        else if (token_type == INI_TOKEN_ERROR)
        {
            game_draw_loading_text("Error reading \"settings.ini\"", COLOR_TEXT_RED, COLOR_BLACK);
            return false;
        }
    } while (token_type != INI_TOKEN_EOF);

    ini_close();

    return true;
}

static void game_add_starting_tarot(int tarot_type)
{
    if (g_game_state.consumables.item_count >= g_game_state.consumable_slots) return;
    int index = g_game_state.consumables.item_count++;
    g_game_state.consumables.items[index].type = ITEM_TYPE_TAROT;
    game_init_tarot(&g_game_state.consumables.items[index].tarot, tarot_type, CARD_EDITION_BASE);
    profile_discover_tarot(tarot_type);
}

static void game_add_starting_spectral(int spectral_type)
{
    if (g_game_state.consumables.item_count >= g_game_state.consumable_slots) return;
    int index = g_game_state.consumables.item_count++;
    g_game_state.consumables.items[index].type = ITEM_TYPE_SPECTRAL;
    game_init_spectral(&g_game_state.consumables.items[index].spectral, spectral_type, CARD_EDITION_BASE);
    profile_discover_spectral(spectral_type);
}

static void game_set_starting_consumable_positions()
{
    for (int i = 0; i < g_game_state.consumables.item_count; i++)
    {
        struct DrawObject *draw = NULL;
        if (g_game_state.consumables.items[i].type == ITEM_TYPE_PLANET)
            draw = &(g_game_state.consumables.items[i].planet.draw);
        else if (g_game_state.consumables.items[i].type == ITEM_TYPE_TAROT)
            draw = &(g_game_state.consumables.items[i].tarot.draw);
        else
            draw = &(g_game_state.consumables.items[i].spectral.draw);

        draw->x = draw->initial_x = draw->final_x = game_util_get_item_position(i, g_game_state.consumables.item_count, DRAW_CONSUMABLES_X, DRAW_CONSUMABLES_WIDTH, CARD_WIDTH);
        draw->y = draw->initial_y = draw->final_y = DRAW_JOKERS_Y;
        draw->angle = 0.0f;
        draw->scale = 1.0f;
    }
}

static void game_remove_face_cards_from_full_deck()
{
    int write = 0;
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        struct Card *card = g_game_state.full_deck.cards[i];
        if (card->rank == CARD_RANK_JACK || card->rank == CARD_RANK_QUEEN || card->rank == CARD_RANK_KING)
        {
            continue;
        }
        g_game_state.full_deck.cards[write++] = card;
    }
    g_game_state.full_deck.card_count = write;
}

static void game_make_checkered_deck()
{
    int index = 0;
    for (int copy = 0; copy < 2; copy++)
    {
        for (int rank = 0; rank < CARD_RANK_COUNT; rank++)
        {
            g_game_state.all_cards.cards[index].rank = rank;
            g_game_state.all_cards.cards[index].suit = CARD_SUIT_HEARTS;
            index++;
            g_game_state.all_cards.cards[index].rank = rank;
            g_game_state.all_cards.cards[index].suit = CARD_SUIT_SPADES;
            index++;
        }
    }
}

static void game_make_erratic_deck()
{
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        g_game_state.full_deck.cards[i]->rank = random_int(0, CARD_RANK_COUNT - 1);
        g_game_state.full_deck.cards[i]->suit = random_int(0, 3);
    }
}

static void game_apply_deck_effects()
{
    switch (g_game_state.deck_type)
    {
        case DECK_TYPE_RED:
            g_game_state.total_discards++;
            break;
        case DECK_TYPE_BLUE:
            g_game_state.total_hands++;
            break;
        case DECK_TYPE_YELLOW:
            g_game_state.wealth += 10;
            break;
        case DECK_TYPE_BLACK:
            g_game_state.joker_slots++;
            g_game_state.total_hands = MAX(1, g_game_state.total_hands - 1);
            break;
        case DECK_TYPE_MAGIC:
            g_game_state.consumable_slots++;
            game_add_starting_tarot(TAROT_TYPE_FOOL);
            game_add_starting_tarot(TAROT_TYPE_FOOL);
            break;
        case DECK_TYPE_NEBULA:
            g_game_state.consumable_slots = MAX(0, g_game_state.consumable_slots - 1);
            break;
        case DECK_TYPE_GHOST:
            game_add_starting_spectral(SPECTRAL_TYPE_HEX);
            break;
        case DECK_TYPE_ABANDONED:
            game_remove_face_cards_from_full_deck();
            break;
        case DECK_TYPE_CHECKERED:
            game_make_checkered_deck();
            break;
        case DECK_TYPE_ZODIAC:
            game_voucher_redeem(VOUCHER_TAROT_MERCHANT);
            game_voucher_redeem(VOUCHER_PLANET_MERCHANT);
            game_voucher_redeem(VOUCHER_OVERSTOCK);
            break;
        case DECK_TYPE_PAINTED:
            g_game_state.base_hand_size += 2;
            g_game_state.joker_slots = MAX(0, g_game_state.joker_slots - 1);
            break;
        case DECK_TYPE_ERRATIC:
            game_make_erratic_deck();
            break;
        default:
            break;
    }
}

void game_init_logic()
{
    srand(time(0));

    g_booster_packs_weights_total = 0.0;
    for (int i = 0; i < BOOSTER_PACK_TYPE_COUNT; i++)
    {
        for (int j = 0; j < BOOSTER_PACK_SIZE_COUNT; j++)
        {
            g_booster_packs_weights_total += g_booster_packs_weights[i][j];
        }
    }

    // Jokers locked by default
    g_joker_types[JOKER_TYPE_CAVENDISH].enabled = false;
    g_joker_types[JOKER_TYPE_STEEL_JOKER].enabled = false;
    g_joker_types[JOKER_TYPE_GOLDEN_TICKET].enabled = false;
    g_joker_types[JOKER_TYPE_LUCKY_CAT].enabled = false;

    g_game_state.score = 0.0;
    g_game_state.deck_type = g_new_run_deck_type;
    g_game_state.challenge = g_new_run_challenge;
    g_game_state.inflation = 0;
    g_game_state.ante = 1;
    g_game_state.blind = GAME_BLIND_SMALL;
    game_select_new_boss_blind();
    game_select_new_blind_tags();
    g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
    g_game_state.blind_tag_description_open = false;
    g_game_state.skipped_blinds = 0;
    g_game_state.active_tag_count = 0;
    g_game_state.unused_discards = 0;
    g_game_state.tag_hand_bonus = 0;
    g_game_state.extra_vouchers = 0;
    memset(&g_game_state.shop_tags, 0, sizeof(g_game_state.shop_tags));
    s_coupon = false;
    g_game_state.boss_played_hand_mask = 0;
    g_game_state.boss_verdant_leaf_joker_sold = false;
    g_game_state.boss_forced_selected_card_index = -1;
    g_game_state.boss_forced_selected_card = NULL;
    g_game_state.total_hands = g_settings.hands;
    g_game_state.stake = g_new_run_stake;
    g_game_state.total_discards = g_settings.discards - (g_new_run_stake >= 5 ? 1 : 0);
    g_game_state.round = 0;
    g_game_state.wealth = g_settings.wealth;
    g_game_state.base_hand_size = g_settings.hand_size;
    g_game_state.joker_slots = g_settings.joker_slots;
    g_game_state.consumable_slots = g_settings.consumable_slots;
    memset(g_game_state.vouchers, 0, sizeof(g_game_state.vouchers));
    g_game_state.voucher_type = -1;
    g_game_state.voucher_ante = -1;
    g_game_state.voucher_available = false;
    g_game_state.boss_rerolls = 0;

    g_game_state.last_used_consumable_item_type = -1;
    g_game_state.last_used_consumable_tarot_planet_type = -1;

    g_game_state.stage = GAME_STAGE_BLINDS;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;

    g_game_state.sort_criteria = SORT_CRITERIA_RANK;

    g_game_state.flush_five_enabled = false;
    g_game_state.flush_house_enabled = false;
    g_game_state.five_of_a_kind_enabled = false;

    g_game_state.ante_score_scaling = g_settings.ante_score_scaling - 1;

    g_game_state.hand.card_count = 0;

    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_NONE] = 0;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_NONE] = 0;
    g_game_state.poker_hand_level[GAME_POKER_HAND_NONE] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_HIGH_CARD] = 5;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_HIGH_CARD] = 1;
    g_game_state.poker_hand_level[GAME_POKER_HAND_HIGH_CARD] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_PAIR] = 10;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_PAIR] = 2;
    g_game_state.poker_hand_level[GAME_POKER_HAND_PAIR] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_TWO_PAIR] = 20;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_TWO_PAIR] = 2;
    g_game_state.poker_hand_level[GAME_POKER_HAND_TWO_PAIR] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_THREE_OF_A_KIND] = 30;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_THREE_OF_A_KIND] = 3;
    g_game_state.poker_hand_level[GAME_POKER_HAND_THREE_OF_A_KIND] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_STRAIGHT] = 30;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_STRAIGHT] = 4;
    g_game_state.poker_hand_level[GAME_POKER_HAND_STRAIGHT] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FLUSH] = 35;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FLUSH] = 4;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FLUSH] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FULL_HOUSE] = 40;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FULL_HOUSE] = 4;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FULL_HOUSE] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FOUR_OF_A_KIND] = 60;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FOUR_OF_A_KIND] = 7;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FOUR_OF_A_KIND] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_STRAIGHT_FLUSH] = 100;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_STRAIGHT_FLUSH] = 8;
    g_game_state.poker_hand_level[GAME_POKER_HAND_STRAIGHT_FLUSH] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FIVE_OF_A_KIND] = 120;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FIVE_OF_A_KIND] = 12;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FIVE_OF_A_KIND] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FLUSH_HOUSE] = 140;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FLUSH_HOUSE] = 14;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FLUSH_HOUSE] = 1;
    g_game_state.poker_hand_base_chips[GAME_POKER_HAND_FLUSH_FIVE] = 160;
    g_game_state.poker_hand_base_mult[GAME_POKER_HAND_FLUSH_FIVE] = 16;
    g_game_state.poker_hand_level[GAME_POKER_HAND_FLUSH_FIVE] = 1;

    // For testing purposes
    g_game_state.jokers.jokers[0].type = JOKER_TYPE_FACELESS_JOKER;
    g_game_state.jokers.jokers[0].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[0].param1 = 0;
    g_game_state.jokers.jokers[1].type = JOKER_TYPE_GREEN_JOKER;
    g_game_state.jokers.jokers[1].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[2].type = JOKER_TYPE_SOCK_AND_BUSKIN;
    g_game_state.jokers.jokers[2].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[3].type = JOKER_TYPE_BLUEPRINT;
    g_game_state.jokers.jokers[3].edition = CARD_EDITION_BASE;
    g_game_state.jokers.jokers[4].type = JOKER_TYPE_SMILEY_FACE;
    g_game_state.jokers.jokers[4].edition = CARD_EDITION_BASE;
    g_game_state.jokers.joker_count = 0;
    g_game_state.jokers.negative_count = 0;
    g_game_state.tarots_used = 0;
    g_game_state.planets_used_mask = 0;
    g_game_state.boss_disabled = false;
    g_game_state.discards_this_round = 0;
    memset(g_game_state.round_hand_count, 0, sizeof(g_game_state.round_hand_count));

    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        game_init_joker(&(g_game_state.jokers.jokers[i]));
    }
    unlock_run_start();

    g_game_state.consumables.item_count = 0;

    game_init_full_deck();
    if (g_game_state.challenge) game_challenge_setup_run();
    else game_apply_deck_effects();
    game_set_starting_consumable_positions();
    game_util_copy_deck(&g_game_state.full_deck, &g_game_state.current_deck);
    profile_discover_deck(g_game_state.deck_type);

    game_set_joker_position();

    // Shop stuff
    g_game_state.shop.total_items = g_settings.shop_item_slots;
    g_game_state.shop.total_boosters = g_settings.shop_booster_slots;
    g_game_state.shop.reroll_cost = game_voucher_reroll_base();
    // game_start_shop(true);

    // TEMP
    // game_start_ingame();

    // Initialize stats
    g_game_state.stats.cards_played = 0;
    g_game_state.stats.cards_discarded = 0;
    g_game_state.stats.cards_purchased = 0;
    g_game_state.stats.max_score = 0.0;
    g_game_state.stats.times_rerolled = 0;
    g_game_state.stats.most_played_poker_hand = GAME_POKER_HAND_NONE;
    for(int i = 0; i < GAME_POKER_HAND_COUNT; i++)
    {
        g_game_state.stats.poker_hands_played[i] = 0;
    }

    g_game_state.deck_info.partial = false;
    g_game_state.deck_info.effective = false;
}

void game_restart_game()
{
    game_init_logic();
}

void game_show_title_menu()
{
    automated_event_clear();
    event_init();
    audio_set_score_flame_intensity(0.0f);
    g_game_state.previous_stage = g_game_state.stage;
    g_game_state.previous_sub_stage = g_game_state.sub_stage;
    g_game_state.stage = GAME_STAGE_TITLE;
    g_game_state.sub_stage = 0;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
    g_game_state.highlighted_item = 0;
}

void game_start_new_run(int deck_type, int stake)
{
    g_new_run_challenge = 0;
    g_new_run_deck_type = CLAMP(deck_type, 0, DECK_TYPE_COUNT - 1);
    g_new_run_stake = CLAMP(stake, 1, profile_get_deck_max_stake(g_new_run_deck_type));
    game_init_logic();
    event_init();
    save_write_autosave();
}

void game_increment_played_poker_hand(int poker_hand)
{
    g_game_state.stats.poker_hands_played[poker_hand]++;
    g_game_state.round_hand_count[poker_hand]++;
    if (g_game_state.stats.poker_hands_played[poker_hand] > g_game_state.stats.poker_hands_played[g_game_state.stats.most_played_poker_hand])
    {
        g_game_state.stats.most_played_poker_hand = poker_hand;
    }
}

void game_reset_cards_played_this_ante()
{
    for (int i = 0; i < g_game_state.all_cards.card_count; i++)
    {
        g_game_state.all_cards.cards[i].played_this_ante = false;
    }
}

void game_go_to_next_blind()
{
    g_game_state.stage = GAME_STAGE_BLINDS;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
    g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
    g_game_state.blind_tag_description_open = false;
    g_game_state.blind++;
    if (g_game_state.blind > GAME_BLIND_BOSS)
    {
        g_game_state.blind = GAME_BLIND_SMALL;
        game_challenge_boss_defeated();
        g_game_state.ante++;
        unlock_event(UL_EVT_ANTE, g_game_state.ante);
        game_reset_cards_played_this_ante();
        game_select_new_boss_blind();
        game_select_new_blind_tags();
        g_game_state.boss_rerolls = 0;
    }
}

bool game_boss_reroll_available()
{
    if (g_game_state.blind != GAME_BLIND_BOSS) return false;
    if (game_voucher_has(VOUCHER_RETCON)) return true;
    return game_voucher_has(VOUCHER_DIRECTORS_CUT) && g_game_state.boss_rerolls == 0;
}

bool game_reroll_boss_blind()
{
    if (!game_boss_reroll_available() || !game_util_can_buy(10)) return false;

    g_game_state.wealth -= 10;
    g_game_state.boss_rerolls++;

    int previous = g_game_state.boss_blind_type;
    for (int i = 0; i < 20; i++)
    {
        game_select_new_boss_blind();
        if (g_game_state.boss_blind_type != previous) break;
    }
    return true;
}

void game_repair_loaded_state(bool reset_blind_tags)
{
    if (reset_blind_tags)
    {
        g_game_state.stake = 1;
        g_game_state.challenge = 0;
        g_game_state.inflation = 0;
        for (int i = 0; i < MAX_JOKERS; i++)
        {
            g_game_state.jokers.jokers[i].stickers = 0;
            g_game_state.jokers.jokers[i].perish_left = 0;
        }
        for (int i = 0; i < MAX_ITEM_TYPES; i++)
        {
            g_game_state.shop.items[i].info.joker.stickers = 0;
            g_game_state.shop.items[i].info.joker.perish_left = 0;
        }
        for (int i = 0; i < MAX_ITEM_TYPES; i++)
        {
            g_game_state.shop.booster_items[i].info.joker.stickers = 0;
            g_game_state.shop.booster_items[i].info.joker.perish_left = 0;
        }
    }
    g_game_state.stake = game_stake();
    g_game_state.blind = CLAMP(g_game_state.blind, GAME_BLIND_SMALL, GAME_BLIND_BOSS);
    g_game_state.deck_type = CLAMP(g_game_state.deck_type, 0, DECK_TYPE_CHALLENGE);
    if (g_game_state.challenge < 0 || g_game_state.challenge > CHALLENGE_COUNT) g_game_state.challenge = 0;
    g_game_state.inflation = CLAMP(g_game_state.inflation, 0, 1000);
    g_game_state.stage = CLAMP(g_game_state.stage, GAME_STAGE_BLINDS, GAME_STAGE_TITLE);
    g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
    g_game_state.blind_tag_description_open = false;

    if (g_game_state.skipped_blinds < 0 || g_game_state.skipped_blinds > 1000)
    {
        g_game_state.skipped_blinds = 0;
    }

    g_game_state.active_tag_count = CLAMP(g_game_state.active_tag_count, 0, MAX_ACTIVE_TAGS);
    for (int i = 0; i < g_game_state.active_tag_count;)
    {
        if (g_game_state.active_tags[i] < 0 || g_game_state.active_tags[i] >= BLIND_TAG_COUNT) game_tag_remove_at(i);
        else i++;
    }
    g_game_state.unused_discards = MAX(g_game_state.unused_discards, 0);
    g_game_state.tag_hand_bonus = CLAMP(g_game_state.tag_hand_bonus, 0, 30);
    g_game_state.extra_vouchers = CLAMP(g_game_state.extra_vouchers, 0, 8);
    g_game_state.shop_tags.bonus_items = CLAMP(g_game_state.shop_tags.bonus_items, 0, 2);
    g_game_state.shop_tags.bonus_boosters = CLAMP(g_game_state.shop_tags.bonus_boosters, 0, 3);

    bool invalid_tags = reset_blind_tags;
    for (int i = 0; i < 2; i++)
    {
        if (g_game_state.blind_tags[i] < 0 || g_game_state.blind_tags[i] >= BLIND_TAG_COUNT)
        {
            invalid_tags = true;
        }
    }

    if (invalid_tags)
    {
        game_select_new_blind_tags();
    }
    else
    {
        g_game_state.blind_tags[GAME_BLIND_BOSS] = -1;
    }
}

void game_skip_current_blind()
{
    if (g_game_state.blind == GAME_BLIND_BOSS) return;

    game_apply_skip_tag(g_game_state.blind_tags[g_game_state.blind]);
    game_go_to_next_blind();
}


struct VoucherType g_voucher_types[VOUCHER_COUNT] = {
    { "Overstock", 0, 0, -1, { "#5+1#- card slot", "available in shop", "" } },
    { "Overstock Plus", 0, 1, VOUCHER_OVERSTOCK, { "#5+1#- card slot", "available in shop", "" } },
    { "Clearance Sale", 3, 0, -1, { "All cards and packs", "in shop are #525%#- off", "" } },
    { "Liquidation", 3, 1, VOUCHER_CLEARANCE_SALE, { "All cards and packs", "in shop are #550%#- off", "" } },
    { "Hone", 4, 0, -1, { "#5Foil#-, #5Holographic#- and", "#5Polychrome#- appear", "#52X#- more often" } },
    { "Glow Up", 4, 1, VOUCHER_HONE, { "#5Foil#-, #5Holographic#- and", "#5Polychrome#- appear", "#54X#- more often" } },
    { "Reroll Surplus", 0, 2, -1, { "Rerolls cost", "#5$2#- less", "" } },
    { "Reroll Glut", 0, 3, VOUCHER_REROLL_SURPLUS, { "Rerolls cost an", "additional #5$2#- less", "" } },
    { "Crystal Ball", 2, 2, -1, { "#5+1#- consumable slot", "", "" } },
    { "Omen Globe", 2, 3, VOUCHER_CRYSTAL_BALL, { "#6Spectral#- cards may", "appear in any of", "the #6Arcana#- Packs" } },
    { "Telescope", 3, 2, -1, { "#7Celestial#- Packs always", "contain the #7Planet#- card", "of your most played hand" } },
    { "Observatory", 3, 3, VOUCHER_TELESCOPE, { "#7Planet#- cards in your", "consumable area give", "#2X1.5#- Mult for that hand" } },
    { "Grabber", 4, 2, -1, { "Permanently gain", "#3+1#- hand per round", "" } },
    { "Nacho Tong", 4, 3, VOUCHER_GRABBER, { "Permanently gain", "#3+1#- hand per round", "" } },
    { "Wasteful", 5, 2, -1, { "Permanently gain", "#2+1#- discard each round", "" } },
    { "Recyclomancy", 5, 3, VOUCHER_WASTEFUL, { "Permanently gain", "#2+1#- discard each round", "" } },
    { "Tarot Merchant", 1, 0, -1, { "#6Tarot#- cards appear", "#52X#- more often", "in the shop" } },
    { "Tarot Tycoon", 1, 1, VOUCHER_TAROT_MERCHANT, { "#6Tarot#- cards appear", "#54X#- more often", "in the shop" } },
    { "Planet Merchant", 2, 0, -1, { "#7Planet#- cards appear", "#52X#- more often", "in the shop" } },
    { "Planet Tycoon", 2, 1, VOUCHER_PLANET_MERCHANT, { "#7Planet#- cards appear", "#54X#- more often", "in the shop" } },
    { "Seed Money", 1, 2, -1, { "Raise the interest", "cap each round", "to #5$10" } },
    { "Money Tree", 1, 3, VOUCHER_SEED_MONEY, { "Raise the interest", "cap each round", "to #5$20" } },
    { "Blank", 7, 0, -1, { "Does nothing?", "", "" } },
    { "Antimatter", 7, 1, VOUCHER_BLANK, { "#5+1#- Joker slot", "", "" } },
    { "Magic Trick", 5, 0, -1, { "#5Playing cards#- can be", "purchased from", "the shop" } },
    { "Illusion", 5, 1, VOUCHER_MAGIC_TRICK, { "Playing cards in shop", "may have an #5Enhancement#-,", "#5Edition#- and/or #5Seal" } },
    { "Hieroglyph", 6, 0, -1, { "#2-1#- Ante,", "#3-1#- hand each round", "" } },
    { "Petroglyph", 6, 1, VOUCHER_HIEROGLYPH, { "#2-1#- Ante,", "#2-1#- discard each round", "" } },
    { "Director's Cut", 8, 0, -1, { "Reroll #5Boss Blind#- once", "per Ante, #5$10#- per roll", "" } },
    { "Retcon", 8, 1, VOUCHER_DIRECTORS_CUT, { "Reroll #5Boss Blind#-", "unlimited times,", "#5$10#- per roll" } },
    { "Paint Brush", 6, 2, -1, { "#5+1#- hand size", "", "" } },
    { "Palette", 6, 3, VOUCHER_PAINT_BRUSH, { "#5+1#- hand size", "", "" } }
};

#define MAX_SHOP_ITEMS ((int)(sizeof(g_game_state.shop.items) / sizeof(g_game_state.shop.items[0])))
int game_shop_item_total()
{
    return MIN(g_game_state.shop.total_items + g_game_state.shop_tags.bonus_items, MAX_SHOP_ITEMS);
}

int game_shop_booster_total()
{
    return MIN(g_game_state.shop.total_boosters + g_game_state.shop_tags.bonus_boosters, MAX_BOOSTERS);
}

#define VOUCHER_X 143.0f
#define VOUCHER_Y 189.0f

bool game_voucher_has(int voucher)
{
    return voucher >= 0 && voucher < VOUCHER_COUNT && g_game_state.vouchers[voucher];
}

static void game_voucher_apply(int v)
{
    switch (v)
    {
        case VOUCHER_OVERSTOCK:
        case VOUCHER_OVERSTOCK_PLUS:
            if (g_game_state.shop.total_items < MAX_SHOP_ITEMS) g_game_state.shop.total_items++;
            break;
        case VOUCHER_CRYSTAL_BALL: g_game_state.consumable_slots++; break;
        case VOUCHER_ANTIMATTER: g_game_state.joker_slots++; break;
        case VOUCHER_GRABBER:
        case VOUCHER_NACHO_TONG: g_game_state.total_hands++; break;
        case VOUCHER_WASTEFUL:
        case VOUCHER_RECYCLOMANCY: g_game_state.total_discards++; break;
        case VOUCHER_PAINT_BRUSH:
        case VOUCHER_PALETTE: g_game_state.base_hand_size++; break;
        case VOUCHER_HIEROGLYPH:
            if (g_game_state.ante > 1) g_game_state.ante--;
            if (g_game_state.total_hands > 1) g_game_state.total_hands--;
            break;
        case VOUCHER_PETROGLYPH:
            if (g_game_state.ante > 1) g_game_state.ante--;
            if (g_game_state.total_discards > 0) g_game_state.total_discards--;
            break;
    }
}

void game_voucher_redeem(int voucher)
{
    if (voucher < 0 || voucher >= VOUCHER_COUNT || g_game_state.vouchers[voucher]) return;
    g_game_state.vouchers[voucher] = true;
    profile_discover_voucher(voucher);
    game_voucher_apply(voucher);
}

void game_voucher_pick()
{
    int eligible[VOUCHER_COUNT], n = 0;
    for (int v = 0; v < VOUCHER_COUNT; v++)
    {
        if (g_game_state.vouchers[v]) continue;
        if (g_voucher_types[v].requires >= 0 && !g_game_state.vouchers[g_voucher_types[v].requires]) continue;
        if (game_challenge_bans_voucher(v)) continue;
        eligible[n++] = v;
    }
    g_game_state.voucher_available = n > 0;
    g_game_state.voucher_type = n > 0 ? eligible[game_util_rand(0, n - 1)] : -1;
    if (n > 0)
    {
        profile_discover_voucher(g_game_state.voucher_type);
        game_init_draw_object(&g_game_state.voucher_draw);
        g_game_state.voucher_draw.initial_x = g_game_state.voucher_draw.final_x = g_game_state.voucher_draw.x = VOUCHER_X;
        g_game_state.voucher_draw.initial_y = g_game_state.voucher_draw.final_y = g_game_state.voucher_draw.y = VOUCHER_Y;
    }
}

void game_buy_voucher()
{
    if (!g_game_state.voucher_available) return;
    int price = game_util_get_voucher_price();
    if (g_game_state.wealth < price)
    {
        audio_play_sfx(AUDIO_SFX_CANCEL);
        return;
    }
    g_game_state.wealth -= price;
    game_challenge_purchased();
    game_voucher_redeem(g_game_state.voucher_type);
    g_game_state.voucher_available = false;
    if (g_game_state.extra_vouchers > 0)
    {
        g_game_state.extra_vouchers--;
        game_voucher_pick();
    }
    audio_play_sfx(AUDIO_SFX_COIN);
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
}

int game_voucher_reroll_base()
{
    int cost = 5 - (game_voucher_has(VOUCHER_REROLL_SURPLUS) ? 2 : 0) - (game_voucher_has(VOUCHER_REROLL_GLUT) ? 2 : 0);
    return cost < 0 ? 0 : cost;
}

#define CHANCE_JOKER_SHOP_SINGLE 71
#define CHANCE_TAROT_SHOP_SINGLE 14

static void game_shop_make_card(struct Card *card)
{
    memset(card, 0, sizeof(*card));
    card->rank = rand() % CARD_RANK_COUNT;
    card->suit = rand() % 4;
    card->edition = CARD_EDITION_BASE;
    card->enhancement = CARD_ENHANCEMENT_NONE;
    card->seal = CARD_SEAL_NONE;

    if (!game_voucher_has(VOUCHER_ILLUSION)) return;

    if (rand() % 100 < 25)
    {
        int r = rand() % 100;
        card->edition = r < 50 ? CARD_EDITION_FOIL : (r < 85 ? CARD_EDITION_HOLOGRAPHIC : CARD_EDITION_POLYCHROME);
    }
    if (rand() % 100 < 25) card->enhancement = 1 + rand() % (CARD_ENHANCEMENT_COUNT - 1);
    if (rand() % 100 < 20) card->seal = 1 + rand() % (CARD_SEAL_COUNT - 1);
}

void game_shop_set_singles()
{
    int excluded_joker_types[200];
    int excluded_joker_types_count = 0;
    for(int j = 0; j < g_game_state.jokers.joker_count; j++)
    {
        excluded_joker_types[excluded_joker_types_count++] = g_game_state.jokers.jokers[j].type;
    }

    int excluded_tarots[200];
    int excluded_tarots_count = 0;
    int excluded_planets[200];
    int excluded_planets_count = 0;
    for(int j = 0; j < g_game_state.consumables.item_count; j++)
    {
        if (g_game_state.consumables.items[j].type == ITEM_TYPE_TAROT)
        {
            excluded_tarots[excluded_tarots_count++] = g_game_state.consumables.items[j].tarot.type;
        }
        else if (g_game_state.consumables.items[j].type == ITEM_TYPE_PLANET)
        {
            excluded_planets[excluded_planets_count++] = g_game_state.consumables.items[j].planet.type;
        }
    }

    int total = game_shop_item_total();
    g_game_state.shop.item_count = total;
    memset(g_game_state.shop_tags.item_free, 0, sizeof(g_game_state.shop_tags.item_free));
    for (int i = 0; i < total; i++)
    {
        g_game_state.shop.items[i].available = true;
        g_game_state.shop_tags.item_free[i] = s_coupon;

        if (i >= g_game_state.shop.total_items)
        {
            struct Item *bonus = &g_game_state.shop.items[i];
            bonus->type = ITEM_TYPE_JOKER;
            bonus->info.joker.type = game_util_get_joker_of_rarity(excluded_joker_types, excluded_joker_types_count, s_bonus_rarity[i - g_game_state.shop.total_items]);
            game_init_joker(&bonus->info.joker);
            game_stake_roll_stickers(&bonus->info.joker);
            bonus->info.joker.edition = game_util_get_shop_joker_edition();
            excluded_joker_types[excluded_joker_types_count++] = bonus->info.joker.type;
            profile_discover_joker(bonus->info.joker.type);
            g_game_state.shop_tags.item_free[i] = true;
            continue;
        }

        int tarot_mult = game_voucher_has(VOUCHER_TAROT_TYCOON) ? 4 : (game_voucher_has(VOUCHER_TAROT_MERCHANT) ? 2 : 1);
        int planet_mult = game_voucher_has(VOUCHER_PLANET_TYCOON) ? 4 : (game_voucher_has(VOUCHER_PLANET_MERCHANT) ? 2 : 1);
        int weight_joker = game_challenge_no_shop_jokers() ? 0 : CHANCE_JOKER_SHOP_SINGLE, weight_tarot = CHANCE_TAROT_SHOP_SINGLE * tarot_mult;
        int weight_card = game_voucher_has(VOUCHER_MAGIC_TRICK) ? CHANCE_TAROT_SHOP_SINGLE : 0;
        int weight_total = weight_joker + weight_tarot + weight_card + (100 - CHANCE_JOKER_SHOP_SINGLE - CHANCE_TAROT_SHOP_SINGLE) * planet_mult;
        int r = game_util_rand(1, weight_total);
        if (r <= weight_joker)
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_JOKER;
            g_game_state.shop.items[i].info.joker.type = game_util_get_new_joker_type(excluded_joker_types, excluded_joker_types_count, false);
            game_init_joker(&g_game_state.shop.items[i].info.joker);
            game_stake_roll_stickers(&g_game_state.shop.items[i].info.joker);
            g_game_state.shop.items[i].info.joker.edition = game_util_get_shop_joker_edition();
            if (g_game_state.shop.items[i].info.joker.edition == CARD_EDITION_BASE)
            {
                int tag_edition = game_tag_take_edition();
                if (tag_edition >= 0)
                {
                    g_game_state.shop.items[i].info.joker.edition = tag_edition;
                    g_game_state.shop_tags.item_free[i] = true;
                }
            }
            excluded_joker_types[excluded_joker_types_count++] = g_game_state.shop.items[i].info.joker.type;
            profile_discover_joker(g_game_state.shop.items[i].info.joker.type);
        }
        else if (r <= weight_joker + weight_tarot)
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_TAROT;
            g_game_state.shop.items[i].info.tarot.type = game_util_get_new_tarot_type(excluded_tarots, excluded_tarots_count);
            excluded_tarots[excluded_tarots_count++] = g_game_state.shop.items[i].info.tarot.type;
            profile_discover_tarot(g_game_state.shop.items[i].info.tarot.type);
        }
        else if (r <= weight_joker + weight_tarot + weight_card)
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_CARD;
            game_shop_make_card(&g_game_state.shop.items[i].info.card);
        }
        else if (g_game_state.deck_type == DECK_TYPE_GHOST && r > weight_total * 9 / 10)
        {
            int excluded_spectrals[200];
            int excluded_spectrals_count = 0;
            g_game_state.shop.items[i].type = ITEM_TYPE_SPECTRAL;
            g_game_state.shop.items[i].info.spectral.type = game_util_get_new_spectral_type(excluded_spectrals, excluded_spectrals_count, true);
            g_game_state.shop.items[i].info.spectral.edition = CARD_EDITION_BASE;
            profile_discover_spectral(g_game_state.shop.items[i].info.spectral.type);
        }
        else
        {
            g_game_state.shop.items[i].type = ITEM_TYPE_PLANET;
            g_game_state.shop.items[i].info.planet.type = game_util_get_new_planet_type(excluded_planets, excluded_planets_count);
            excluded_planets[excluded_planets_count++] = g_game_state.shop.items[i].info.planet.type;
            profile_discover_planet(g_game_state.shop.items[i].info.planet.type);
        }
    }
    game_set_shop_item_position();
}

void game_shop_set_boosters()
{
    int total = game_shop_booster_total();
    g_game_state.shop.booster_count = total;
    memset(g_game_state.shop_tags.booster_free, 0, sizeof(g_game_state.shop_tags.booster_free));
    for (int i = 0; i < total; i++)
    {
        g_game_state.shop.boosters[i].available = true;
        g_game_state.shop_tags.booster_free[i] = s_coupon;
        if (i >= g_game_state.shop.total_boosters)
        {
            g_game_state.shop.boosters[i].booster.type = s_bonus_pack[i - g_game_state.shop.total_boosters][0];
            g_game_state.shop.boosters[i].booster.size = s_bonus_pack[i - g_game_state.shop.total_boosters][1];
            g_game_state.shop_tags.booster_free[i] = true;
        }
        else if (i == 0 && g_game_state.round == 1 && g_game_state.ante == 1)
        {
            g_game_state.shop.boosters[i].booster.type = BOOSTER_PACK_TYPE_BUFFOON;
            g_game_state.shop.boosters[i].booster.size = BOOSTER_PACK_SIZE_NORMAL;
        }
        else
        {
            game_util_get_new_booster_pack(&(g_game_state.shop.boosters[i].booster.type), &(g_game_state.shop.boosters[i].booster.size));
        }
        profile_discover_booster(g_game_state.shop.boosters[i].booster.type);
        g_game_state.shop.boosters[i].booster.image = random_int(0, BOOSTER_PACK_MAX_IMAGES - 1);
    }

    game_set_shop_booster_position();
}

void game_start_shop(bool init)
{
    g_game_state.score = 0.0;
    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;

    if (init)
    {
        g_game_state.shop.rerolls = 0;

        game_tags_enter_shop();
        game_shop_set_singles();
        game_shop_set_boosters();
        s_coupon = false;

        if (g_game_state.voucher_ante != g_game_state.ante)
        {
            game_voucher_pick();
            g_game_state.voucher_ante = g_game_state.ante;
        }
        if (g_game_state.extra_vouchers > 0 && !g_game_state.voucher_available)
        {
            g_game_state.extra_vouchers--;
            game_voucher_pick();
        }
    }
}

void game_shop_reroll()
{
    if (!game_util_can_buy(game_util_get_reroll_cost())) return;

    g_game_state.wealth -= game_util_get_reroll_cost();

    g_game_state.shop.rerolls++;
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        if (game_util_get_real_joker_type(i) == JOKER_TYPE_FLASH_CARD) g_game_state.jokers.jokers[i].param1 += 2;
    }

    g_game_state.shop_tags.bonus_items = 0;
    game_shop_set_singles();

    g_game_state.stats.times_rerolled++;
}

void game_remove_card_from_played_hand(int index)
{
    if (g_game_state.played_hand.cards[index]->selected)
    {
        g_game_state.scoring_card_count--;
    }

    for (int i = index + 1; i < g_game_state.played_hand.card_count; i++)
    {
        g_game_state.played_hand.cards[i - 1] = g_game_state.played_hand.cards[i];
    }
    g_game_state.played_hand.card_count--;
}

void game_remove_card_from_full_deck(struct Card *card)
{
    bool found = false;
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        if (card == g_game_state.full_deck.cards[i])
        {
            found = true;
        }

        if (found && i < g_game_state.full_deck.card_count - 1)
        {
            g_game_state.full_deck.cards[i] = g_game_state.full_deck.cards[i+1];
        }
    }

    if (found)
    {
        g_game_state.full_deck.card_count--;
        for (int i = 0; i < g_game_state.jokers.joker_count; i++)
        {
            int type = game_util_get_real_joker_type(i);
            if (type == JOKER_TYPE_CANIO && game_util_is_card_face(card)) g_game_state.jokers.jokers[i].param1 += 100;
            if (type == JOKER_TYPE_GLASS_JOKER && card->enhancement == CARD_ENHANCEMENT_GLASS) g_game_state.jokers.jokers[i].param1 += 75;
        }
    }
}

void game_init_draw_object(struct DrawObject *draw)
{
    draw->alpha = 1.0f;
    draw->angle = 0.0f;
    draw->scale = 1.0f;
    draw->white_factor = 0.0f;
    draw->r = random_float(0.0f, 1000.0f);
}

struct Card *game_set_new_card()
{
    // TODO: Check if over the limit
    g_game_state.all_cards.card_count++;
    g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1].played_this_ante = false;
    g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1].face_down = false;
    g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1].perma_debuff = false;
    return &g_game_state.all_cards.cards[g_game_state.all_cards.card_count - 1];
}

void game_add_card_to_full_deck(struct Card *card)
{
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        if (game_util_get_real_joker_type(i) == JOKER_TYPE_HOLOGRAM) g_game_state.jokers.jokers[i].param1 += 25;
    }
    g_game_state.full_deck.cards[g_game_state.full_deck.card_count] = card;
    g_game_state.full_deck.card_count++;
}

void game_add_card_to_hand(struct Card *card)
{
    g_game_state.hand.cards[g_game_state.hand.card_count] = card;
    g_game_state.hand.card_count++;
}

void game_add_card_shuffled_to_current_deck(struct Card *card)
{
    g_game_state.current_deck.card_count++;
    int card_position = rand() % g_game_state.current_deck.card_count;

    if (card_position < g_game_state.current_deck.card_count - 1)
    {
        for (int i = g_game_state.current_deck.card_count - 1; i > g_game_state.current_deck.card_count - 1; i--)
        {
            g_game_state.current_deck.cards[i] = g_game_state.current_deck.cards[i - 1];
        }
    }
    g_game_state.current_deck.cards[card_position] = card;
}

void game_init_tarot(struct Tarot *tarot, int type, int edition)
{
    tarot->type = type;
    tarot->edition = edition;
    game_init_draw_object(&(tarot->draw));
}

void game_init_planet(struct Planet *planet, int type, int edition)
{
    planet->type = type;
    planet->edition = edition;
    game_init_draw_object(&(planet->draw));
}

void game_init_spectral(struct Spectral *spectral, int type, int edition)
{
    spectral->type = type;
    spectral->edition = edition;
    game_init_draw_object(&(spectral->draw));
}

void game_add_joker(struct Joker *joker)
{
    g_game_state.jokers.jokers[g_game_state.jokers.joker_count] = *joker;
    game_init_joker(&(g_game_state.jokers.jokers[g_game_state.jokers.joker_count]));
    g_game_state.jokers.jokers[g_game_state.jokers.joker_count].stickers = joker->stickers | ((game_challenge_all_eternal() && game_eternal_compat(joker->type)) ? STICKER_ETERNAL : 0);
    g_game_state.jokers.jokers[g_game_state.jokers.joker_count].perish_left = joker->perish_left;
    if (joker->stickers & STICKER_RENTAL) g_game_state.jokers.jokers[g_game_state.jokers.joker_count].value = 2;
    g_game_state.jokers.joker_count++;
    if (joker->edition == CARD_EDITION_NEGATIVE) g_game_state.jokers.negative_count++;
}

void game_set_object_off_screen(struct DrawObject *draw)
{
    draw->initial_x = draw->x = (SCREEN_WIDTH - CARD_WIDTH) / 2.0f;
    draw->initial_y = draw->y = -CARD_HEIGHT;
}

void game_go_back_to_previous_stage()
{
    g_game_state.stage = g_game_state.previous_stage;
    g_game_state.sub_stage = g_game_state.previous_sub_stage;
    g_game_state.input_focused_zone = g_game_state.previous_input_focused_zone;
}

void game_go_to_stage(int stage, int sub_stage)
{
    g_game_state.previous_stage = g_game_state.stage;
    g_game_state.previous_sub_stage = g_game_state.sub_stage;
    g_game_state.previous_input_focused_zone = g_game_state.input_focused_zone;
    g_game_state.stage = stage;
    g_game_state.sub_stage = sub_stage;

    if (sub_stage == GAME_SUBSTAGE_DECK_INFO && g_game_state.previous_sub_stage != sub_stage)
    {
        game_draw_offscreen_deck_info();
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK_INFO_CLOSE;
        g_game_state.deck_info.current_card_x = -1;
        g_game_state.deck_info.current_card_y = -1;
    }

    if (sub_stage == GAME_SUBSTAGE_RUN_INFO)
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO_CLOSE;
    }

    if (stage == GAME_STAGE_PAUSE_MENU)
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PAUSE_MENU;
        g_game_state.highlighted_item = 0;
    }

    switch(stage)
    {
        case GAME_STAGE_INGAME:
        {
            switch(sub_stage)
            {
                case GAME_SUBSTAGE_INGAME_PICK_HAND:
                {
                    game_start_ingame();
                    break;
                }
                case GAME_SUBSTAGE_INGAME_WON:
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CASH_OUT_PANEL;
                    break;
                }
                case GAME_SUBSTAGE_INGAME_WON_END:
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_YOU_WIN_PANEL;
                    g_game_state.highlighted_item = 0;
                    save_delete_autosave();
                    break;
                }
                case GAME_SUBSTAGE_INGAME_LOST_END:
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_GAME_OVER_PANEL;
                    g_game_state.highlighted_item = 0;
                    save_delete_autosave();
                    break;
                }
            }
            break;
        }
        case GAME_STAGE_BLINDS:
        {
            if (g_game_state.previous_stage != GAME_STAGE_BLINDS)
            {
                game_go_to_next_blind();
            }
            break;
        }
        case GAME_STAGE_SHOP:
        {
            switch (sub_stage)
            {
                case GAME_SUBSTAGE_SHOP_MAIN:
                {
                    game_start_shop(g_game_state.previous_stage != GAME_STAGE_SHOP);
                    break;
                }
                case GAME_SUBSTAGE_SHOP_BOOSTER_HAND:
                case GAME_SUBSTAGE_SHOP_BOOSTER_NO_HAND:
                {
                    game_init_booster_items();
                    break;
                }
            }
            break;
        }
    }

    if ((stage == GAME_STAGE_BLINDS && sub_stage == GAME_SUBSTAGE_BLINDS_DEFAULT) ||
        (stage == GAME_STAGE_SHOP && sub_stage == GAME_SUBSTAGE_SHOP_MAIN))
    {
        save_write_autosave();
    }
}

uint32_t g_game_counter = 0;

void game_update()
{
    bool no_input = automated_event_run();
    event_run();
    unlock_update();

    game_input_update(no_input);

    if (!no_input) g_freeze_cards = false;

    g_game_counter++;
}

void game_create_random_tarot()
{
    if (!game_util_has_room_in_consumables()) return;
    int excluded[100], count = 0;
    for (int j = 0; j < g_game_state.consumables.item_count; j++)
    {
        if (g_game_state.consumables.items[j].type == ITEM_TYPE_TAROT) excluded[count++] = g_game_state.consumables.items[j].tarot.type;
    }
    struct ConsumableItem *item = &g_game_state.consumables.items[g_game_state.consumables.item_count];
    item->type = ITEM_TYPE_TAROT;
    game_init_tarot(&item->tarot, game_util_get_new_tarot_type(excluded, count), CARD_EDITION_BASE);
    game_set_object_off_screen(&item->tarot.draw);
    g_game_state.consumables.item_count++;
    event_add(EVENT_ARRANGE_CARDS, 0, EVENT_CARD_LOCATION_CONSUMABLES, 0, 0, 0, 10);
}

void game_create_random_spectral()
{
    if (!game_util_has_room_in_consumables()) return;
    int excluded[100], count = 0;
    for (int j = 0; j < g_game_state.consumables.item_count; j++)
    {
        if (g_game_state.consumables.items[j].type == ITEM_TYPE_SPECTRAL) excluded[count++] = g_game_state.consumables.items[j].spectral.type;
    }
    struct ConsumableItem *item = &g_game_state.consumables.items[g_game_state.consumables.item_count];
    item->type = ITEM_TYPE_SPECTRAL;
    game_init_spectral(&item->spectral, game_util_get_new_spectral_type(excluded, count, false), CARD_EDITION_BASE);
    game_set_object_off_screen(&item->spectral.draw);
    g_game_state.consumables.item_count++;
    event_add(EVENT_ARRANGE_CARDS, 0, EVENT_CARD_LOCATION_CONSUMABLES, 0, 0, 0, 10);
}

struct Card *g_certificate_card = NULL;

void game_duplicate_joker(int index)
{
    if (!game_util_is_joker_slot_available()) return;
    struct Joker copy = g_game_state.jokers.jokers[index];
    int param1 = copy.type == JOKER_TYPE_INVISIBLE_JOKER ? 0 : copy.param1, param2 = copy.param2, value = copy.value;
    if (copy.edition == CARD_EDITION_NEGATIVE) copy.edition = CARD_EDITION_BASE;
    int slot = g_game_state.jokers.joker_count;
    game_add_joker(&copy);
    g_game_state.jokers.jokers[slot].param1 = param1;
    g_game_state.jokers.jokers[slot].param2 = param2;
    g_game_state.jokers.jokers[slot].value = value;
    game_set_object_off_screen(&g_game_state.jokers.jokers[slot].draw);
    profile_discover_joker(copy.type);
    event_add(EVENT_ARRANGE_CARDS, 0, EVENT_CARD_LOCATION_JOKER, 0, 0, 0, 10);
}

void game_shop_leave_jokers()
{
    for (int i = 0; i < g_game_state.jokers.joker_count; i++)
    {
        if (game_util_get_joker_type(i) != JOKER_TYPE_PARKEO) continue;
        int count = g_game_state.consumables.item_count;
        if (count == 0 || !game_util_has_room_in_consumables()) continue;
        struct ConsumableItem copy = g_game_state.consumables.items[game_util_rand(0, count - 1)];
        g_game_state.consumables.items[count] = copy;
        g_game_state.consumables.item_count++;
        event_add(EVENT_ARRANGE_CARDS, 0, EVENT_CARD_LOCATION_CONSUMABLES, 0, 0, 0, 10);
    }
}
