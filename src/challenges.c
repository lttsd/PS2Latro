// Challenges: every id is stored as value + 1 so that 0 means "none"
#define J(x) ((x) + 1)
#define M(x) ((x) + 1)

const struct ChallengeDef g_challenges[CHALLENGE_COUNT] = {
    { "The Omelette", CH_RULE_NO_REWARD_SMALL | CH_RULE_NO_REWARD_BIG | CH_RULE_NO_REWARD_BOSS | CH_RULE_NO_HAND_MONEY | CH_RULE_NO_INTEREST,
        .jokers = { { J(JOKER_TYPE_EGG) } }, .egg_count = 5,
        .ban_jokers = { J(JOKER_TYPE_TO_THE_MOON), J(JOKER_TYPE_ROCKET), J(JOKER_TYPE_GOLDEN_JOKER), J(JOKER_TYPE_SATELLITE) },
        .ban_vouchers = { J(VOUCHER_SEED_MONEY), J(VOUCHER_MONEY_TREE) } },
    { "15 Minute City", 0, .deck = CH_DECK_CITY,
        .jokers = { { J(JOKER_TYPE_RIDE_THE_BUS), 0, 1 }, { J(JOKER_TYPE_SHORTCUT), 0, 1 } } },
    { "Rich get Richer", CH_RULE_CHIPS_CAP, .dollars = M(100),
        .vouchers = { J(VOUCHER_SEED_MONEY), J(VOUCHER_MONEY_TREE) } },
    { "On a Knife's Edge", 0,
        .jokers = { { J(JOKER_TYPE_CEREMONIAL_DAGGER), 0, 1, 1 } } },
    { "X-ray Vision", 0, .flipped_cards = 4 },
    { "Mad World", CH_RULE_NO_HAND_MONEY | CH_RULE_NO_INTEREST, .deck = CH_DECK_MAD_WORLD,
        .jokers = { { J(JOKER_TYPE_PAREIDOLIA), 1, 1 }, { J(JOKER_TYPE_BUSINESS_CARD), 0, 1 } },
        .ban_bosses = { J(BOSS_BLIND_PLANT) } },
    { "Luxury Tax", 0, .hand_size_per_dollar = 5, .hand_size = M(10) },
    { "Non-Perishable", CH_RULE_ALL_ETERNAL,
        .ban_jokers = { J(JOKER_TYPE_GROS_MICHEL), J(JOKER_TYPE_ICE_CREAM), J(JOKER_TYPE_CAVENDISH), J(JOKER_TYPE_TURTLE_BEAN),
            J(JOKER_TYPE_RAMEN), J(JOKER_TYPE_DIET_COLA), J(JOKER_TYPE_SELTZER), J(JOKER_TYPE_POPCORN), J(JOKER_TYPE_MR_BONES),
            J(JOKER_TYPE_INVISIBLE_JOKER), J(JOKER_TYPE_LUCHADOR) },
        .ban_bosses = { J(BOSS_BLIND_VERDANT_LEAF) } },
    { "Medusa", 0, .deck = CH_DECK_MEDUSA,
        .jokers = { { J(JOKER_TYPE_MARBLE_JOKER), 0, 1 } } },
    { "Double or Nothing", CH_RULE_DEBUFF_PLAYED, .deck = CH_DECK_DOUBLE },
    { "Typecast", 0, .eternal_ante = 4, .slots_ante = 4,
        .ban_bosses = { J(BOSS_BLIND_VERDANT_LEAF) } },
    { "Inflation", CH_RULE_INFLATION,
        .jokers = { { J(JOKER_TYPE_CREDIT_CARD) } },
        .ban_vouchers = { J(VOUCHER_CLEARANCE_SALE), J(VOUCHER_LIQUIDATION) } },
    { "Bram Poker", CH_RULE_NO_SHOP_JOKERS,
        .jokers = { { J(JOKER_TYPE_VAMPIRE), 0, 1 } },
        .tarots = { J(TAROT_TYPE_EMPRESS), J(TAROT_TYPE_EMPEROR) },
        .vouchers = { J(VOUCHER_MAGIC_TRICK), J(VOUCHER_ILLUSION) } },
    { "Fragile", 0, .deck = CH_DECK_FRAGILE,
        .jokers = { { J(JOKER_TYPE_OOPS_ALL_6S), 1, 1 }, { J(JOKER_TYPE_OOPS_ALL_6S), 1, 1 } },
        .ban_jokers = { J(JOKER_TYPE_MARBLE_JOKER), J(JOKER_TYPE_VAMPIRE), J(JOKER_TYPE_MIDAS_MASK), J(JOKER_TYPE_CERTIFICATE) },
        .ban_vouchers = { J(VOUCHER_MAGIC_TRICK), J(VOUCHER_ILLUSION) },
        .ban_tarots = { J(TAROT_TYPE_MAGICIAN), J(TAROT_TYPE_EMPRESS), J(TAROT_TYPE_HIEROPHANT), J(TAROT_TYPE_CHARIOT),
            J(TAROT_TYPE_DEVIL), J(TAROT_TYPE_TOWER), J(TAROT_TYPE_LOVERS) },
        .ban_spectrals = { J(SPECTRAL_TYPE_INCANTATION), J(SPECTRAL_TYPE_GRIM), J(SPECTRAL_TYPE_FAMILIAR) },
        .ban_packs = { J(BOOSTER_PACK_TYPE_STANDARD) },
        .ban_tags = { J(TAG_STANDARD) } },
    { "Monolith", 0,
        .jokers = { { J(JOKER_TYPE_OBELISK), 0, 1 }, { J(JOKER_TYPE_MARBLE_JOKER), 1, 1 } } },
    { "Blast Off", 0, .hands = M(2), .discards = M(2), .joker_slots = M(4),
        .jokers = { { J(JOKER_TYPE_CONSTELLATION), 0, 1 }, { J(JOKER_TYPE_ROCKET), 0, 1 } },
        .vouchers = { J(VOUCHER_PLANET_MERCHANT), J(VOUCHER_PLANET_TYCOON) },
        .ban_jokers = { J(JOKER_TYPE_BURGLAR) },
        .ban_vouchers = { J(VOUCHER_GRABBER), J(VOUCHER_NACHO_TONG) } },
    { "Five-Card Draw", 0, .hand_size = M(5), .joker_slots = M(7), .discards = M(6),
        .jokers = { { J(JOKER_TYPE_CARD_SHARP) }, { J(JOKER_TYPE_JOKER) } },
        .ban_jokers = { J(JOKER_TYPE_JUGGLER), J(JOKER_TYPE_TROUBADOUR), J(JOKER_TYPE_TURTLE_BEAN) } },
    { "Golden Needle", 0, .discard_cost = 1, .hands = M(1), .discards = M(6), .dollars = M(10),
        .jokers = { { J(JOKER_TYPE_CREDIT_CARD) } },
        .ban_jokers = { J(JOKER_TYPE_BURGLAR) },
        .ban_vouchers = { J(VOUCHER_GRABBER), J(VOUCHER_NACHO_TONG) } },
    { "Cruelty", CH_RULE_NO_REWARD_SMALL | CH_RULE_NO_REWARD_BIG, .joker_slots = M(3) },
    { "Jokerless", CH_RULE_NO_SHOP_JOKERS, .joker_slots = M(0),
        .ban_bosses = { J(BOSS_BLIND_AMBER_ACORN), J(BOSS_BLIND_CRIMSON_HEART), J(BOSS_BLIND_VERDANT_LEAF) },
        .ban_tarots = { J(TAROT_TYPE_JUDGEMENT) },
        .ban_spectrals = { J(SPECTRAL_TYPE_WRAITH), J(SPECTRAL_TYPE_SOUL) },
        .ban_vouchers = { J(VOUCHER_ANTIMATTER) },
        .ban_packs = { J(BOOSTER_PACK_TYPE_BUFFOON) },
        .ban_tags = { J(TAG_RARE), J(TAG_UNCOMMON), J(TAG_HOLOGRAPHIC), J(TAG_POLYCHROME), J(TAG_NEGATIVE), J(TAG_FOIL),
            J(TAG_BUFFOON), J(TAG_TOP_UP) } }
};

