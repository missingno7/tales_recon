/* Investment overlay (ov07), in original address order: the shares of fifteen companies. Readability
 * grouping only; no claim of historical source filenames or original object/TU boundaries.
 */

#include "game.h"

#define RETURN_TO_OFFICE 15
#define SHARE_LIMIT 99

/* The buttons of the trade page: x of the box around each. */
#define EXIT_BOX 192
#define BUY_BOX 224
#define SELL_BOX 256
#define UNUSED_BOX 288

/* What the line at the bottom of the trade page says. */
#define SAYS_NOTHING 0
#define NOT_ENOUGH_MONEY 1
#define SHARE_SOLD 2
#define SHARE_BOUGHT 3
#define NOTHING_TO_SELL 4
#define IS_BANKRUPT 5
#define HAS_ALL_SHARES 6

/* The sprites of this overlay. */
#define CALENDAR_SPRITE 0
#define MONEY_SPRITE 2
#define EXIT_SPRITE 3

extern struct Company investment_companies[COMPANIES];
extern unsigned char market_price_history[5][31];
extern char market_update_day;
extern struct TextBlock *invest_company_text;
extern long investment_saved_arc_file;
extern struct Sprite invest_sprites[8];
extern int invest_picture_numbers[8];
extern char invest_has_traded;
extern char invest_digits[11];
char *invest_format_unsigned_decimal();

#define DRAW_BOX(left, top, right, bottom) \
    DRAW_LINE(left, top, right, top); \
    DRAW_LINE(left, bottom, right, bottom); \
    DRAW_LINE(left, top, left, bottom); \
    DRAW_LINE(right, top, right, bottom)
#define SHOW_AND_WAIT_FOR_FIRE() \
    switch_display_buffer(); \
    palette_fade_target = invest_office_palette; \
    fade_palette_to_target(invest_office_palette); \
    do { \
        key = poll_controller_and_keyboard_input(); \
        Delay(5L); \
    } while ((key & FIRE) == 0)

/* Shows the news, then the list of companies with the way back to the office as its sixteenth line. */
invest_run_office_menu()
{
    unsigned char key;
    int is_done;
    int i;
    int cursor_row;
    int first_line;
    int line;
    int unused;
    long main_archive;
    int unused_too;

    unused_too = 0;
    invest_has_traded = 0;
    clear_input_direction_and_fire_state();
    play_sound(NO_SOUND);
    request_disk(1);
    LoadIT(20, archive_image_bitmap);
    DRAW_BACKGROUND();
    for (i = 0; i < 3; i++)
        LoadIT(invest_picture_numbers[i], invest_sprites + i);
    main_archive = arc_file;
    request_disk(1);
    arc_file = Open("DT1:invart.arc", 1005L);
    arc_read_index(arc_file);
    for (i = 3; i < 8; i++)
        LoadIT(invest_picture_numbers[i], invest_sprites + i);
    Close(arc_file);
    arc_file = main_archive;
    arc_read_index(arc_file);
    play_sound(30);
    invest_show_news(invest_sprites, &invest_sprites[MONEY_SPRITE]);
    cursor_row = 0;
    line = 10;
    first_line = 10;
    invest_draw_portfolio_header();
    invest_draw_portfolio_rows(first_line, line);
    switch_display_buffer();
    palette_fade_target = invest_office_palette;
    fade_palette_to_target(invest_office_palette);
    is_done = 0;
    while (is_done == 0) {
        key = poll_controller_and_keyboard_input();
        if (key & FIRE) {
            play_sound(BUTTON_SOUND);
            if (line == RETURN_TO_OFFICE)
                is_done = 1;
            else
                is_done = invest_trade_company_shares(line, invest_sprites);
            invest_draw_portfolio_header();
            invest_draw_portfolio_rows(first_line, line);
            switch_display_buffer();
        } else {
            key &= DIRECTION;
            switch (key) {
            case UP:
                play_sound(BUTTON_SOUND);
                line--;
                line &= 15;
                cursor_row--;
                if (cursor_row < 0) {
                    first_line--;
                    first_line &= 15;
                    cursor_row = 0;
                }
                invest_draw_portfolio_header();
                invest_draw_portfolio_rows(first_line, line);
                switch_display_buffer();
                Delay(10L);
                break;
            case DOWN:
                play_sound(BUTTON_SOUND);
                line++;
                line &= 15;
                cursor_row++;
                if (cursor_row > 5) {
                    first_line++;
                    first_line &= 15;
                    cursor_row = 5;
                }
                invest_draw_portfolio_header();
                invest_draw_portfolio_rows(first_line, line);
                switch_display_buffer();
                Delay(10L);
                break;
            default:
                unused_too = 0;
                break;
            }
        }
    }
    fade_palette_to_black();
    if (invest_has_traded) {
        load_scene_graphic(1);
        draw_text(176, 60, "I'll put that", 1, 0);
        draw_text(176, 76, "order through", 1, 0);
        draw_text(176, 92, " right away,  ", 1, 0);
        draw_text(176, 108, " Mr. McDuck!", 1, 0);
        fade_palette_to_black();
        switch_display_buffer();
        palette_fade_target = invest_trade_confirmation_palette;
        fade_palette_to_target(invest_trade_confirmation_palette);
        if (wait_for_fire_input(50))
            play_sound(BUTTON_SOUND);
    }
    for (i = 0; i < 8; i++)
        FREE_SPRITE(invest_sprites[i]);
}

