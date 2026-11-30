#include "global.h"

void game_input_play_button_sfx()
{
    if (input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        audio_play_sfx(AUDIO_SFX_CANCEL);
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP) ||
             input_was_button_pressed(INPUT_BUTTON_DOWN) ||
             input_was_button_pressed(INPUT_BUTTON_LEFT) ||
             input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CROSS) ||
             input_was_button_pressed(INPUT_BUTTON_SQUARE) ||
             input_was_button_pressed(INPUT_BUTTON_TRIANGLE) ||
             input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER) ||
             input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER) ||
             input_was_button_pressed(INPUT_BUTTON_START))
    {
        audio_play_sfx(AUDIO_SFX_BUTTON);
    }
}

void game_input_update_joker(bool no_input)
{
    if (input_was_button_released(INPUT_BUTTON_CROSS) && g_game_state.moving_card)
    {
        g_game_state.moving_card = false;
    }

    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {
            if (g_game_state.highlighted_item < g_game_state.jokers.joker_count - 1)
            {
                if (input_is_button_down(INPUT_BUTTON_CROSS))
                {
                    g_game_state.moving_card = true;
                    g_game_state.cross_pressed = false;
                    automated_event_set(AUTOMATED_EVENT_HAND_CARD_SWAP, 3, g_game_state.highlighted_item, g_game_state.highlighted_item + 1, EVENT_CARD_LOCATION_JOKER);
                }
                else
                {
                    g_game_state.highlighted_item++;
                }
            }
            else
            {
                if (g_game_state.consumables.item_count > 0)
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CONSUMABLES;
                    g_game_state.highlighted_item = 0;
                }
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            if (g_game_state.highlighted_item > 0)
            {
                if (input_is_button_down(INPUT_BUTTON_CROSS))
                {
                    g_game_state.moving_card = true;
                    g_game_state.cross_pressed = false;
                    automated_event_set(AUTOMATED_EVENT_HAND_CARD_SWAP, 3, g_game_state.highlighted_item, g_game_state.highlighted_item - 1, EVENT_CARD_LOCATION_JOKER);
                }
                else
                {
                    g_game_state.highlighted_item--;
                }                
            }
        }
        
        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            g_game_state.cross_pressed = true;
        }

        if (input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER))
        {
            game_sell_joker();
        }

        if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            if (g_game_state.stage == GAME_STAGE_INGAME && g_game_state.sub_stage == GAME_SUBSTAGE_INGAME_PICK_HAND)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
                g_game_state.highlighted_item = 0;
            }
            else if (g_game_state.stage == GAME_STAGE_BLINDS)
            {
                g_game_state.highlighted_item = 0;
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
            }
            else if (g_game_state.stage == GAME_STAGE_SHOP && g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_MAIN)
            {
                g_game_state.highlighted_item = 0;
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
            }
            else if (g_game_state.stage == GAME_STAGE_SHOP && g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_HAND)
            {
                g_game_state.highlighted_item = 0;
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
            }
            else if (g_game_state.stage == GAME_STAGE_SHOP && g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_NO_HAND)
            {
                g_game_state.highlighted_item = game_util_get_first_shop_booster_item_index();
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BOOSTER_ITEMS;
            }
        }
    }
}

void game_input_update_consumables(bool no_input)
{
    if (input_was_button_released(INPUT_BUTTON_CROSS) && g_game_state.moving_card)
    {
        g_game_state.moving_card = false;
    }

    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {        
            if (g_game_state.highlighted_item < g_game_state.consumables.item_count - 1)
            {
                if (input_is_button_down(INPUT_BUTTON_CROSS))
                {
                    g_game_state.moving_card = true;
                    g_game_state.cross_pressed = false;
                    automated_event_set(AUTOMATED_EVENT_HAND_CARD_SWAP, 3, g_game_state.highlighted_item, g_game_state.highlighted_item + 1, EVENT_CARD_LOCATION_CONSUMABLES);
                }
                else
                {
                    g_game_state.highlighted_item++;
                }                
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            if (g_game_state.highlighted_item > 0)
            {
                if (input_is_button_down(INPUT_BUTTON_CROSS))
                {
                    g_game_state.moving_card = true;
                    g_game_state.cross_pressed = false;
                    automated_event_set(AUTOMATED_EVENT_HAND_CARD_SWAP, 3, g_game_state.highlighted_item, g_game_state.highlighted_item - 1, EVENT_CARD_LOCATION_CONSUMABLES);
                }
                else
                {
                    g_game_state.highlighted_item--;
                }                
            }
            else
            {
                if (g_game_state.jokers.joker_count > 0)
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_JOKERS;
                    g_game_state.highlighted_item = g_game_state.jokers.joker_count - 1;
                }
            }
        }
        
        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {                 
            g_game_state.cross_pressed = true;
        }

        if (input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER))
        {
            game_sell_consumable();
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER))
        {
            game_use_consumable();
        }

        if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            if (g_game_state.stage == GAME_STAGE_INGAME && g_game_state.sub_stage == GAME_SUBSTAGE_INGAME_PICK_HAND)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
                g_game_state.highlighted_item = 0;
            }
            else if (g_game_state.stage == GAME_STAGE_BLINDS)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
            }
            else if (g_game_state.stage == GAME_STAGE_SHOP && g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_MAIN)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
            }
        }
    }
}

