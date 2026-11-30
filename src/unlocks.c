enum
{
    UL_STAT = 1, UL_GOLD_HAND, UL_GOLD_SEAL, UL_SEVENS, UL_DECK_SUIT, UL_DECK_ENH, UL_DECK_ENHANCED, UL_CONTINUE,
    UL_MATADOR, UL_CHAD, UL_TROUBADOUR, UL_ANTE, UL_WIN, UL_WIN_ROUNDS, UL_WIN_SLOTS, UL_WIN_NOHAND, UL_CHIPS,
    UL_JACKS, UL_ROYAL, UL_MONEY, UL_HEARTS, UL_TAROTS, UL_PLANETS, UL_POLY
};

struct JokerUnlock
{
    int type;
    int kind;
    double a;
    int b;
    const char *lines[3];
};

static const struct JokerUnlock s_unlocks[] =
{
    { JOKER_TYPE_GOLDEN_TICKET, UL_GOLD_HAND, 0, 0, { "Play a 5 card hand", "that contains only", "#5Gold#- cards" } },
    { JOKER_TYPE_MR_BONES, UL_STAT, 5, CAREER_LOSSES, { "Lose #55#- runs", "(%d/5)", "" } },
    { JOKER_TYPE_ACROBAT, UL_STAT, 200, CAREER_HANDS, { "Play #5200#- hands", "(%d/200)", "" } },
    { JOKER_TYPE_SOCK_AND_BUSKIN, UL_STAT, 300, CAREER_FACE_CARDS, { "Play a total of", "#5300#- face cards", "(%d/300)" } },
    { JOKER_TYPE_SWASHBUCKLER, UL_STAT, 20, CAREER_JOKERS_SOLD, { "Sell a total of", "#520#- Joker cards", "(%d/20)" } },
    { JOKER_TYPE_BURNT_JOKER, UL_STAT, 50, CAREER_CARDS_SOLD, { "Sell a total", "of #550#- cards", "(%d/50)" } },
    { JOKER_TYPE_TROUBADOUR, UL_TROUBADOUR, 5, 0, { "Win #55#- consecutive", "rounds by playing", "only 1 hand" } },
    { JOKER_TYPE_CERTIFICATE, UL_GOLD_SEAL, 0, 0, { "Have a Gold", "playing card with", "a #5Gold Seal#-" } },
    { JOKER_TYPE_SMEARED_JOKER, UL_DECK_ENH, 3, CARD_ENHANCEMENT_WILD, { "Have at least #53#-", "#5Wild Cards#- in", "your deck" } },
    { JOKER_TYPE_GLASS_JOKER, UL_DECK_ENH, 5, CARD_ENHANCEMENT_GLASS, { "Have at least #55#-", "#5Glass Cards#- in", "your deck" } },
    { JOKER_TYPE_DRIVERS_LICENSE, UL_DECK_ENHANCED, 16, 0, { "Enhance #516#- cards", "in your deck", "" } },
    { JOKER_TYPE_ROUGH_GEM, UL_DECK_SUIT, 30, CARD_SUIT_DIAMONDS, { "Have at least #530#-", "cards with #5Diamonds#-", "suit in your deck" } },
    { JOKER_TYPE_BLOODSTONE, UL_DECK_SUIT, 30, CARD_SUIT_HEARTS, { "Have at least #530#-", "cards with #5Hearts#-", "suit in your deck" } },
    { JOKER_TYPE_ARROWHEAD, UL_DECK_SUIT, 30, CARD_SUIT_SPADES, { "Have at least #530#-", "cards with #5Spades#-", "suit in your deck" } },
    { JOKER_TYPE_ONYX_AGATE, UL_DECK_SUIT, 30, CARD_SUIT_CLUBS, { "Have at least #530#-", "cards with #5Clubs#-", "suit in your deck" } },
    { JOKER_TYPE_THROWBACK, UL_CONTINUE, 0, 0, { "Continue a saved run", "from the main menu", "" } },
    { JOKER_TYPE_HANGING_CHAD, UL_CHAD, 0, 0, { "Beat a Boss Blind", "with a #5High Card#-", "" } },
    { JOKER_TYPE_MATADOR, UL_MATADOR, 0, 0, { "Defeat a Boss Blind", "in #51 hand#- without", "using any discards" } },
    { JOKER_TYPE_SHOWMAN, UL_ANTE, 4, 0, { "Reach Ante", "level #54#-", "" } },
    { JOKER_TYPE_FLOWERPOT, UL_ANTE, 8, 0, { "Reach Ante", "level #58#-", "" } },
    { JOKER_TYPE_BLUEPRINT, UL_WIN, 0, 0, { "Win a run", "", "" } },
    { JOKER_TYPE_WEE_JOKER, UL_WIN_ROUNDS, 18, 0, { "Win a run in #518#-", "or fewer rounds", "" } },
    { JOKER_TYPE_MERRY_ANDY, UL_WIN_ROUNDS, 12, 0, { "Win a run in #512#-", "or fewer rounds", "" } },
    { JOKER_TYPE_INVISIBLE_JOKER, UL_WIN_SLOTS, 4, 0, { "Win a run without", "ever having more", "than #54 Jokers#-" } },
    { JOKER_TYPE_THE_DUO, UL_WIN_NOHAND, 0, GAME_POKER_HAND_PAIR, { "Win a run", "without playing", "a #5Pair#-" } },
    { JOKER_TYPE_THE_TRIO, UL_WIN_NOHAND, 0, GAME_POKER_HAND_THREE_OF_A_KIND, { "Win a run", "without playing", "a #5Three of a Kind#-" } },
    { JOKER_TYPE_THE_FAMILY, UL_WIN_NOHAND, 0, GAME_POKER_HAND_FOUR_OF_A_KIND, { "Win a run", "without playing", "a #5Four of a Kind#-" } },
    { JOKER_TYPE_THE_ORDER, UL_WIN_NOHAND, 0, GAME_POKER_HAND_STRAIGHT, { "Win a run", "without playing", "a #5Straight#-" } },
    { JOKER_TYPE_THE_TRIBE, UL_WIN_NOHAND, 0, GAME_POKER_HAND_FLUSH, { "Win a run", "without playing", "a #5Flush#-" } },
    { JOKER_TYPE_OOPS_ALL_6S, UL_CHIPS, 10000.0, 0, { "In one hand,", "earn at least", "#510,000#- chips" } },
    { JOKER_TYPE_THE_IDOL, UL_CHIPS, 1000000.0, 0, { "In one hand,", "earn at least", "#51,000,000#- chips" } },
    { JOKER_TYPE_STUNTMAN, UL_CHIPS, 100000000.0, 0, { "In one hand,", "earn at least", "#5100,000,000#- chips" } },
    { JOKER_TYPE_SEEING_DOUBLE, UL_SEVENS, 0, 0, { "Play a hand", "that contains", "#5four 7 of Clubs#-" } },
    { JOKER_TYPE_HIT_THE_ROAD, UL_JACKS, 0, 0, { "Discard #55#-", "#5Jacks#- at the", "same time" } },
    { JOKER_TYPE_BRAINSTORM, UL_ROYAL, 0, 0, { "Discard a", "#5Royal Flush#-", "" } },
    { JOKER_TYPE_SATELLITE, UL_MONEY, 400, 0, { "Have #5$400#-", "or more", "" } },
    { JOKER_TYPE_SHOOT_THE_MOON, UL_HEARTS, 0, 0, { "Play every #5Heart#-", "in your deck in", "a single round" } },
    { JOKER_TYPE_CARTOMANCER, UL_TAROTS, 0, 0, { "Discover every", "#5Tarot#- card", "" } },
    { JOKER_TYPE_ASTRONOMER, UL_PLANETS, 0, 0, { "Discover every", "#5Planet#- card", "" } },
    { JOKER_TYPE_BOOTSTRAPS, UL_POLY, 2, 0, { "Have at least #52#-", "#5Polychrome#- Jokers", "" } },
};