const struct ChallengeDef *game_challenge()
{
    int c = g_game_state.challenge;
    return (c >= 1 && c <= CHALLENGE_COUNT) ? &g_challenges[c - 1] : NULL;
}

static bool game_challenge_rule(uint32_t rule)
{
    const struct ChallengeDef *c = game_challenge();
    return c && (c->rules & rule);
}

static bool ch_has(const int8_t *list, int count, int value)
{
    for (int i = 0; i < count && list[i]; i++)
    {
        if (list[i] - 1 == value) return true;
    }
    return false;
}

bool game_challenge_bans_joker(int type)
{
    const struct ChallengeDef *c = game_challenge();
    if (!c) return false;
    for (int i = 0; i < CH_MAX_BANS && c->ban_jokers[i]; i++)
    {
        if (c->ban_jokers[i] - 1 == type) return true;
    }
    return false;
}

bool game_challenge_bans_tarot(int type) { const struct ChallengeDef *c = game_challenge(); return c && ch_has(c->ban_tarots, 8, type); }
bool game_challenge_bans_spectral(int type) { const struct ChallengeDef *c = game_challenge(); return c && ch_has(c->ban_spectrals, 4, type); }
bool game_challenge_bans_voucher(int type) { const struct ChallengeDef *c = game_challenge(); return c && ch_has(c->ban_vouchers, 2, type); }
bool game_challenge_bans_pack(int type) { const struct ChallengeDef *c = game_challenge(); return c && ch_has(c->ban_packs, 2, type); }
bool game_challenge_bans_tag(int type) { const struct ChallengeDef *c = game_challenge(); return c && ch_has(c->ban_tags, 8, type); }
bool game_challenge_bans_boss(int type) { const struct ChallengeDef *c = game_challenge(); return c && ch_has(c->ban_bosses, 3, type); }