void game_input_update_hand(bool no_input)
{
    if (input_was_button_released(INPUT_BUTTON_CROSS) && g_game_state.moving_card)
    {
        g_game_state.moving_card = false;
    }

    if (!no_input)
    {
        g_game_state.show_highlighted_card = true;

        if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {        
            if (g_game_state.highlighted_item < g_game_state.hand.card_count - 1)
            {
                if (input_is_button_down(INPUT_BUTTON_CROSS))
                {
                    g_game_state.moving_card = true;
                    g_game_state.cross_pressed = false;
                    automated_event_set(AUTOMATED_EVENT_HAND_CARD_SWAP, 3, g_game_state.highlighted_item, g_game_state.highlighted_item + 1, EVENT_CARD_LOCATION_HAND);
                }
                else
                {
                    g_game_state.highlighted_item++;
                }
                
                event_add_interpolate_value(&(g_game_state.hand.cards[g_game_state.highlighted_item]->draw.white_factor), 1.0f, 0.0f, 20);
                event_add_juice_item(&(g_game_state.hand.cards[g_game_state.highlighted_item]->draw), 0.06f, 14);
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {        
            if (g_game_state.highlighted_item > 0)
            {
                if (input_is_button_down(INPUT_BUTTON_CROSS))
                {
                    g_game_state.moving_card = true;
                    g_game_state.cross_pressed = false;
                    automated_event_set(AUTOMATED_EVENT_HAND_CARD_SWAP, 3, g_game_state.highlighted_item, g_game_state.highlighted_item - 1, EVENT_CARD_LOCATION_HAND);
                }
                else
                {
                    g_game_state.highlighted_item--;
                }
                                
                event_add_interpolate_value(&(g_game_state.hand.cards[g_game_state.highlighted_item]->draw.white_factor), 1.0f, 0.0f, 20);
                event_add_juice_item(&(g_game_state.hand.cards[g_game_state.highlighted_item]->draw), 0.06f, 14);
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
            }
        }

        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            g_game_state.cross_pressed = true;
        }

        if (input_was_button_released(INPUT_BUTTON_CROSS) && g_game_state.cross_pressed)
        {
            g_game_state.cross_pressed = false;
            if (!g_game_state.moving_card)
            {
                if (game_util_is_boss_blind_active(BOSS_BLIND_CERULEAN_BELL) &&
                    g_game_state.hand.cards[g_game_state.highlighted_item] == g_game_state.boss_forced_selected_card &&
                    g_game_state.hand.cards[g_game_state.highlighted_item]->selected)
                {
                    game_set_card_hand_positions();
                    return;
                }
                if (g_game_state.hand.cards[g_game_state.highlighted_item]->selected || 
                    (!g_game_state.hand.cards[g_game_state.highlighted_item]->selected && g_game_state.selected_cards_count < 5))
                {
                    g_game_state.hand.cards[g_game_state.highlighted_item]->selected = !g_game_state.hand.cards[g_game_state.highlighted_item]->selected;
                    event_add_juice_item(&(g_game_state.hand.cards[g_game_state.highlighted_item]->draw), 0.3f, 24);
                    if (g_game_state.hand.cards[g_game_state.highlighted_item]->selected)
                    {
                        g_game_state.selected_cards_count++;
                    }
                    else
                    {
                        g_game_state.selected_cards_count--;
                    }

                    struct Card *cards[5];

                    int current_card = 0;
                    for (int i = 0; i < g_game_state.hand.card_count; i++)
                    {
                        if (g_game_state.hand.cards[i]->selected)
                        {
                            cards[current_card++] = g_game_state.hand.cards[i];
                        }
                    }

                    int scoring_cards[5];
                    int scoring_cards_count = 0;

                    g_game_state.current_poker_hand = game_get_selected_poker_hand(cards, g_game_state.selected_cards_count, scoring_cards, &scoring_cards_count);
                    if (g_game_state.current_poker_hand == GAME_POKER_HAND_NONE)
                    {
                        g_game_state.current_base_chips = 0;
                        g_game_state.current_base_mult = 0;
                    }
                    else
                    {
                        g_game_state.current_base_chips = game_challenge_cap_chips(g_game_state.poker_hand_base_chips[g_game_state.current_poker_hand]);
                        g_game_state.current_base_mult = g_game_state.poker_hand_base_mult[g_game_state.current_poker_hand];
                    }
                }

                game_set_card_hand_positions();
            }
        }
        else if (input_was_button_released(INPUT_BUTTON_TRIANGLE))
        {
            if (g_game_state.stage == GAME_STAGE_INGAME)
            {
                game_discard_selected_cards();
            }
            else if (g_game_state.stage == GAME_STAGE_SHOP && g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_HAND)
            {
                g_game_state.highlighted_item = 0;
                game_go_to_stage(GAME_STAGE_SHOP, GAME_SUBSTAGE_SHOP_MAIN);
            }
        }
        else if (input_was_button_released(INPUT_BUTTON_SQUARE))
        {
            if (g_game_state.stage == GAME_STAGE_INGAME)
            {
                if (game_util_can_play_selected_hand())
                {
                    g_game_state.highlighted_item = 0;
                    automated_event_set(AUTOMATED_EVENT_SCORE, 0);
                    g_game_state.current_hands--;
                }
            }
        }
        else if (input_was_button_released(INPUT_BUTTON_CIRCLE))
        {            
            for (int i = 0; i < g_game_state.hand.card_count; i++)
            {
                g_game_state.hand.cards[i]->selected =
                    game_util_is_boss_blind_active(BOSS_BLIND_CERULEAN_BELL) &&
                    g_game_state.hand.cards[i] == g_game_state.boss_forced_selected_card;
            }
            g_game_state.selected_cards_count =
                game_util_is_boss_blind_active(BOSS_BLIND_CERULEAN_BELL) &&
                g_game_state.boss_forced_selected_card != NULL ? 1 : 0;
            if (g_game_state.selected_cards_count == 0)
            {
                g_game_state.current_poker_hand = GAME_POKER_HAND_NONE;
                g_game_state.current_base_chips = 0;
                g_game_state.current_base_mult = 0;
            }
            else
            {
                struct Card *cards[5];
                cards[0] = g_game_state.boss_forced_selected_card;
                int scoring_cards[5];
                int scoring_cards_count = 0;
                g_game_state.current_poker_hand = game_get_selected_poker_hand(cards, 1, scoring_cards, &scoring_cards_count);
                g_game_state.current_base_chips = game_challenge_cap_chips(g_game_state.poker_hand_base_chips[g_game_state.current_poker_hand]);
                g_game_state.current_base_mult = g_game_state.poker_hand_base_mult[g_game_state.current_poker_hand];
            }
            g_game_state.highlighted_item = 0;
            game_set_card_hand_positions();
        }

        if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            if (g_game_state.jokers.joker_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_JOKERS;
                g_game_state.highlighted_item = 0;
            }
            else if (g_game_state.consumables.item_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CONSUMABLES;
                g_game_state.highlighted_item = 0;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            if (g_game_state.stage == GAME_STAGE_INGAME)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SORT_HAND_RANK;
                g_game_state.highlighted_item = 0;
            }
            else if(g_game_state.stage == GAME_STAGE_SHOP && g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_HAND)
            {
                g_game_state.highlighted_item = game_util_get_first_shop_booster_item_index();
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BOOSTER_ITEMS;
            }
        }
    }
    else
    {
        g_game_state.show_highlighted_card = false;
    }
}

void game_input_update_blind(bool no_input)
{
    if (!no_input)
    {
        if (g_game_state.blind_tag_description_open)
        {
            if (input_was_button_pressed(INPUT_BUTTON_CROSS) ||
                input_was_button_pressed(INPUT_BUTTON_CIRCLE))
            {
                g_game_state.blind_tag_description_open = false;
                audio_play_sfx(AUDIO_SFX_CANCEL);
            }
            return;
        }

        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            if (g_game_state.blind_focused_action == BLIND_ACTION_SKIP &&
                g_game_state.blind != GAME_BLIND_BOSS)
            {
                game_skip_current_blind();
                audio_play_sfx(AUDIO_SFX_BUTTON);
            }
            else if (g_game_state.blind_focused_action == BLIND_ACTION_TAG &&
                     g_game_state.blind != GAME_BLIND_BOSS)
            {
                g_game_state.blind_tag_description_open = true;
                audio_play_sfx(AUDIO_SFX_BUTTON);
            }
            else if (g_game_state.blind_focused_action == BLIND_ACTION_REROLL)
            {
                if (game_reroll_boss_blind())
                {
                    audio_play_sfx(AUDIO_SFX_COIN);
                    if (!game_boss_reroll_available()) g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
                }
                else
                {
                    audio_play_sfx(AUDIO_SFX_CANCEL);
                }
            }
            else
            {
                automated_event_push(AUTOMATED_EVENT_SELECT_BLIND, 0);
            }
        }

        if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            if (g_game_state.blind_focused_action != BLIND_ACTION_SELECT)
            {
                g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
            else if (g_game_state.jokers.joker_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_JOKERS;
                g_game_state.highlighted_item = 0;
            }
            else if (g_game_state.consumables.item_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CONSUMABLES;
                g_game_state.highlighted_item = 0;
            }
        }

        if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            if (g_game_state.blind != GAME_BLIND_BOSS)
            {
                g_game_state.blind_focused_action = BLIND_ACTION_TAG;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
            else if (game_boss_reroll_available())
            {
                g_game_state.blind_focused_action = BLIND_ACTION_REROLL;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
        }

        if (g_game_state.blind_focused_action == BLIND_ACTION_REROLL &&
            (input_was_button_pressed(INPUT_BUTTON_LEFT) || input_was_button_pressed(INPUT_BUTTON_RIGHT)))
        {
            g_game_state.blind_focused_action = BLIND_ACTION_SELECT;
        }

        if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {
            if (g_game_state.blind_focused_action == BLIND_ACTION_TAG)
            {
                g_game_state.blind_focused_action = BLIND_ACTION_SKIP;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
            else if (g_game_state.blind_focused_action == BLIND_ACTION_SKIP)
            {
                g_game_state.blind_focused_action = BLIND_ACTION_TAG;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            if (g_game_state.blind_focused_action == BLIND_ACTION_TAG)
            {
                g_game_state.blind_focused_action = BLIND_ACTION_SKIP;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
            else if (g_game_state.blind_focused_action == BLIND_ACTION_SKIP)
            {
                g_game_state.blind_focused_action = BLIND_ACTION_TAG;
                audio_play_sfx(AUDIO_SFX_HIGHLIGHT);
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
            }
        }
    }
}

void game_input_update_cash_out(bool no_input)
{
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            g_game_state.wealth += g_game_state.cash_out_value;

            game_go_to_stage(GAME_STAGE_SHOP, GAME_SUBSTAGE_SHOP_MAIN);
        }
    }
}

void game_input_update_sort_rank(bool no_input)
{
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            g_game_state.sort_criteria = SORT_CRITERIA_RANK;
            automated_event_set(AUTOMATED_EVENT_SORT_HAND, 0);
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SORT_HAND_SUIT;
        }
        else if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND_PLAY;
        }
    }
}