#define UL_COUNT ((int)(sizeof(s_unlocks) / sizeof(s_unlocks[0])))

static int s_last_hand = 0;
static int s_max_jokers = 0;
static int s_toast[8];
static int s_toast_count = 0;
static int s_toast_timer = 0;

static const struct JokerUnlock *unlock_find(int type)
{
    for (int i = 0; i < UL_COUNT; i++) if (s_unlocks[i].type == type) return &s_unlocks[i];
    return NULL;
}

void unlock_default_mask(uint32_t mask[5])
{
    for (int i = 0; i < 5; i++) mask[i] = 0xFFFFFFFFu;
    for (int i = 0; i < UL_COUNT; i++) mask[s_unlocks[i].type / 32] &= ~(1u << (s_unlocks[i].type % 32));
}

bool profile_joker_unlocked(int type)
{
    if (type < 0 || type >= JOKER_TYPE_COUNT) return false;
    if (g_joker_types[type].rarity == JOKER_RARITY_LEGENDARY) return true;
    return (g_profile.unlocked_jokers[type / 32] >> (type % 32)) & 1;
}

int unlock_get_lines(int type, char out[4][40])
{
    const struct JokerUnlock *u = unlock_find(type);
    if (!u) return 0;
    const char *text[3];
    const char *progress = NULL;
    int count = 0;
    for (int i = 0; i < 3 && u->lines[i][0]; i++)
    {
        if (u->kind == UL_STAT && strstr(u->lines[i], "%d")) progress = u->lines[i];
        else text[count++] = u->lines[i];
    }
    const char *tl[4];
    int m = T_lines(text, count, tl, progress ? 3 : 4);
    int n = 0;
    for (int i = 0; i < m; i++) snprintf(out[n++], 40, "%s", tl[i]);
    if (progress) sprintf(out[n++], progress, (int)MIN(g_profile.career[u->b], (uint32_t)u->a));
    return n;
}