invest_draw_portfolio_header()
{
    DRAW_BACKGROUND();
    invest_draw_game_day(invest_sprites);
    invest_draw_total_money(&invest_sprites[MONEY_SPRITE]);
    draw_text(100, 8, "STOCK PORTFOLIO", 7, 15);
    draw_text(40, 22, "COMPANY NAME", 1, 7);
    draw_text(196, 22, "PRICE", 1, 7);
    draw_text(244, 22, "SHARES", 1, 7);
}

invest_draw_portfolio_rows(first_line, selected)
int first_line;
int selected;
{
    int i;
    int line;
    int price;
    char unused[16];
    int y;
    unsigned char background;

    y = 40;
    for (i = first_line; i < first_line + 6; i++) {
        line = i & 15;
        background = 0;
        if (line == selected)
            background = 9;
        draw_text(32, y, "                                ", 1, background);
        if (line == RETURN_TO_OFFICE)
            draw_text(32, y, "RETURN TO OFFICE", 15, background);
        else {
            price = invest_calculate_share_price(line);
            draw_decimal_value(248, y, (long)price, 1, background, 1);
            draw_text(32, y, investment_companies[line].name, 1, background);
            draw_decimal_value(280, y, (long)investment_companies[line].shares, 1, background, 1);
        }
        y += 20;
    }
}

/* Buys and sells one share at a time. Returns 1 when the player leaves the investments altogether, by a button
 * that cannot be chosen; else 0. key_is_held starts with what the stack held. */
invest_trade_company_shares(company, sprites)
int company;
struct Sprite *sprites;
{
    char unused_1[72];
    int buy_picture;
    int sell_picture;
    int boxes[4];
    int button;
    int leaves;
    int unused_2;
    int key;
    int unused_3;
    int price;
    int message;
    int must_draw;
    int key_is_held;
    int length;
    char letter[2];

    letter[1] = 0;
    while ((poll_controller_and_keyboard_input() & 128) == 128)
        ;
    buy_picture = 4;
    sell_picture = 7;
    boxes[0] = EXIT_BOX;
    boxes[1] = BUY_BOX;
    boxes[2] = SELL_BOX;
    boxes[3] = UNUSED_BOX;
    button = 0;
    message = SAYS_NOTHING;
    leaves = 0;
    unused_2 = -1;
    unused_3 = 1;
    must_draw = 1;
    DRAW_BACKGROUND();
    investment_saved_arc_file = arc_file;
    request_disk(1);
    arc_file = Open("DT1:invest.arc", 1005L);
    arc_read_index(arc_file);
    invest_company_text = 0;
    invest_company_text = LoadIT(company, invest_company_text);