void game_input_update_sort_suit(bool no_input)
{
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            g_game_state.sort_criteria = SORT_CRITERIA_SUIT;
            automated_event_set(AUTOMATED_EVENT_SORT_HAND, 0);
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SORT_HAND_RANK;
        }
        else if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND_DISCARD;
        }
    }
}

void game_input_update_shop_next_round(bool no_input)
{
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            g_shop_exit = 1;
            game_shop_leave_jokers();
        }

        if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_REROLL;
        }
        else if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            if (g_game_state.jokers.joker_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_JOKERS;
            }
            else if (g_game_state.consumables.item_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CONSUMABLES;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {
            if (g_game_state.shop.item_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_SINGLES;
                g_game_state.highlighted_item = game_util_get_first_shop_single_index();
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
        }
    }
}

void game_input_update_shop_reroll(bool no_input)
{
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
        }
        else if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            if (g_game_state.shop.booster_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_BOOSTERS;
                g_game_state.highlighted_item = game_util_get_first_shop_booster_index();
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT) && g_game_state.shop.item_count > 0)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_SINGLES;
            g_game_state.highlighted_item = game_util_get_first_shop_single_index();
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
        }

        if (input_was_button_pressed(INPUT_BUTTON_CROSS))
        {
            game_shop_reroll();
        }
    }
}

void game_input_update_shop_singles(bool no_input)
{
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            if (g_game_state.jokers.joker_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_JOKERS;
                g_game_state.highlighted_item = 0;
            }
            else if (g_game_state.consumables.item_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CONSUMABLES;
                g_game_state.highlighted_item = 0;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_DOWN))
        {
            if (g_game_state.shop.booster_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_BOOSTERS;
                g_game_state.highlighted_item = game_util_get_first_shop_booster_index();
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {        
            if (g_game_state.highlighted_item < game_shop_item_total() - 1)
            {
                do
                {
                    g_game_state.highlighted_item++;
                } while (!g_game_state.shop.items[g_game_state.highlighted_item].available && g_game_state.highlighted_item < game_shop_item_total() - 1);

                if (!g_game_state.shop.items[g_game_state.highlighted_item].available)
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
                }
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            if (g_game_state.highlighted_item > 0)
            {
                do
                {
                    g_game_state.highlighted_item--;
                } while (!g_game_state.shop.items[g_game_state.highlighted_item].available && g_game_state.highlighted_item > 0);

                if (!g_game_state.shop.items[g_game_state.highlighted_item].available)
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
                }
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
            }
        }

        if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER))
        {
            game_shop_buy_highlighted_item(false);
        }

        if (input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER))
        {
            game_shop_buy_highlighted_item(true);
        }
    }
}

void game_input_update_shop_voucher(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_BOOSTERS;
        g_game_state.highlighted_item = 0;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_REROLL;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER))
    {
        game_buy_voucher();
    }
}

void game_input_update_shop_boosters(bool no_input)
{
    if (!no_input && g_game_state.voucher_available && g_game_state.highlighted_item == 0 && input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_VOUCHER;
        return;
    }
    if (!no_input)
    {
        if (input_was_button_pressed(INPUT_BUTTON_UP))
        {
            if (g_game_state.shop.item_count > 0)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_SINGLES;
                g_game_state.highlighted_item = game_util_get_first_shop_item_index();
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
                g_game_state.highlighted_item = 0;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
        {        
            if (g_game_state.highlighted_item < game_shop_booster_total() - 1)
            {
                int last_hightlighted_item = g_game_state.highlighted_item;
                do
                {
                    g_game_state.highlighted_item++;
                } while (!g_game_state.shop.boosters[g_game_state.highlighted_item].available && g_game_state.highlighted_item < game_shop_booster_total() - 1);

                if (!g_game_state.shop.boosters[g_game_state.highlighted_item].available)
                {
                    g_game_state.highlighted_item = last_hightlighted_item;
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
                }
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
            }
        }
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
        {
            if (g_game_state.highlighted_item > 0)
            {
                int last_hightlighted_item = g_game_state.highlighted_item;
                do
                {
                    g_game_state.highlighted_item--;
                } while (!g_game_state.shop.boosters[g_game_state.highlighted_item].available && g_game_state.highlighted_item > 0);

                if (!g_game_state.shop.boosters[g_game_state.highlighted_item].available)
                {
                    g_game_state.highlighted_item = last_hightlighted_item;
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
                }
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
            }
        }

        if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER))
        {
            game_buy_booster();
        }
    }
}

void game_input_update_booster_items(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        if (g_game_state.highlighted_item < g_game_state.shop.booster_total_items - 1)
        {
            int last_hightlighted_item = g_game_state.highlighted_item;
            do
            {
                g_game_state.highlighted_item++;
            } while (!g_game_state.shop.booster_items[g_game_state.highlighted_item].available && g_game_state.highlighted_item < g_game_state.shop.booster_total_items - 1);

            if (!g_game_state.shop.booster_items[g_game_state.highlighted_item].available)
            {
                g_game_state.highlighted_item = last_hightlighted_item;
            }
        }
        else
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        if (g_game_state.highlighted_item > 0)
        {
            int last_hightlighted_item = g_game_state.highlighted_item;
            do
            {
                g_game_state.highlighted_item--;
            } while (!g_game_state.shop.booster_items[g_game_state.highlighted_item].available && g_game_state.highlighted_item > 0);

            if (!g_game_state.shop.booster_items[g_game_state.highlighted_item].available)
            {
                g_game_state.highlighted_item = last_hightlighted_item;
            }
        }
        else
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        if (g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_HAND)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
        }
        else
        {
            if (g_game_state.jokers.joker_count > 0)
            {
                g_game_state.highlighted_item = 0;
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_JOKERS;
            }
            else if (g_game_state.consumables.item_count > 0)
            {
                g_game_state.highlighted_item = 0;
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_CONSUMABLES;
            }
        }
    }

    if (input_was_button_pressed(INPUT_BUTTON_TRIANGLE))
    {
        for (int j = 0; j < g_game_state.jokers.joker_count; j++)
        {
            if (game_util_get_real_joker_type(j) == JOKER_TYPE_RED_CARD)
            {
                g_game_state.jokers.jokers[j].param1 += 3;
                event_add_pop_joker(j, 30);
            }
        }
        g_game_state.highlighted_item = 0;
        game_go_to_stage(GAME_STAGE_SHOP, GAME_SUBSTAGE_SHOP_MAIN);
    }

    if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER))
    {
        game_use_booster_item();
    }
}