static bool unlock_active()
{
    return g_game_state.challenge == 0;
}

static void unlock_joker(const struct JokerUnlock *u)
{
    if (profile_joker_unlocked(u->type)) return;
    g_profile.unlocked_jokers[u->type / 32] |= 1u << (u->type % 32);
    profile_save();
    if (s_toast_count < 8) s_toast[s_toast_count++] = u->type;
}

static bool unlock_is_face(struct Card *c)
{
    return c->rank >= CARD_RANK_JACK && c->rank <= CARD_RANK_KING;
}

static void unlock_check_deck()
{
    int suits[4] = { 0, 0, 0, 0 }, enh[CARD_ENHANCEMENT_COUNT] = { 0 }, enhanced = 0;
    bool gold_seal = false;
    for (int i = 0; i < g_game_state.full_deck.card_count; i++)
    {
        struct Card *c = g_game_state.full_deck.cards[i];
        suits[c->suit & 3]++;
        enh[c->enhancement % CARD_ENHANCEMENT_COUNT]++;
        if (c->enhancement != CARD_ENHANCEMENT_NONE) enhanced++;
        if (c->enhancement == CARD_ENHANCEMENT_GOLD && c->seal == CARD_SEAL_GOLD) gold_seal = true;
    }
    for (int i = 0; i < UL_COUNT; i++)
    {
        const struct JokerUnlock *u = &s_unlocks[i];
        if (profile_joker_unlocked(u->type)) continue;
        if (u->kind == UL_DECK_SUIT && suits[u->b] >= (int)u->a) unlock_joker(u);
        else if (u->kind == UL_DECK_ENH && enh[u->b] >= (int)u->a) unlock_joker(u);
        else if (u->kind == UL_DECK_ENHANCED && enhanced >= (int)u->a) unlock_joker(u);
        else if (u->kind == UL_GOLD_SEAL && gold_seal) unlock_joker(u);
    }
}

void unlock_run_start()
{
    s_last_hand = 0;
    s_max_jokers = g_game_state.jokers.joker_count;
    s_toast_count = 0;
}

void unlock_update()
{
    static int frame = 0;
    if (g_game_state.stage != GAME_STAGE_INGAME || !unlock_active()) return;
    if (g_game_state.jokers.joker_count > s_max_jokers) s_max_jokers = g_game_state.jokers.joker_count;
    if (++frame % 20) return;

    unlock_check_deck();
    int poly = 0;
    for (int i = 0; i < g_game_state.jokers.joker_count; i++) if (g_game_state.jokers.jokers[i].edition == CARD_EDITION_POLYCHROME) poly++;
    for (int i = 0; i < UL_COUNT; i++)
    {
        const struct JokerUnlock *u = &s_unlocks[i];
        if (profile_joker_unlocked(u->type)) continue;
        if (u->kind == UL_MONEY && g_game_state.wealth >= (int)u->a) unlock_joker(u);
        else if (u->kind == UL_POLY && poly >= (int)u->a) unlock_joker(u);
    }
}