int game_challenge_hand_size_penalty()
{
    const struct ChallengeDef *c = game_challenge();
    if (!c || !c->hand_size_per_dollar) return 0;
    int w = g_game_state.wealth;
    return w >= 0 ? w / c->hand_size_per_dollar : -((-w + c->hand_size_per_dollar - 1) / c->hand_size_per_dollar);
}

int game_challenge_inflation()
{
    return game_challenge_rule(CH_RULE_INFLATION) ? g_game_state.inflation : 0;
}

void game_challenge_purchased()
{
    if (game_challenge_rule(CH_RULE_INFLATION)) g_game_state.inflation++;
}

int game_challenge_blind_reward_blocked(int blind)
{
    const struct ChallengeDef *c = game_challenge();
    if (!c) return false;
    if (blind == GAME_BLIND_SMALL) return (c->rules & CH_RULE_NO_REWARD_SMALL) != 0;
    if (blind == GAME_BLIND_LARGE) return (c->rules & CH_RULE_NO_REWARD_BIG) != 0;
    return (c->rules & CH_RULE_NO_REWARD_BOSS) != 0;
}

bool game_challenge_no_hand_money() { return game_challenge_rule(CH_RULE_NO_HAND_MONEY); }
bool game_challenge_no_interest() { return game_challenge_rule(CH_RULE_NO_INTEREST); }
bool game_challenge_all_eternal() { return game_challenge_rule(CH_RULE_ALL_ETERNAL); }
bool game_challenge_debuff_played() { return game_challenge_rule(CH_RULE_DEBUFF_PLAYED); }
bool game_challenge_no_shop_jokers() { return game_challenge_rule(CH_RULE_NO_SHOP_JOKERS); }