void game_input_update_hand_play(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        if (game_util_can_play_selected_hand())
        {
            g_game_state.highlighted_item = 0;
            automated_event_set(AUTOMATED_EVENT_SCORE, 0);
            g_game_state.current_hands--;
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SORT_HAND_RANK;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
    }
}

void game_input_update_hand_discard(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        game_discard_selected_cards();
    }
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SORT_HAND_SUIT;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
    }
}

static void game_input_update_end_panel(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_LEFT) || input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_game_state.highlighted_item = g_game_state.highlighted_item == 0 ? 1 : 0;
    }

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        int deck = CLAMP(g_game_state.deck_type, 0, DECK_TYPE_COUNT - 1);
        int stake = game_stake();
        int challenge = g_game_state.challenge;
        bool new_game = g_game_state.highlighted_item == 0;
        game_show_title_menu();
        g_play_info_valid = save_peek_autosave(&g_play_info);
        if (new_game)
        {
            g_panel_deck = deck;
            g_panel_stake = CLAMP(stake, 1, profile_get_deck_max_stake(deck));
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PLAY_PANEL;
            g_game_state.highlighted_item = 0;
            if (challenge > 0)
            {
                g_panel_challenge = challenge - 1;
                g_panel_challenge_scroll = CLAMP(g_panel_challenge - CH_ROWS + 1, 0, CHALLENGE_COUNT - CH_ROWS);
                g_game_state.highlighted_item = 2;
            }
        }
    }
}

void game_input_update_you_win_panel(bool no_input)
{
    game_input_update_end_panel(no_input);
}

void game_input_update_game_over_panel(bool no_input)
{
    game_input_update_end_panel(no_input);
}

void game_input_update_deck(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {        
        game_go_to_stage(g_game_state.stage, GAME_SUBSTAGE_DECK_INFO);
    }

    if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        switch(g_game_state.stage)
        {
            case GAME_STAGE_BLINDS:
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
                break;
            }
            case GAME_STAGE_INGAME:
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
                break;
            }
            case GAME_STAGE_SHOP:
            {
                if (g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_HAND ||
                    g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_BOOSTER_NO_HAND)
                {
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BOOSTER_ITEMS;
                    g_game_state.highlighted_item = game_util_get_first_shop_booster_item_index();
                }
                else
                {
                    if (g_game_state.shop.booster_count > 0)
                    {
                        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_BOOSTERS;
                        g_game_state.highlighted_item = game_util_get_first_shop_booster_index();
                    }
                    else if (g_game_state.shop.item_count > 0)
                    {
                        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_SINGLES;
                        g_game_state.highlighted_item = game_util_get_first_shop_single_index();
                    }
                    else
                    {
                        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
                    }
                }
            }
        }
    }
}

void game_input_update_deck_info_close(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        game_go_back_to_previous_stage();
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        game_util_get_first_deck_info_card(&g_game_state.deck_info.current_card_x, &g_game_state.deck_info.current_card_y);
        if (g_game_state.deck_info.current_card_x > -1 && g_game_state.deck_info.current_card_y > -1)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK_INFO_CARD;
            g_game_state.deck_info.current_card = *(g_game_state.deck_info.cards[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x]);
            g_game_state.deck_info.current_card.draw = g_game_state.deck_info.draw[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x];
        }
    }
}

void game_input_update_deck_info_card(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        if (g_game_state.deck_info.current_card_x > 0)
        {
            g_game_state.deck_info.current_card_x--;
        }
        else
        {
            g_game_state.deck_info.current_card_x = g_game_state.deck_info.card_count[g_game_state.deck_info.current_card_y] - 1;
        }

        g_game_state.deck_info.current_card = *(g_game_state.deck_info.cards[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x]);
        g_game_state.deck_info.current_card.draw = g_game_state.deck_info.draw[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x];
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        if (g_game_state.deck_info.current_card_x < g_game_state.deck_info.card_count[g_game_state.deck_info.current_card_y] - 1)
        {
            g_game_state.deck_info.current_card_x++;
        }
        else
        {
            g_game_state.deck_info.current_card_x = 0;
        }

        g_game_state.deck_info.current_card = *(g_game_state.deck_info.cards[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x]);
        g_game_state.deck_info.current_card.draw = g_game_state.deck_info.draw[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x];
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        int y = g_game_state.deck_info.current_card_y;
        do
        {
            g_game_state.deck_info.current_card_y--;
            if (g_game_state.deck_info.current_card_y < 0)
            {
                g_game_state.deck_info.current_card_y = 3;
            }
        } while (g_game_state.deck_info.card_count[g_game_state.deck_info.current_card_y] == 0);

        if (y != g_game_state.deck_info.current_card_y)
        {
            g_game_state.deck_info.current_card_x = MIN(g_game_state.deck_info.current_card_x, g_game_state.deck_info.card_count[g_game_state.deck_info.current_card_y] - 1);
            g_game_state.deck_info.current_card = *(g_game_state.deck_info.cards[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x]);
            g_game_state.deck_info.current_card.draw = g_game_state.deck_info.draw[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x];
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_DOWN))
    {
        int y = g_game_state.deck_info.current_card_y;
        do
        {
            g_game_state.deck_info.current_card_y++;
            if (g_game_state.deck_info.current_card_y > 3)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_DECK_INFO_CLOSE;
                return;
            }
        } while (g_game_state.deck_info.card_count[g_game_state.deck_info.current_card_y] == 0);
        
        if (y != g_game_state.deck_info.current_card_y)
        {
            g_game_state.deck_info.current_card_x = MIN(g_game_state.deck_info.current_card_x, g_game_state.deck_info.card_count[g_game_state.deck_info.current_card_y] - 1);
            g_game_state.deck_info.current_card = *(g_game_state.deck_info.cards[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x]);
            g_game_state.deck_info.current_card.draw = g_game_state.deck_info.draw[g_game_state.deck_info.current_card_y][g_game_state.deck_info.current_card_x];
        }
    }
}

void game_input_update_deck_info(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER))
    {
        g_game_state.deck_info.partial = !g_game_state.deck_info.partial;
        game_draw_offscreen_deck_info();
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER))
    {
        g_game_state.deck_info.effective = !g_game_state.deck_info.effective;
    }
}

void game_input_update_run_info(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        if (g_left_button == 0)
        {
            game_go_to_stage(g_game_state.stage, GAME_SUBSTAGE_RUN_INFO);
        }
        else
        {
            game_go_to_stage(GAME_STAGE_PAUSE_MENU, 0);
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        g_left_button = 0;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT) && g_left_button == 0)
    {
        g_left_button = 1;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_left_button = 0;
        switch (g_game_state.stage)
        {
            case GAME_STAGE_BLINDS:
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
                break;
            case GAME_STAGE_SHOP:
                if (g_game_state.sub_stage == GAME_SUBSTAGE_SHOP_MAIN)
                {
                    if (g_game_state.shop.booster_count > 0)
                    {
                        g_game_state.highlighted_item = game_util_get_first_shop_booster_index();
                        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_BOOSTERS;
                    }
                    else
                    {
                        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND;
                    }
                }
                else
                {
                    g_game_state.highlighted_item = game_util_get_first_shop_booster_item_index();
                    g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BOOSTER_ITEMS;
                }
                break;
            case GAME_STAGE_INGAME:
                g_game_state.highlighted_item = 0;
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
                break;
        }
    }
}