static void unlock_check_stats()
{
    for (int i = 0; i < UL_COUNT; i++)
    {
        const struct JokerUnlock *u = &s_unlocks[i];
        if (u->kind == UL_STAT && g_profile.career[u->b] >= (uint32_t)u->a) unlock_joker(u);
    }
}

static void unlock_check_hearts()
{
    for (int i = 0; i < g_game_state.current_deck.card_count; i++)
    {
        struct Card *c = g_game_state.current_deck.cards[i];
        if (c->enhancement != CARD_ENHANCEMENT_STONE && c->suit == CARD_SUIT_HEARTS) return;
    }
    for (int i = 0; i < g_game_state.hand.card_count; i++)
    {
        struct Card *c = g_game_state.hand.cards[i];
        if (c->enhancement != CARD_ENHANCEMENT_STONE && c->suit == CARD_SUIT_HEARTS) return;
    }
    for (int i = 0; i < UL_COUNT; i++) if (s_unlocks[i].kind == UL_HEARTS) unlock_joker(&s_unlocks[i]);
}

void unlock_event(int evt, double value)
{
    if (!unlock_active()) return;

    switch (evt)
    {
        case UL_EVT_HAND_PLAYED:
        {
            struct CardReferences *p = &g_game_state.played_hand;
            int gold = 0, sevens = 0, faces = 0;
            bool pareidolia = game_util_has_joker_type(JOKER_TYPE_PAREIDOLIA);
            for (int i = 0; i < p->card_count; i++)
            {
                struct Card *c = p->cards[i];
                if (c->enhancement == CARD_ENHANCEMENT_GOLD) gold++;
                if (c->enhancement != CARD_ENHANCEMENT_STONE && c->rank == CARD_RANK_7 && (c->suit == CARD_SUIT_CLUBS || c->enhancement == CARD_ENHANCEMENT_WILD)) sevens++;
                if (unlock_is_face(c) || pareidolia) faces++;
            }
            s_last_hand = g_game_state.current_poker_hand;
            g_profile.career[CAREER_HANDS]++;
            g_profile.career[CAREER_FACE_CARDS] += faces;
            for (int i = 0; i < UL_COUNT; i++)
            {
                const struct JokerUnlock *u = &s_unlocks[i];
                if (u->kind == UL_GOLD_HAND && gold >= 5) unlock_joker(u);
                else if (u->kind == UL_SEVENS && sevens >= 4) unlock_joker(u);
            }
            unlock_check_stats();
            unlock_check_hearts();
            break;
        }
        case UL_EVT_SCORE:
            for (int i = 0; i < UL_COUNT; i++) if (s_unlocks[i].kind == UL_CHIPS && value >= s_unlocks[i].a) unlock_joker(&s_unlocks[i]);
            break;
        case UL_EVT_DISCARD:
        {
            struct Card *cards[5];
            int n = 0, jacks = 0, min_rank = CARD_RANK_ACE;
            for (int i = 0; i < g_game_state.hand.card_count; i++)
            {
                struct Card *c = g_game_state.hand.cards[i];
                if (!c->selected) continue;
                if (c->rank == CARD_RANK_JACK) jacks++;
                if (c->rank < min_rank) min_rank = c->rank;
                if (n < 5) cards[n] = c;
                n++;
            }
            bool royal = false;
            if (n > 0 && n <= 5 && min_rank == CARD_RANK_10)
            {
                int scoring[5], scoring_count = 0;
                royal = game_get_selected_poker_hand(cards, n, scoring, &scoring_count) == GAME_POKER_HAND_STRAIGHT_FLUSH;
            }
            for (int i = 0; i < UL_COUNT; i++)
            {
                const struct JokerUnlock *u = &s_unlocks[i];
                if (u->kind == UL_JACKS && jacks >= 5) unlock_joker(u);
                else if (u->kind == UL_ROYAL && royal) unlock_joker(u);
            }
            break;
        }
        case UL_EVT_ROUND_WON:
        {
            bool boss = g_game_state.blind == GAME_BLIND_BOSS;
            bool one_hand = g_game_state.hands_played_in_round == 1;
            g_profile.career[CAREER_ONE_HAND_STREAK] = one_hand ? g_profile.career[CAREER_ONE_HAND_STREAK] + 1 : 0;
            for (int i = 0; i < UL_COUNT; i++)
            {
                const struct JokerUnlock *u = &s_unlocks[i];
                if (u->kind == UL_MATADOR && boss && one_hand && g_game_state.current_discards == game_util_get_discards()) unlock_joker(u);
                else if (u->kind == UL_CHAD && boss && s_last_hand == GAME_POKER_HAND_HIGH_CARD) unlock_joker(u);
                else if (u->kind == UL_TROUBADOUR && g_profile.career[CAREER_ONE_HAND_STREAK] >= (uint32_t)u->a) unlock_joker(u);
            }
            profile_save();
            break;
        }
        case UL_EVT_ANTE:
            for (int i = 0; i < UL_COUNT; i++) if (s_unlocks[i].kind == UL_ANTE && (int)value == (int)s_unlocks[i].a) unlock_joker(&s_unlocks[i]);
            break;
        case UL_EVT_WIN:
            for (int i = 0; i < UL_COUNT; i++)
            {
                const struct JokerUnlock *u = &s_unlocks[i];
                if (u->kind == UL_WIN) unlock_joker(u);
                else if (u->kind == UL_WIN_ROUNDS && g_game_state.round <= (int)u->a) unlock_joker(u);
                else if (u->kind == UL_WIN_SLOTS && s_max_jokers <= (int)u->a) unlock_joker(u);
                else if (u->kind == UL_WIN_NOHAND && g_game_state.stats.poker_hands_played[u->b] == 0) unlock_joker(u);
            }
            profile_save();
            break;
        case UL_EVT_LOSS:
            g_profile.career[CAREER_LOSSES]++;
            unlock_check_stats();
            profile_save();
            break;
        case UL_EVT_CONTINUE:
            s_max_jokers = g_game_state.jokers.joker_count;
            for (int i = 0; i < UL_COUNT; i++) if (s_unlocks[i].kind == UL_CONTINUE) unlock_joker(&s_unlocks[i]);
            break;
        case UL_EVT_SOLD_JOKER:
            g_profile.career[CAREER_JOKERS_SOLD]++;
            g_profile.career[CAREER_CARDS_SOLD]++;
            unlock_check_stats();
            break;
        case UL_EVT_SOLD_CARD:
            g_profile.career[CAREER_CARDS_SOLD]++;
            unlock_check_stats();
            break;
        case UL_EVT_DISCOVER:
            for (int i = 0; i < UL_COUNT; i++)
            {
                const struct JokerUnlock *u = &s_unlocks[i];
                if (u->kind == UL_TAROTS && g_profile.discovered_tarots == (1u << TAROT_TYPE_COUNT) - 1) unlock_joker(u);
                else if (u->kind == UL_PLANETS && g_profile.discovered_planets == (1u << PLANET_TYPE_COUNT) - 1) unlock_joker(u);
            }
            break;
    }
}