double game_challenge_cap_chips(double chips)
{
    if (!game_challenge_rule(CH_RULE_CHIPS_CAP)) return chips;
    double cap = g_game_state.wealth > 0 ? g_game_state.wealth : 0;
    return chips < cap ? chips : cap;
}

void game_challenge_boss_defeated()
{
    const struct ChallengeDef *c = game_challenge();
    if (!c) return;
    if (c->eternal_ante && g_game_state.ante == c->eternal_ante)
    {
        for (int i = 0; i < g_game_state.jokers.joker_count; i++) g_game_state.jokers.jokers[i].stickers |= STICKER_ETERNAL;
    }
    if (c->slots_ante && g_game_state.ante == c->slots_ante) g_game_state.joker_slots = 0;
}

static void ch_add_card(int *n, int rank, int suit, int enhancement, int seal)
{
    struct Card *card = &g_game_state.all_cards.cards[*n];
    card->rank = rank;
    card->suit = suit;
    card->extra_chips = 0;
    card->enhancement = enhancement;
    card->edition = CARD_EDITION_BASE;
    card->seal = seal;
    card->selected = false;
    card->played_this_ante = false;
    card->face_down = false;
    card->perma_debuff = false;
    game_init_draw_object(&(card->draw));
    g_game_state.full_deck.cards[*n] = card;
    (*n)++;
}

static void ch_make_deck(int kind)
{
    int n = 0;
    for (int suit = 0; suit < 4; suit++)
    {
        switch (kind)
        {
            case CH_DECK_CITY:
                for (int rank = CARD_RANK_4; rank <= CARD_RANK_KING; rank++) ch_add_card(&n, rank, suit, CARD_ENHANCEMENT_NONE, CARD_SEAL_NONE);
                for (int rank = CARD_RANK_JACK; rank <= CARD_RANK_KING; rank++) ch_add_card(&n, rank, suit, CARD_ENHANCEMENT_NONE, CARD_SEAL_NONE);
                break;
            case CH_DECK_MAD_WORLD:
                for (int rank = CARD_RANK_2; rank <= CARD_RANK_9; rank++) ch_add_card(&n, rank, suit, CARD_ENHANCEMENT_NONE, CARD_SEAL_NONE);
                break;
            default:
                for (int rank = 0; rank < CARD_RANK_COUNT; rank++)
                {
                    int enhancement = CARD_ENHANCEMENT_NONE, seal = CARD_SEAL_NONE;
                    if (kind == CH_DECK_MEDUSA && rank >= CARD_RANK_JACK && rank <= CARD_RANK_KING) enhancement = CARD_ENHANCEMENT_STONE;
                    if (kind == CH_DECK_FRAGILE) enhancement = CARD_ENHANCEMENT_GLASS;
                    if (kind == CH_DECK_DOUBLE) seal = CARD_SEAL_RED;
                    ch_add_card(&n, rank, suit, enhancement, seal);
                }
                break;
        }
    }
    g_game_state.all_cards.card_count = n;
    g_game_state.full_deck.card_count = n;
}

static void ch_add_joker(int type, bool negative, bool eternal, bool pinned)
{
    struct Joker joker;
    memset(&joker, 0, sizeof(joker));
    joker.type = type;
    joker.edition = negative ? CARD_EDITION_NEGATIVE : CARD_EDITION_BASE;
    game_init_joker(&joker);
    joker.stickers = (eternal ? STICKER_ETERNAL : 0) | (pinned ? STICKER_PINNED : 0);
    game_add_joker(&joker);
    profile_discover_joker(type);
}