void game_input_update_pause_menu(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_DOWN))
    {
        g_game_state.highlighted_item = (g_game_state.highlighted_item + 1) % 5;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        if (g_game_state.highlighted_item == 0)
            g_game_state.highlighted_item = 4;
        else
            g_game_state.highlighted_item--;
    }

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        if (g_game_state.highlighted_item == 0) // Continue
        {
            game_go_back_to_previous_stage();
        }
        else if (g_game_state.highlighted_item == 1) // Save
        {
            game_go_back_to_previous_stage();
            run_save_utility();
        }
        else if (g_game_state.highlighted_item == 2) // Save and quit
        {
            save_write_autosave();
            platform_quit();
        }
        else if (g_game_state.highlighted_item == 3) // Settings
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SETTINGS_MENU;
            g_game_state.highlighted_item = 0;
        }
        else if (g_game_state.highlighted_item == 4) // Main Menu
        {
            game_go_back_to_previous_stage();
            save_write_autosave();
            game_show_title_menu();
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_START) || input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        game_go_back_to_previous_stage();
    }
}

void game_input_update_title_menu(bool no_input)
{
    if (no_input) return;

    int highlighted = g_game_state.highlighted_item;
    if (input_was_button_pressed(INPUT_BUTTON_RIGHT)) highlighted = (highlighted + 1) % 4;
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT)) highlighted = (highlighted + 3) % 4;
    g_game_state.highlighted_item = highlighted;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        if (highlighted == 0)
        {
            g_play_info_valid = save_peek_autosave(&g_play_info);
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PLAY_PANEL;
            g_game_state.highlighted_item = g_play_info_valid ? 1 : 0;
        }
        else if (highlighted == 1)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SETTINGS_MENU;
            g_game_state.highlighted_item = 0;
        }
        else if (highlighted == 3)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_COLLECTION;
            g_game_state.highlighted_item = 0;
        }
        else
        {
            platform_quit();
        }
    }
}

void game_input_update_collection(bool no_input)
{
    if (no_input) return;

    int count = collection_count(g_coll_tab);
    int sel = g_game_state.highlighted_item;
    if (sel >= count) sel = count - 1;

    if (input_was_button_pressed(INPUT_BUTTON_RIGHT)) sel = (sel + 1) % count;
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT)) sel = (sel + count - 1) % count;
    else if (input_was_button_pressed(INPUT_BUTTON_DOWN) && sel + COLL_COLS < count) sel += COLL_COLS;
    else if (input_was_button_pressed(INPUT_BUTTON_UP) && sel >= COLL_COLS) sel -= COLL_COLS;
    g_game_state.highlighted_item = sel;

    int tab = g_coll_tab;
    if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER)) tab = (tab + 1) % 5;
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER)) tab = (tab + 4) % 5;
    else if (g_mouse.active && input_was_button_pressed(INPUT_BUTTON_CROSS) &&
        g_mouse.y >= COLL_TAB_Y && g_mouse.y < COLL_TAB_Y + COLL_TAB_H)
    {
        for (int t = 0; t < 5; t++)
            if (g_mouse.x >= COLL_TAB_X(t) && g_mouse.x < COLL_TAB_X(t) + COLL_TAB_W) tab = t;
    }
    if (tab != g_coll_tab)
    {
        g_coll_tab = tab;
        g_game_state.highlighted_item = 0;
    }

    if (input_was_button_pressed(INPUT_BUTTON_CIRCLE) || input_was_button_pressed(INPUT_BUTTON_START))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
        g_game_state.highlighted_item = 3;
    }
}

void game_input_update_deck_select(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_game_state.highlighted_item = (g_game_state.highlighted_item + 1) % DECK_TYPE_COUNT;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        g_game_state.highlighted_item = (g_game_state.highlighted_item + DECK_TYPE_COUNT - 1) % DECK_TYPE_COUNT;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_DOWN))
    {
        g_game_state.highlighted_item = (g_game_state.highlighted_item + 3) % DECK_TYPE_COUNT;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        g_game_state.highlighted_item = (g_game_state.highlighted_item + DECK_TYPE_COUNT - 3) % DECK_TYPE_COUNT;
    }

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        bool unlocked = profile_is_deck_unlocked(g_game_state.highlighted_item);
        if (unlocked)
        {
            game_start_new_run(g_game_state.highlighted_item, 1);
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PLAY_PANEL;
        g_game_state.highlighted_item = 0;
    }
}

void game_input_update_play_panel(bool no_input)
{
    if (no_input) return;

    int tab = g_game_state.highlighted_item;
    if (input_was_button_pressed(INPUT_BUTTON_RIGHT_TRIGGER)) tab = (tab + 1) % 3;
    else if (input_was_button_pressed(INPUT_BUTTON_LEFT_TRIGGER)) tab = (tab + 2) % 3;
    if (tab == 0)
    {
        if (input_was_button_pressed(INPUT_BUTTON_RIGHT)) g_panel_deck = (g_panel_deck + 1) % DECK_TYPE_COUNT;
        else if (input_was_button_pressed(INPUT_BUTTON_LEFT)) g_panel_deck = (g_panel_deck + DECK_TYPE_COUNT - 1) % DECK_TYPE_COUNT;

        int max_stake = profile_get_deck_max_stake(g_panel_deck);
        if (input_was_button_pressed(INPUT_BUTTON_UP)) g_panel_stake = g_panel_stake >= max_stake ? 1 : g_panel_stake + 1;
        else if (input_was_button_pressed(INPUT_BUTTON_DOWN)) g_panel_stake = g_panel_stake <= 1 ? max_stake : g_panel_stake - 1;
        g_panel_stake = CLAMP(g_panel_stake, 1, max_stake);
    }
    else if (tab == 2)
    {
        if (profile_get_challenges_unlocked() == 0) { }
        else if (input_was_button_pressed(INPUT_BUTTON_DOWN)) g_panel_challenge = (g_panel_challenge + 1) % CHALLENGE_COUNT;
        else if (input_was_button_pressed(INPUT_BUTTON_UP)) g_panel_challenge = (g_panel_challenge + CHALLENGE_COUNT - 1) % CHALLENGE_COUNT;
        if (g_panel_challenge < g_panel_challenge_scroll) g_panel_challenge_scroll = g_panel_challenge;
        if (g_panel_challenge >= g_panel_challenge_scroll + CH_ROWS) g_panel_challenge_scroll = g_panel_challenge - CH_ROWS + 1;
    }
    else
    {
        if (input_was_button_pressed(INPUT_BUTTON_RIGHT) || input_was_button_pressed(INPUT_BUTTON_LEFT)) tab = 0;
    }
    g_game_state.highlighted_item = tab;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        bool on_arrow_left = g_mouse.active && g_mouse.x >= PANEL_ARROW_LX && g_mouse.x <= PANEL_ARROW_LX + PANEL_ARROW_W &&
            g_mouse.y >= PANEL_ARROW_Y && g_mouse.y <= PANEL_ARROW_Y + PANEL_ARROW_H + 2.0f;
        bool on_arrow_right = g_mouse.active && g_mouse.x >= PANEL_ARROW_RX && g_mouse.x <= PANEL_ARROW_RX + PANEL_ARROW_W &&
            g_mouse.y >= PANEL_ARROW_Y && g_mouse.y <= PANEL_ARROW_Y + PANEL_ARROW_H + 2.0f;

        if (tab == 0 && on_arrow_left) g_panel_deck = (g_panel_deck + DECK_TYPE_COUNT - 1) % DECK_TYPE_COUNT;
        else if (tab == 0 && on_arrow_right) g_panel_deck = (g_panel_deck + 1) % DECK_TYPE_COUNT;
        else if (tab == 0 && g_mouse.active && g_mouse.x >= 146.0f && g_mouse.x <= 334.0f && g_mouse.y >= 175.0f && g_mouse.y <= 199.0f)
        {
            int max_stake = profile_get_deck_max_stake(g_panel_deck);
            g_panel_stake = g_panel_stake >= max_stake ? 1 : g_panel_stake + 1;
        }
        else if (tab == 2 && g_mouse.active && g_mouse.x >= CH_LIST_X && g_mouse.x <= CH_LIST_X + CH_LIST_W && g_mouse.y >= CH_LIST_Y && g_mouse.y <= CH_LIST_Y + CH_ROW_H * CH_ROWS)
        {
            g_panel_challenge = CLAMP(g_panel_challenge_scroll + (int)((g_mouse.y - CH_LIST_Y - 2.0f) / CH_ROW_H), 0, CHALLENGE_COUNT - 1);
        }
        else if (tab == 2)
        {
            game_start_new_challenge(g_panel_challenge);
        }
        else if (tab == 0)
        {
            if (profile_is_deck_unlocked(g_panel_deck)) game_start_new_run(g_panel_deck, CLAMP(g_panel_stake, 1, profile_get_deck_max_stake(g_panel_deck)));
        }
        else if (g_play_info_valid && save_load_autosave())
        {
            event_init();
            unlock_event(UL_EVT_CONTINUE, 0);
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
        g_game_state.highlighted_item = 0;
    }
}