    while (leaves == 0) {
        key = (unsigned char)poll_controller_and_keyboard_input();
        if (key & 64) {
            leaves = 1;
        } else if (key & FIRE) {
            if (key_is_held == 0) {
                play_sound(BUTTON_SOUND);
                key_is_held = 1;
                switch (button) {
                case 3:
                    leaves = 2;
                    break;
                case 0:
                    leaves = 1;
                    break;
                case 1:
                    buy_picture = 5;
                    if (price == 0) {
                        message = IS_BANKRUPT;
                    } else if (investment_companies[company].shares >= SHARE_LIMIT) {
                        message = HAS_ALL_SHARES;
                    } else if (total_money - price >= 0) {
                        total_money -= price;
                        investment_companies[company].shares++;
                        message = SHARE_BOUGHT;
                        invest_has_traded = 1;
                        key_is_held = 0;
                    } else {
                        message = NOT_ENOUGH_MONEY;
                    }
                    break;
                case 2:
                    sell_picture = 6;
                    if (investment_companies[company].shares > 0) {
                        total_money += price;
                        investment_companies[company].shares--;
                        message = SHARE_SOLD;
                        invest_has_traded = 1;
                        key_is_held = 0;
                    } else {
                        message = NOTHING_TO_SELL;
                    }
                    break;
                default:
                    break;
                }
                must_draw = 1;
            }
        } else {
            key &= DIRECTION;
            switch (key) {
            case LEFT:
                if (key_is_held != 0)
                    break;
                play_sound(BUTTON_SOUND);
                key_is_held = 1;
                button -= 1;
                if (button < 0)
                    button = 2;
                must_draw = 1;
                break;
            case RIGHT:
                if (key_is_held != 0)
                    break;
                key_is_held = 1;
                play_sound(BUTTON_SOUND);
                button += 1;
                if (button > 2)
                    button = 0;
                must_draw = 1;
                break;
            default:
                if (key_is_held != 0)
                    must_draw = 1;
                buy_picture = 4;
                sell_picture = 7;
                message = SAYS_NOTHING;
                key_is_held = 0;
                break;
            }
        }
        if (must_draw != 0) {
            sprites[EXIT_SPRITE].x = 192;
            sprites[EXIT_SPRITE].y = 175;
            draw_masked_sprite(&sprites[EXIT_SPRITE]);
            sprites[buy_picture].x = 224;
            sprites[buy_picture].y = 175;
            draw_masked_sprite(&sprites[buy_picture]);
            sprites[sell_picture].x = 256;
            sprites[sell_picture].y = 175;
            draw_masked_sprite(&sprites[sell_picture]);
            invest_draw_selection_box(boxes[button]);
            length = strlen(&investment_companies[company]);
            draw_text(160 - length * 4, 8, &investment_companies[company], 7, 9);
            invest_draw_game_day(sprites);
            invest_draw_total_money(&sprites[MONEY_SPRITE]);
            draw_text(35, 23, "       COMPANY DESCRIPTION      ", 1, 7);
            invest_draw_company_text(company, 1, 32, 35);
            draw_text(32, 100, " TOTAL MONEY       CHART TYPE  ", 1, 7);
            letter[0] = investment_companies[company].kind + 'A';
            draw_text(224, 113, letter, 1, 0);
            draw_text(96, 113, ".00", 14, 0);
            draw_decimal_value(96, 113, total_money, 14, 0, 1);
            draw_text(32, 127, " PRICE PER SHARE  SHARES OWNED  ", 1, 7);
            draw_decimal_value(232, 140, (long)investment_companies[company].shares, 14, 0, 1);
            draw_text(96, 140, ".00", 1, 0);
            price = invest_calculate_share_price(company);
            draw_decimal_value(96, 140, (long)price, 1, 0, 1);
            switch (message) {
            case NOT_ENOUGH_MONEY:
                draw_text(32, 150, "    NOT ENOUGH MONEY TO BUY     ", 1, 9);
                break;
            case SAYS_NOTHING:
                draw_text(35, 150, "                                ", 0, 0);
                break;
            case SHARE_BOUGHT:
                draw_text(35, 150, "      ONE SHARE PURCHASED       ", 1, 15);
                play_sound(62);
                break;
            case SHARE_SOLD:
                draw_text(35, 150, "         ONE SHARE SOLD         ", 1, 15);
                play_sound(63);
                break;
            case NOTHING_TO_SELL:
                draw_text(35, 150, "        NO SHARES TO SELL       ", 1, 9);
                break;
            case IS_BANKRUPT:
                draw_text(35, 150, "COMPANY BANKRUPT, NO MORE SHARES", 1, 9);
                break;
            case HAS_ALL_SHARES:
                draw_text(35, 150, "       SHARE LIMIT REACHED      ", 1, 9);
                break;
            default:
                break;
            }
            switch_display_buffer();
            DRAW_BACKGROUND();
            must_draw = 0;
        }
    }
    free_text_block(invest_company_text);
    Close(arc_file);
    arc_file = investment_saved_arc_file;
    request_disk(1);
    arc_read_index(arc_file);
    return leaves - 1;
}