void unlock_draw_toast()
{
    if (s_toast_timer <= 0)
    {
        if (s_toast_count == 0) return;
        s_toast_timer = 180;
    }
    int type = s_toast[0];
    float y = 8.0f;
    if (s_toast_timer < 12) y -= (12 - s_toast_timer) * 4.0f;
    else if (s_toast_timer > 168) y -= (s_toast_timer - 168) * 4.0f;
    char text[64];
    sprintf(text, T(T("Joker unlocked: %s")), T(g_joker_types[type].name));
    float w = graphics_get_text_width(font_small, text, 1.0f) + 24.0f;
    float x = (SCREEN_WIDTH - w) / 2.0f;
    graphics_set_texture(-1, -1);
    graphics_draw_quad(x - 2.0f, y - 2.0f, w + 4.0f, 24.0f, 0, 0, 0, 0, COLOR_WHITE);
    graphics_draw_quad(x, y, w, 20.0f, 0, 0, 0, 0, COLOR_DARK_GREY);
    graphics_draw_text_center(font_small, text, SCREEN_WIDTH / 2.0f, y + 6.0f, 1.0f, COLOR_WHITE);
    if (--s_toast_timer <= 0)
    {
        for (int i = 1; i < s_toast_count; i++) s_toast[i - 1] = s_toast[i];
        s_toast_count--;
    }
}