void game_input_apply_overclock_setting()
{
    if (g_settings.overclock)
    {
        scePowerSetClockFrequency(333, 333, 166);
    }
    else
    {
        scePowerSetClockFrequency(222, 222, 111);
    }
}

void game_input_update_settings_value(int direction)
{
    switch (g_game_state.highlighted_item)
    {
        case 0:
            g_settings.audio = !g_settings.audio;
            break;
        case 1:
            g_settings.music_volume = CLAMP(g_settings.music_volume + direction, 0, 10);
            break;
        case 2:
            g_settings.sfx_volume = CLAMP(g_settings.sfx_volume + direction, 0, 10);
            break;
        case 3:
            g_settings.move_cards = !g_settings.move_cards;
            break;
        case 4:
            g_settings.debug_tools = !g_settings.debug_tools;
            if (!g_settings.debug_tools)
            {
                g_debug_info.force_score_flames = false;
            }
            break;
        case 5:
            g_settings.speed = CLAMP(g_settings.speed + direction, 1, 5);
            break;
        case 6:
            g_settings.ante_score_scaling = CLAMP(g_settings.ante_score_scaling + direction, 1, 3);
            g_game_state.ante_score_scaling = g_settings.ante_score_scaling - 1;
            break;
        case 7:
            g_settings.cursor = (g_settings.cursor + 1) % 3;
            break;
        case 8:
            g_settings.screen = !g_settings.screen;
            graphics_set_screen_mode(g_settings.screen);
            break;
        case 9:
            g_settings.stake_stickers = !g_settings.stake_stickers;
            break;
        case 10:
            lang_set(!g_language);
            profile_save();
            break;
        case 11:
            video_toggle_from_settings();
            break;
        case 12:
            if (g_game_state.stage == GAME_STAGE_TITLE)
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
                g_game_state.highlighted_item = 1;
            }
            else
            {
                g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PAUSE_MENU;
                g_game_state.highlighted_item = 3;
            }
            break;
    }
}

void game_input_update_settings_menu(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_DOWN))
    {
        g_game_state.highlighted_item = (g_game_state.highlighted_item + 1) % 13;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_UP))
    {
        if (g_game_state.highlighted_item == 0)
            g_game_state.highlighted_item = 12;
        else
            g_game_state.highlighted_item--;
    }

    if (input_was_button_pressed(INPUT_BUTTON_LEFT))
    {
        game_input_update_settings_value(-1);
    }
    else if (input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        game_input_update_settings_value(1);
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        game_input_update_settings_value(1);
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        if (g_game_state.stage == GAME_STAGE_TITLE)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
            g_game_state.highlighted_item = 1;
        }
        else
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_PAUSE_MENU;
            g_game_state.highlighted_item = 3;
        }
    }
    else if (input_was_button_pressed(INPUT_BUTTON_START))
    {
        if (g_game_state.stage == GAME_STAGE_TITLE)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_TITLE_MENU;
            g_game_state.highlighted_item = 1;
        }
        else
        {
            game_go_back_to_previous_stage();
        }
    }
}

void game_input_update_run_info_close(bool no_input)
{
    if (no_input) return;

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        game_go_back_to_previous_stage();
    }
}

bool game_input_debug_update_seal()
{
    if (!g_settings.debug_tools) return false;

    if (g_game_state.stage != GAME_STAGE_INGAME ||
        g_game_state.sub_stage != GAME_SUBSTAGE_INGAME_PICK_HAND ||
        g_game_state.hand.card_count <= 0)
    {
        return false;
    }

    if (g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_HAND)
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
        g_game_state.highlighted_item = 0;
    }

    if (g_game_state.highlighted_item < 0 || g_game_state.highlighted_item >= g_game_state.hand.card_count)
    {
        g_game_state.highlighted_item = 0;
    }

    struct Card *card = g_game_state.hand.cards[g_game_state.highlighted_item];
    if (input_was_button_pressed(INPUT_BUTTON_SQUARE))
    {
        card->seal = (card->seal + 1) % CARD_SEAL_COUNT;
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        card->seal = CARD_SEAL_NONE;
    }
    else
    {
        return false;
    }

    event_add_pop_item(&(card->draw), 18);
    event_add_shake_item(&(card->draw), 20);
    audio_play_sfx(AUDIO_SFX_BUTTON);
    return true;
}

bool game_input_debug_update_edition()
{
    if (!g_settings.debug_tools) return false;

    if (g_game_state.stage != GAME_STAGE_INGAME ||
        g_game_state.sub_stage != GAME_SUBSTAGE_INGAME_PICK_HAND ||
        g_game_state.hand.card_count <= 0)
    {
        return false;
    }

    if (g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_HAND)
    {
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_HAND;
        g_game_state.highlighted_item = 0;
    }

    if (g_game_state.highlighted_item < 0 || g_game_state.highlighted_item >= g_game_state.hand.card_count)
    {
        g_game_state.highlighted_item = 0;
    }

    struct Card *card = g_game_state.hand.cards[g_game_state.highlighted_item];
    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        card->edition = (card->edition + 1) % CARD_EDITION_NEGATIVE;
    }
    else
    {
        return false;
    }

    event_add_pop_item(&(card->draw), 18);
    event_add_shake_item(&(card->draw), 20);
    audio_play_sfx(AUDIO_SFX_BUTTON);
    return true;
}

bool game_input_debug_update_decks()
{
    if (!g_settings.debug_tools) return false;
    if (g_game_state.stage != GAME_STAGE_TITLE ||
        g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_DECK_SELECT)
    {
        return false;
    }

    if (input_was_button_pressed(INPUT_BUTTON_CROSS))
    {
        profile_debug_unlock_next_deck_tier();
    }
    else if (input_was_button_pressed(INPUT_BUTTON_CIRCLE))
    {
        profile_debug_lock_all_progress();
        g_game_state.highlighted_item = DECK_TYPE_RED;
    }
    else
    {
        return false;
    }

    audio_play_sfx(AUDIO_SFX_BUTTON);
    return true;
}