invest_draw_game_day(sprite)
struct Sprite *sprite;
{
    int unused1;
    int unused2;

    sprite->x = 8;
    sprite->y = 175;
    draw_masked_sprite(sprite);
    if (game_day < 10)
        draw_decimal_value(18, 182, (long)game_day, 7, 1, 0);
    else
        draw_decimal_value(14, 182, (long)game_day, 7, 1, 0);
}

invest_draw_total_money(sprite)
struct Sprite *sprite;
{
    sprite->x = 40;
    sprite->y = 172;
    draw_masked_sprite(sprite);
    draw_decimal_value(176, 175, total_money, 1, 9, 1);
}

/* The base price by the chart of the kind of company for today; it stays 1 while the chart is above 0. */
invest_calculate_share_price(company)
int company;
{
    int price, base_price, percent;

    base_price = investment_companies[company].base_price;
    percent = market_price_history[investment_companies[company].kind][game_day - 1];
    price = base_price * percent / 100;
    if (price <= 0 && percent > 0)
        price = 1;
    return price;
}

invest_draw_selection_box(box)
int box;
{
    *screen_foreground_pen = 12;
    switch (box) {
    case EXIT_BOX:
        DRAW_BOX(box, 174, box + 25, 194);
        break;
    case BUY_BOX:
        DRAW_BOX(box, 174, box + 24, 194);
        break;
    case SELL_BOX:
        DRAW_BOX(box, 174, box + 24, 194);
        break;
    case UNUSED_BOX:
        DRAW_BOX(box, 172, box + 24, 197);
        break;
    default:
        break;
    }
}