void game_challenge_setup_run()
{
    const struct ChallengeDef *c = game_challenge();
    if (!c) return;

    if (c->dollars) g_game_state.wealth = c->dollars - 1;
    if (c->hands) g_game_state.total_hands = c->hands - 1;
    if (c->discards) g_game_state.total_discards = c->discards - 1;
    if (c->hand_size) g_game_state.base_hand_size = c->hand_size - 1;
    if (c->joker_slots) g_game_state.joker_slots = c->joker_slots - 1;

    if (c->deck != CH_DECK_STANDARD) ch_make_deck(c->deck);

    for (int i = 0; i < CH_MAX_JOKERS; i++)
    {
        if (!c->jokers[i].type) continue;
        int copies = (c->jokers[i].type - 1 == JOKER_TYPE_EGG) ? c->egg_count : 1;
        for (int k = 0; k < copies; k++) ch_add_joker(c->jokers[i].type - 1, c->jokers[i].negative, c->jokers[i].eternal, c->jokers[i].pinned);
    }
    for (int i = 0; i < 2; i++)
    {
        if (c->tarots[i]) game_add_starting_tarot(c->tarots[i] - 1);
    }
    for (int i = 0; i < 2; i++)
    {
        if (c->vouchers[i]) game_voucher_redeem(c->vouchers[i] - 1);
    }
}

void game_start_new_challenge(int index)
{
    if (index < 0 || index >= profile_get_challenges_unlocked()) return;
    g_new_run_challenge = CLAMP(index, 0, CHALLENGE_COUNT - 1) + 1;
    g_new_run_deck_type = DECK_TYPE_CHALLENGE;
    g_new_run_stake = 1;
    game_init_logic();
    event_init();
    save_write_autosave();
}

void profile_mark_challenge_won(int index)
{
    if (index < 0 || index >= CHALLENGE_COUNT) return;
    g_profile.challenges_done |= 1u << index;
    profile_save();
}

// Description lines shown in the Play panel (Spanish, CP437 escapes)
static int ch_line(char lines[][256], int n, int max, const char *fmt, const char *a)
{
    if (n >= max) return n;
    snprintf(lines[n], 256, fmt, a);
    return n + 1;
}