bool game_input_debug_update_boss_blind()
{
    if (!g_settings.debug_tools) return false;
    if (g_game_state.stage != GAME_STAGE_BLINDS)
    {
        return false;
    }

    if (input_was_button_pressed(INPUT_BUTTON_START))
    {
        g_game_state.blind = GAME_BLIND_BOSS;
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;

        bool showdown = g_game_state.ante > 0 && g_game_state.ante % 8 == 0;
        do
        {
            g_game_state.boss_blind_type = (g_game_state.boss_blind_type + 1) % BOSS_BLIND_COUNT;
        } while (g_boss_blind_types[g_game_state.boss_blind_type].showdown != showdown ||
                 g_game_state.ante < g_boss_blind_types[g_game_state.boss_blind_type].min_ante);

        audio_play_sfx(AUDIO_SFX_BUTTON);
        return true;
    }

    return false;
}

bool game_input_debug_update_spectral_boosters()
{
    if (!g_settings.debug_tools) return false;
    if (g_game_state.stage != GAME_STAGE_SHOP ||
        g_game_state.sub_stage != GAME_SUBSTAGE_SHOP_MAIN)
    {
        return false;
    }

    if (input_was_button_pressed(INPUT_BUTTON_START))
    {
        for (int i = 0; i < g_game_state.shop.total_boosters; i++)
        {
            g_game_state.shop.boosters[i].available = true;
            g_game_state.shop.boosters[i].booster.type = BOOSTER_PACK_TYPE_SPECTRAL;
            g_game_state.shop.boosters[i].booster.size = BOOSTER_PACK_SIZE_MEGA;
            g_game_state.shop.boosters[i].booster.image = i % BOOSTER_PACK_MAX_IMAGES;
        }
        g_game_state.shop.booster_count = g_game_state.shop.total_boosters;
        game_set_shop_booster_position();
        g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_SHOP_BOOSTERS;
        g_game_state.highlighted_item = game_util_get_first_shop_booster_index();

        audio_play_sfx(AUDIO_SFX_BUTTON);
        return true;
    }

    return false;
}

static void game_input_mouse_update(bool no_input)
{
    if (g_settings.cursor != 0)
    {
        g_mouse.active = false;
        return;
    }

    if (input_was_button_pressed(INPUT_BUTTON_UP) || input_was_button_pressed(INPUT_BUTTON_DOWN) ||
        input_was_button_pressed(INPUT_BUTTON_LEFT) || input_was_button_pressed(INPUT_BUTTON_RIGHT))
    {
        g_mouse.active = false;
    }

    float sx = input_stick_x(), sy = input_stick_y();
    if (sx == 0.0f && sy == 0.0f) return;

    float mag = sqrtf(sx * sx + sy * sy);
    if (mag > 1.0f) mag = 1.0f;
    float speed = 0.8f * mag + 4.2f * mag * mag;
    g_mouse.x = CLAMP(g_mouse.x + sx * speed, 0.0f, SCREEN_WIDTH - 1.0f);
    g_mouse.y = CLAMP(g_mouse.y + sy * speed, 0.0f, SCREEN_HEIGHT - 1.0f);
    g_mouse.active = true;

    if (no_input || g_read_open) return;

    for (int i = g_mouse_hit_count - 1; i >= 0; i--)
    {
        const struct MouseHit *hit = &g_mouse_hits[i];
        if (g_mouse.x < hit->x || g_mouse.x > hit->x + hit->w || g_mouse.y < hit->y || g_mouse.y > hit->y + hit->h) continue;

        if (hit->zone == INPUT_FOCUSED_ZONE_BLIND)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_BLIND;
            g_game_state.blind_focused_action = hit->item;
        }
        else if (hit->zone == INPUT_FOCUSED_ZONE_RUN_INFO)
        {
            g_game_state.input_focused_zone = INPUT_FOCUSED_ZONE_RUN_INFO;
            g_left_button = hit->item;
        }
        else if (hit->zone == INPUT_FOCUSED_ZONE_HAND || hit->zone == INPUT_FOCUSED_ZONE_JOKERS || hit->zone == INPUT_FOCUSED_ZONE_CONSUMABLES ||
                 hit->zone == INPUT_FOCUSED_ZONE_SHOP_SINGLES || hit->zone == INPUT_FOCUSED_ZONE_SHOP_BOOSTERS || hit->zone == INPUT_FOCUSED_ZONE_BOOSTER_ITEMS ||
                 hit->zone == INPUT_FOCUSED_ZONE_TITLE_MENU || hit->zone == INPUT_FOCUSED_ZONE_PLAY_PANEL || hit->zone == INPUT_FOCUSED_ZONE_PAUSE_MENU ||
                 hit->zone == INPUT_FOCUSED_ZONE_SETTINGS_MENU || hit->zone == INPUT_FOCUSED_ZONE_COLLECTION ||
                 hit->zone == INPUT_FOCUSED_ZONE_YOU_WIN_PANEL || hit->zone == INPUT_FOCUSED_ZONE_GAME_OVER_PANEL)
        {
            g_game_state.input_focused_zone = hit->zone;
            g_game_state.highlighted_item = hit->item;
            if (hit->zone == INPUT_FOCUSED_ZONE_HAND) g_game_state.show_highlighted_card = true;
        }
        else
        {
            g_game_state.input_focused_zone = hit->zone;
        }
        break;
    }
}