/* A page for each company with news: a price that has changed, or a change the paper expects. */
invest_show_news(calendar, money_panel)
long calendar;
long money_panel;
{
    long unused;
    int unused_too;
    int i;
    char *day;
    char *percent;
    char line[32];
    char day_line[40];
    int key;

    for (i = 0; i < COMPANIES; i++) {
        if (investment_companies[i].event == 0)
            continue;
        investment_saved_arc_file = arc_file;
        request_disk(1);
        arc_file = Open("DT1:invest.arc", 1005L);
        arc_read_index(arc_file);
        invest_company_text = 0;
        invest_company_text = LoadIT(i, invest_company_text);
        switch (investment_companies[i].event) {
        case RISEN:
            invest_draw_news_page(i, calendar, money_panel);
            invest_draw_company_text(i, 2, 32, 35);
            line[0] = 0;
            percent = invest_format_unsigned_decimal((long)investment_companies[i].percent);
            strcat(line, "STOCK IS UP BY ");
            strcat(line, percent);
            strcat(line, "%");
            draw_text(80, 100, line, 14, 0);
            investment_companies[i].event = EVENT_IS_OVER;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        case FALLEN:
            invest_draw_news_page(i, calendar, money_panel);
            invest_draw_company_text(i, 3, 32, 35);
            line[0] = 0;
            percent = invest_format_unsigned_decimal((long)investment_companies[i].percent);
            strcat(line, "STOCK IS DOWN BY ");
            strcat(line, percent);
            strcat(line, "%");
            draw_text(80, 100, line, 14, 0);
            investment_companies[i].event = EVENT_IS_OVER;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        case EXPECTED_RISE:
            invest_draw_news_page(i, calendar, money_panel);
            invest_draw_company_text(i, 2, 32, 35);
            draw_text(48, 100, "MAJOR PRICE CHANGE EXPECTED", 14, 0);
            day_line[0] = 0;
            day = invest_format_unsigned_decimal((long)investment_companies[i].due_day);
            strcat(day_line, "ON OR AROUND DAY ");
            strcat(day_line, day);
            draw_text(56, 110, day_line, 14, 0);
            investment_companies[i].event = EXPECTED_RISE | IS_KNOWN;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        case EXPECTED_FALL:
            invest_draw_news_page(i, calendar, money_panel);
            invest_draw_company_text(i, 3, 32, 35);
            draw_text(48, 100, "MAJOR PRICE CHANGE EXPECTED", 14, 0);
            day_line[0] = 0;
            day = invest_format_unsigned_decimal((long)investment_companies[i].due_day);
            strcat(day_line, "ON OR AROUND DAY ");
            strcat(day_line, day);
            draw_text(56, 110, day_line, 14, 0);
            investment_companies[i].event = EXPECTED_FALL | IS_KNOWN;
            SHOW_AND_WAIT_FOR_FIRE();
            break;
        default:
            break;
        }
        free_text_block(invest_company_text);
        Close(arc_file);
        arc_file = investment_saved_arc_file;
        request_disk(1);
        arc_read_index(arc_file);
    }
}

/* Part 1 is the description of the company, 2 its good and 3 its bad news. */
invest_draw_company_text(unused, part, x, y)
int unused;
int part;
int x;
int y;
{
    int i;
    int lines;
    long unused_too;
    char line[60];
    long text;

    for (i = 0; i < 60; i++)
        line[i] = 0;
    text = invest_company_text->text;
    text = copy_text_line(text, line);
    text = copy_text_line(text, line);
    if (part == 1)
        lines = 6;
    else if (part == 2) {
        for (i = 0; i < 6; i++)
            text = copy_text_line(text, line);
        lines = 2;
    } else if (part == 3) {
        for (i = 0; i < 8; i++)
            text = copy_text_line(text, line);
        lines = 2;
    }
    for (i = 0; i < lines; i++) {
        text = copy_text_line(text, line);
        draw_text(x, y, line, 1, 0);
        y += 10;
    }
}

/* Each new day: an expected event comes true, and a company without news may get one where the chart turns.
 * Whoever is poorer than the rival gets the greater gains and the smaller losses. */