int game_challenge_describe(int index, char lines[][256], int max)
{
    const struct ChallengeDef *c = &g_challenges[CLAMP(index, 0, CHALLENGE_COUNT - 1)];
    char tmp[200];
    int n = 0;

    if ((c->rules & (CH_RULE_NO_REWARD_SMALL | CH_RULE_NO_REWARD_BIG | CH_RULE_NO_REWARD_BOSS)) == (CH_RULE_NO_REWARD_SMALL | CH_RULE_NO_REWARD_BIG | CH_RULE_NO_REWARD_BOSS))
        n = ch_line(lines, n, max, "%s", "No Blind gives money");
    else if ((c->rules & (CH_RULE_NO_REWARD_SMALL | CH_RULE_NO_REWARD_BIG)) == (CH_RULE_NO_REWARD_SMALL | CH_RULE_NO_REWARD_BIG))
        n = ch_line(lines, n, max, "%s", "Small and Big Blinds give no money");
    if (c->rules & CH_RULE_NO_HAND_MONEY) n = ch_line(lines, n, max, "%s", "Extra hands give no money");
    if (c->rules & CH_RULE_NO_INTEREST) n = ch_line(lines, n, max, "%s", "Earn no Interest");
    if (c->rules & CH_RULE_CHIPS_CAP) n = ch_line(lines, n, max, "%s", "Chips can't exceed your money");
    if (c->flipped_cards) { snprintf(tmp, 200, T("1 in %d cards drawn face down"), c->flipped_cards); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->hand_size_per_dollar) { snprintf(tmp, 200, T("-1 hand size per $%d you have"), c->hand_size_per_dollar); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->rules & CH_RULE_ALL_ETERNAL) n = ch_line(lines, n, max, "%s", "All Jokers are Eternal");
    if (c->rules & CH_RULE_DEBUFF_PLAYED) n = ch_line(lines, n, max, "%s", "Scored cards are debuffed");
    if (c->eternal_ante) { snprintf(tmp, 200, T("After defeating Ante %d boss, all Jokers are Eternal"), c->eternal_ante); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->slots_ante) { snprintf(tmp, 200, T("After defeating Ante %d boss, Joker slots set to 0"), c->slots_ante); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->rules & CH_RULE_INFLATION) n = ch_line(lines, n, max, "%s", "Each purchase raises prices by $1");
    if (c->rules & CH_RULE_NO_SHOP_JOKERS) n = ch_line(lines, n, max, "%s", "No Jokers appear in the shop");
    if (c->discard_cost) { snprintf(tmp, 200, T("Each discard costs $%d"), c->discard_cost); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->dollars) { snprintf(tmp, 200, T("Starting money: $%d"), c->dollars - 1); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->hands) { snprintf(tmp, 200, T("Hands: %d"), c->hands - 1); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->discards) { snprintf(tmp, 200, T("Discards: %d"), c->discards - 1); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->hand_size) { snprintf(tmp, 200, T("Hand size: %d"), c->hand_size - 1); n = ch_line(lines, n, max, "%s", tmp); }
    if (c->joker_slots) { snprintf(tmp, 200, T("Joker slots: %d"), c->joker_slots - 1); n = ch_line(lines, n, max, "%s", tmp); }

    for (int i = 0; i < CH_MAX_JOKERS; i++)
    {
        if (!c->jokers[i].type) continue;
        int type = c->jokers[i].type - 1;
        if (type == JOKER_TYPE_EGG) snprintf(tmp, 200, T("Start with: %d %s"), c->egg_count, T(g_joker_types[type].name));
        else snprintf(tmp, 200, T("Start with: %s%s%s"), T(g_joker_types[type].name), c->jokers[i].eternal ? T(" (eternal)") : "", c->jokers[i].negative ? T(" (negative)") : "");
        n = ch_line(lines, n, max, "%s", tmp);
    }
    for (int i = 0; i < 2; i++)
    {
        if (c->tarots[i]) { snprintf(tmp, 200, T("Start with: %s"), T(g_tarot_types[c->tarots[i] - 1].name)); n = ch_line(lines, n, max, "%s", tmp); }
    }
    for (int i = 0; i < 2; i++)
    {
        if (c->vouchers[i]) { snprintf(tmp, 200, T("Starting voucher: %s"), T(g_voucher_types[c->vouchers[i] - 1].name)); n = ch_line(lines, n, max, "%s", tmp); }
    }

    char bans[512];
    bans[0] = 0;
    for (int i = 0; i < CH_MAX_BANS && c->ban_jokers[i]; i++) { strcat(bans, i ? ", " : ""); strcat(bans, T(g_joker_types[c->ban_jokers[i] - 1].name)); }
    for (int i = 0; i < 2 && c->ban_vouchers[i]; i++) { if (bans[0]) strcat(bans, ", "); strcat(bans, T(g_voucher_types[c->ban_vouchers[i] - 1].name)); }
    for (int i = 0; i < 8 && c->ban_tarots[i]; i++) { if (bans[0]) strcat(bans, ", "); strcat(bans, T(g_tarot_types[c->ban_tarots[i] - 1].name)); }
    for (int i = 0; i < 4 && c->ban_spectrals[i]; i++) { if (bans[0]) strcat(bans, ", "); strcat(bans, T(g_spectral_types[c->ban_spectrals[i] - 1].name)); }
    for (int i = 0; i < 3 && c->ban_bosses[i]; i++) { if (bans[0]) strcat(bans, ", "); strcat(bans, T(g_boss_blind_types[c->ban_bosses[i] - 1].name)); }
    if (c->ban_packs[0]) { if (bans[0]) strcat(bans, ", "); strcat(bans, T(c->ban_packs[0] - 1 == BOOSTER_PACK_TYPE_STANDARD ? "Standard Packs" : "Buffoon Packs")); }
    for (int i = 0; i < 8 && c->ban_tags[i]; i++) { if (bans[0]) strcat(bans, ", "); strcat(bans, T(g_blind_tag_types[c->ban_tags[i] - 1].name)); }
    if (bans[0])
    {
        char text[256];
        snprintf(text, 256, T("Banned: %s"), bans);
        n = ch_line(lines, n, max, "%s", text);
    }
    return n;
}