static void game_input_update_inner(bool no_input)
{
    if (g_shop_exit)
    {
        if (++g_shop_exit > SHOP_EXIT_FRAMES)
        {
            g_shop_exit = 0;
            game_go_to_stage(GAME_STAGE_BLINDS, GAME_SUBSTAGE_BLINDS_DEFAULT);
        }
        return;
    }

    if (g_read_open)
    {
        if (input_was_button_pressed(INPUT_BUTTON_CIRCLE) || input_was_button_pressed(INPUT_BUTTON_CROSS) ||
            input_was_button_pressed(INPUT_BUTTON_SELECT) || input_was_button_pressed(INPUT_BUTTON_START))
        {
            g_read_open = false;
            audio_play_sfx(AUDIO_SFX_CANCEL);
        }
        return;
    }

    game_input_mouse_update(no_input);

    bool over_read_button = g_mouse.active && g_read_btn_valid && g_mouse.x >= g_read_btn_x && g_mouse.x <= g_read_btn_x + 66.0f &&
        g_mouse.y >= g_read_btn_y - 3.0f && g_mouse.y <= g_read_btn_y + 20.0f;

    if (!no_input && g_hint_kind != 0 && (input_was_button_pressed(INPUT_BUTTON_SELECT) || (over_read_button && input_was_button_pressed(INPUT_BUTTON_CROSS))))
    {
        g_read_kind = g_hint_kind;
        g_read_item = g_hint_item;
        g_read_open = true;
        audio_play_sfx(AUDIO_SFX_BUTTON);
        return;
    }

    if (g_settings.debug_tools &&
        input_is_button_down(INPUT_BUTTON_LEFT_TRIGGER) &&
        input_is_button_down(INPUT_BUTTON_RIGHT_TRIGGER) &&
        input_was_button_pressed(INPUT_BUTTON_TRIANGLE))
    {
        g_debug_info.force_score_flames = !g_debug_info.force_score_flames;
        audio_play_sfx(AUDIO_SFX_BUTTON);
        return;
    }

    if (input_is_button_down(INPUT_BUTTON_LEFT_TRIGGER) &&
        input_is_button_down(INPUT_BUTTON_RIGHT_TRIGGER) &&
        (game_input_debug_update_decks() || game_input_debug_update_seal() || game_input_debug_update_edition()
         || game_input_debug_update_boss_blind() || game_input_debug_update_spectral_boosters()
        ))
    {
        return;
    }

    // Start Tusu ile Pause (no_input dahi olsa eger kart vs. animasyonu yoksa)
    if (g_game_state.stage != GAME_STAGE_TITLE &&
        g_game_state.input_focused_zone != INPUT_FOCUSED_ZONE_PAUSE_MENU &&
        g_game_state.stage != GAME_STAGE_PAUSE_MENU)
    {
        if (input_was_button_pressed(INPUT_BUTTON_START))
        {
            audio_play_sfx(AUDIO_SFX_BUTTON);
            game_go_to_stage(GAME_STAGE_PAUSE_MENU, 0);
            return;
        }
    }

    if (no_input) return;

    game_input_play_button_sfx();

    switch(g_game_state.input_focused_zone)
    {
        case INPUT_FOCUSED_ZONE_TITLE_MENU:
            game_input_update_title_menu(no_input);
            break;
        case INPUT_FOCUSED_ZONE_DECK_SELECT:
            game_input_update_deck_select(no_input);
            break;
        case INPUT_FOCUSED_ZONE_PLAY_PANEL:
            game_input_update_play_panel(no_input);
            break;
        case INPUT_FOCUSED_ZONE_HAND:
            game_input_update_hand(no_input);
            break;
        case INPUT_FOCUSED_ZONE_JOKERS:
            game_input_update_joker(no_input);
            break;
        case INPUT_FOCUSED_ZONE_BLIND:
            game_input_update_blind(no_input);
            break;
        case INPUT_FOCUSED_ZONE_CASH_OUT_PANEL:
            game_input_update_cash_out(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SORT_HAND_RANK:
            game_input_update_sort_rank(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SORT_HAND_SUIT:
            game_input_update_sort_suit(no_input);
            break;
        case INPUT_FOCUSED_ZONE_HAND_PLAY:
            game_input_update_hand_play(no_input);
            break;
        case INPUT_FOCUSED_ZONE_HAND_DISCARD:
            game_input_update_hand_discard(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SHOP_NEXT_ROUND:
            game_input_update_shop_next_round(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SHOP_REROLL:
            game_input_update_shop_reroll(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SHOP_SINGLES:
            game_input_update_shop_singles(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SHOP_BOOSTERS:
            game_input_update_shop_boosters(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SHOP_VOUCHER:
            game_input_update_shop_voucher(no_input);
            break;
        case INPUT_FOCUSED_ZONE_CONSUMABLES:
            game_input_update_consumables(no_input);
            break;
        case INPUT_FOCUSED_ZONE_BOOSTER_ITEMS:
            game_input_update_booster_items(no_input);
            break;
        case INPUT_FOCUSED_ZONE_YOU_WIN_PANEL:
            game_input_update_you_win_panel(no_input);
            break;
        case INPUT_FOCUSED_ZONE_GAME_OVER_PANEL:
            game_input_update_game_over_panel(no_input);
            break;
        case INPUT_FOCUSED_ZONE_DECK:
            game_input_update_deck(no_input);
            break;
        case INPUT_FOCUSED_ZONE_DECK_INFO_CLOSE:
            game_input_update_deck_info_close(no_input);
            break;
        case INPUT_FOCUSED_ZONE_DECK_INFO_CARD:
            game_input_update_deck_info_card(no_input);
            break;
        case INPUT_FOCUSED_ZONE_RUN_INFO:
            game_input_update_run_info(no_input);
            break;
        case INPUT_FOCUSED_ZONE_RUN_INFO_CLOSE:
            game_input_update_run_info_close(no_input);
            break;
        case INPUT_FOCUSED_ZONE_PAUSE_MENU:
            game_input_update_pause_menu(no_input);
            break;
        case INPUT_FOCUSED_ZONE_SETTINGS_MENU:
            game_input_update_settings_menu(no_input);
            break;
        case INPUT_FOCUSED_ZONE_COLLECTION:
            game_input_update_collection(no_input);
            break;
        default:
            break;
    }

    if (g_game_state.sub_stage == GAME_SUBSTAGE_DECK_INFO)
    {
        game_input_update_deck_info(no_input);
    }
}

static struct DrawObject *game_input_focused_draw(int zone, int item)
{
    if (item < 0) return NULL;
    switch (zone)
    {
        case INPUT_FOCUSED_ZONE_JOKERS:
            if (item < g_game_state.jokers.joker_count) return &g_game_state.jokers.jokers[item].draw;
            break;
        case INPUT_FOCUSED_ZONE_CONSUMABLES:
            if (item < g_game_state.consumables.item_count)
            {
                int t = g_game_state.consumables.items[item].type;
                return t == ITEM_TYPE_PLANET ? &g_game_state.consumables.items[item].planet.draw :
                    t == ITEM_TYPE_TAROT ? &g_game_state.consumables.items[item].tarot.draw :
                    &g_game_state.consumables.items[item].spectral.draw;
            }
            break;
        case INPUT_FOCUSED_ZONE_SHOP_SINGLES:
            if (item < game_shop_item_total() && g_game_state.shop.items[item].available)
            {
                int t = g_game_state.shop.items[item].type;
                return t == ITEM_TYPE_JOKER ? &g_game_state.shop.items[item].info.joker.draw :
                    t == ITEM_TYPE_PLANET ? &g_game_state.shop.items[item].info.planet.draw :
                    t == ITEM_TYPE_TAROT ? &g_game_state.shop.items[item].info.tarot.draw :
                    &g_game_state.shop.items[item].info.spectral.draw;
            }
            break;
        case INPUT_FOCUSED_ZONE_SHOP_VOUCHER:
            if (g_game_state.voucher_available) return &g_game_state.voucher_draw;
            break;
        case INPUT_FOCUSED_ZONE_SHOP_BOOSTERS:
            if (item < g_game_state.shop.booster_count && g_game_state.shop.boosters[item].available) return &g_game_state.shop.boosters[item].booster.draw;
            break;
        case INPUT_FOCUSED_ZONE_BOOSTER_ITEMS:
            if (item < g_game_state.shop.booster_item_count && g_game_state.shop.booster_items[item].available)
            {
                int t = g_game_state.shop.booster_items[item].type;
                return t == ITEM_TYPE_CARD ? &g_game_state.shop.booster_items[item].info.card.draw :
                    t == ITEM_TYPE_JOKER ? &g_game_state.shop.booster_items[item].info.joker.draw :
                    t == ITEM_TYPE_PLANET ? &g_game_state.shop.booster_items[item].info.planet.draw :
                    t == ITEM_TYPE_TAROT ? &g_game_state.shop.booster_items[item].info.tarot.draw :
                    &g_game_state.shop.booster_items[item].info.spectral.draw;
            }
            break;
    }
    return NULL;
}

void game_input_update(bool no_input)
{
    game_input_update_inner(no_input);

    static int last_zone = -1, last_item = -1;
    int zone = g_game_state.input_focused_zone, item = g_game_state.highlighted_item;
    if ((zone != last_zone || item != last_item) && !g_read_open)
    {
        struct DrawObject *draw = game_input_focused_draw(zone, item);
        if (draw) event_add_juice_item(draw, 0.06f, 14);
    }
    last_zone = zone;
    last_item = item;
}