invest_update_daily_market()
{
    int i;
    int chance_to_rise;
    int kind;
    int direction;
    int chance_to_fall;
    int price_before;
    int price;
    int next_direction;
    int days;
    int target;
    int delay;

    for (; market_update_day < game_day;) {
        market_update_day++;
        for (i = 0; i < COMPANIES; i++) {
            if ((investment_companies[i].event & 127) == EXPECTED_RISE) {
                delay = ((int)next_random_number() & 3) * ((difficulty_level >> 1) + 1);
                if (((int)next_random_number() & 255) > 127)
                    delay = -delay;
                if (market_update_day >= (char)investment_companies[i].due_day + delay) {
                    investment_companies[i].event = RISEN;
                    investment_companies[i].base_price +=
                        investment_companies[i].base_price * investment_companies[i].percent / 100;
                    investment_companies[i].event_day = market_update_day;
                }
            }
            if ((investment_companies[i].event & 127) == EXPECTED_FALL) {
                if (market_update_day >= (char)investment_companies[i].due_day) {
                    investment_companies[i].event = FALLEN;
                    investment_companies[i].base_price +=
                        investment_companies[i].base_price * investment_companies[i].percent / 100;
                    investment_companies[i].percent *= -1;
                    investment_companies[i].event_day = market_update_day;
                    if (investment_companies[i].base_price < 0)
                        investment_companies[i].base_price = 0;
                }
            }
        }
        for (i = 0; i < COMPANIES; i++) {
            chance_to_rise = 0;
            chance_to_fall = 0;
            if (investment_companies[i].event == 0) {
                kind = investment_companies[i].kind;
                if (market_update_day < 30) {
                    price_before = market_price_history[kind][market_update_day - 1];
                    price = market_price_history[kind][market_update_day];
                    if (price_before <= price)
                        direction = 1;
                    else
                        direction = -1;
                    days = 0;
                    next_direction = direction;
                    while (days < 15 && market_update_day + days < 31 && direction == next_direction) {
                        if (market_price_history[kind][market_update_day + days - 1] <=
                            market_price_history[kind][market_update_day + days])
                            next_direction = 1;
                        else
                            next_direction = -1;
                        days++;
                    }
                    if (direction != next_direction && next_direction == 1) {
                        chance_to_rise = 5 * (3 - difficulty_level) + (market_update_day >> 2);
                        if (!investment_companies[i].shares)
                            chance_to_rise = chance_to_rise >> 2;
                        if (chance_to_rise > ((int)next_random_number() & 255)) {
                            if (player_banked_cash + total_money <
                                rival_banked_cash + rival_unbanked_treasure_value)
                                target = ((int)next_random_number() & 15) + 110;
                            else
                                target = ((int)next_random_number() & 7) + 105;
                            investment_companies[i].percent =
                                target - market_price_history[kind][market_update_day - 1];
                            investment_companies[i].event = EXPECTED_RISE;
                            investment_companies[i].event_day = market_update_day;
                            investment_companies[i].due_day =
                                (3 - difficulty_level) * 3 + market_update_day + (days >> 1);
                            if (investment_companies[i].due_day > 30)
                                investment_companies[i].due_day = 30;
                        }
                    }
                    if (direction != next_direction && next_direction == -1) {
                        chance_to_fall = 5 * (difficulty_level + 1) + (market_update_day >> 2);
                        if (!investment_companies[i].shares)
                            chance_to_fall = chance_to_fall >> 2;
                        if (chance_to_fall > ((int)next_random_number() & 255)) {
                            if (player_banked_cash + total_money <
                                rival_banked_cash + rival_unbanked_treasure_value)
                                target = ((int)next_random_number() & 7) + 5;
                            else
                                target = ((int)next_random_number() & 15) + 10;
                            investment_companies[i].percent =
                                -(market_price_history[kind][market_update_day - 1] + target);
                            investment_companies[i].event = EXPECTED_FALL;
                            investment_companies[i].event_day = market_update_day;
                            investment_companies[i].due_day =
                                (3 - difficulty_level) * 3 + market_update_day + (days >> 1);
                            if (investment_companies[i].due_day > 30)
                                investment_companies[i].due_day = 30;
                        }
                    }
                }
            }
        }
    }
}

invest_draw_news_page(company, calendar, money_panel)
int company;
long calendar;
long money_panel;
{
    char line[34];
    char *day;

    DRAW_BACKGROUND();
    invest_draw_total_money(money_panel);
    invest_draw_game_day(calendar);
    draw_text(96, 8, "NEWS INFORMATION", 1, 15);
    line[0] = 0;
    day = invest_format_unsigned_decimal((long)investment_companies[(long)company].event_day);
    strcat(line, "NEWS BULLETIN FROM DAY ");
    strcat(line, day);
    draw_text(56, 23, line, 14, 0);
}

char *invest_format_unsigned_decimal(value)
long value;
{
    int i;

    invest_digits[10] = 0;
    i = 10;
    do {
        invest_digits[--i] = value % 10 + '0';
    } while ((value = value / 10) > 0);
    return invest_digits + i;
}
