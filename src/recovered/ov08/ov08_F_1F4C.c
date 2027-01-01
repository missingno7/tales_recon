struct Entry { unsigned char kind; unsigned char active; int pos; int t; };
struct Slot { int x; int y; int t; char pad[46]; char st; char tail; };
extern struct Entry *mountain_things;
extern struct Entry mountain_beagle_boy_on_rope;
extern struct Entry mountain_boulder;
extern struct Slot mountain_thing_sprites[10];
extern char mountain_player_wide_sprite[54];
extern char *mountain_map;
extern char *mountain_player_picture;
extern int mountain_boulder_row;
extern int mountain_boulder_height;
extern int mountain_player_x;
extern int mountain_player_frame;
extern int mountain_player_row;
extern int mountain_player_column;
extern int mountain_player_state;
extern int mountain_player_faces_left;
extern int mountain_full_screen_restore_countdown;
extern int mountain_player_countdown;
extern char mountain_rope_is_shown;
extern char mountain_player_is_at_passage;
extern int mountain_passage_x;
extern char mountain_passage_row;
extern unsigned char mountain_idle_passes;
extern char difficulty_level;
extern long total_money;
extern int play_sound();
extern int draw_masked_sprite();
extern unsigned int next_random_number();
extern int draw_mountain_status();

recovered(P, Q)
int P;
int Q;
{
    int i;
    int unused;
    int k;
    struct Slot *sl;
    struct Entry *e;
    unsigned char n;
    int x;
    int base;

    mountain_player_is_at_passage = 0;
    base = Q < 0 ? 1 : 0;
    for (i = P - base; i < P - base + 5 && i < 25; i++) {
        if (i > 0) {
            e = mountain_things + i;
            switch (e->kind) {
            case 4:
                sl = &mountain_thing_sprites[3];
                sl->y = 160 - (i - P) * 40 + Q - 20;
                mountain_thing_sprites[4].y = 160 - (i - P) * 40 + Q - 16;
                mountain_thing_sprites[4].st = 0;
                switch (e->active) {
                case 0:
                    x = e->pos;
                    sl->x = x;
                    sl->st = 0;
                    e->active = 1;
                    e->t = 8 + ((2 - difficulty_level) << 3);
                    break;
                case 1:
                    if (--e->t <= 0) {
                        e->active = 2;
                        mountain_thing_sprites[4].x = e->pos + 16;
                    }
                    sl->st = 0;
                    break;
                case 2:
                    if (--e->t <= 0) {
                        e->active = 3;
                        sl->st = 2;
                        mountain_thing_sprites[4].x = e->pos + 16;
                        play_sound(21);
                    } else {
                        sl->st = 1;
                    }
                    break;
                case 3:
                    sl->st = 0;
                    mountain_thing_sprites[4].x -= 16;
                    if (mountain_thing_sprites[4].x < 0) {
                        e->active = 0;
                    } else if (i == mountain_player_row && (mountain_thing_sprites[4].x >> 4) == mountain_player_column && mountain_player_frame != 22 && mountain_player_frame != 28 && mountain_player_state != 10) {
                        mountain_full_screen_restore_countdown = 2;
                        e->active = 0;
                        mountain_rope_is_shown = 0;
                        mountain_player_state = 8;
                        play_sound(24);
                        play_sound(15);
                    } else {
                        draw_masked_sprite(&mountain_thing_sprites[4]);
                    }
                    break;
                }
                draw_masked_sprite(sl);
                break;
            case 2:
                sl = &mountain_thing_sprites[0];
                sl->y = 160 - (i - P) * 40 + Q - 32;
                x = e->pos;
                sl->x = x;
                sl->st = e->active < 10 ? 0 : 1;
                draw_masked_sprite(sl);
                sl = &mountain_thing_sprites[1];
                sl->y = 160 - (i - P) * 40 + Q - 30;
                x = e->active < 10 ? e->pos + 14 : e->pos - 20;
                sl->x = x;
                switch (e->active) {
                case 0:
                    sl->st = 0;
                    if (i == mountain_player_row && mountain_player_state != 10) {
                        x = x >> 4;
                        if (mountain_player_column >= x && mountain_player_column <= x + 3) {
                            if (++e->t >= 20) {
                                e->active = 1;
                                e->t = 0;
                                play_sound(14);
                            }
                        }
                    }
                    break;
                case 1:
                case 2:
                case 3:
                    if (--e->t <= 0) {
                        sl->st = e->active++;
                        e->t = 2;
                    } else {
                        sl->st = e->active - 1;
                    }
                    break;
                case 4:
                    if (--e->t <= 0) {
                        sl->st = 4;
                        e->active = 5;
                        e->t = 3;
                        if (i == mountain_player_row) {
                            x = x >> 4;
                            if (mountain_player_column >= x && mountain_player_column <= x + 3) {
                                mountain_player_frame = 10;
                                mountain_player_state = 9;
                                mountain_full_screen_restore_countdown = 2;
                                mountain_player_x += 32;
                            }
                        }
                    } else {
                        sl->st = 3;
                    }
                    break;
                case 5:
                    if (--e->t <= 0) {
                        sl->st = 3;
                        e->active++;
                        e->t = 2;
                    } else {
                        sl->st = 4;
                    }
                    break;
                case 6:
                    if (--e->t <= 0) {
                        sl->st = 2;
                        e->active++;
                        e->t = 2;
                    } else {
                        sl->st = 3;
                    }
                    break;
                case 7:
                    if (--e->t <= 0) {
                        sl->st = 1;
                        e->active++;
                        e->t = 2;
                    } else {
                        sl->st = 2;
                    }
                    break;
                case 8:
                    e->active = 0;
                    sl->st = 1;
                    break;
                case 10:
                    sl->st = 5;
                    if (i == mountain_player_row && mountain_player_state != 10) {
                        x = x >> 4;
                        if (mountain_player_column >= x && mountain_player_column <= x + 2) {
                            if (++e->t >= 10) {
                                e->active = 11;
                                e->t = 0;
                                play_sound(14);
                            }
                        }
                    }
                    break;
                case 11:
                case 12:
                case 13:
                    if (--e->t <= 0) {
                        sl->st = e->active++ - 5;
                        e->t = 2;
                    } else {
                        sl->st = e->active - 6;
                    }
                    break;
                case 14:
                    if (--e->t == 0) {
                        sl->st = 9;
                        e->active = 15;
                        e->t = 3;
                        if (i == mountain_player_row) {
                            x = x >> 4;
                            if (mountain_player_column > x - 1 && mountain_player_column < x + 3) {
                                mountain_player_frame = 4;
                                mountain_player_state = 9;
                                mountain_player_picture = mountain_player_wide_sprite;
                                mountain_player_x -= 32;
                                mountain_full_screen_restore_countdown = 2;
                            }
                        }
                    } else {
                        sl->st = 8;
                    }
                    break;
                case 15:
                    if (--e->t == 0) {
                        sl->st = 8;
                        e->active++;
                        e->t = 2;
                    } else {
                        sl->st = 9;
                    }
                    break;
                case 16:
                    if (--e->t == 0) {
                        sl->st = 7;
                        e->active++;
                        e->t = 2;
                    } else {
                        sl->st = 8;
                    }
                    break;
                case 17:
                    if (--e->t == 0) {
                        sl->st = 6;
                        e->active++;
                        e->t = 2;
                    } else {
                        sl->st = 7;
                    }
                    break;
                case 18:
                    e->active = 10;
                    sl->st = 6;
                    break;
                }
                draw_masked_sprite(sl);
                break;
            case 3:
                sl = &mountain_thing_sprites[2];
                sl->y = 160 - (i - P) * 40 + Q - 36;
                x = e->pos;
                sl->x = x;
                switch (e->active) {
                case 0:
                    sl->st = 0;
                    if (i == mountain_player_row) {
                        x = x >> 4;
                        if (mountain_player_column >= x && mountain_player_column <= x + 2) {
                            if (++e->t >= 10) {
                                e->active = 1;
                                e->t = 0;
                                play_sound(91);
                            }
                        }
                    }
                    break;
                case 1:
                    sl->st = 1;
                    e->t = 5;
                    e->active = 2;
                    break;
                case 2:
                    if (--e->t <= 0) {
                        sl->st = 2;
                        e->t = 5;
                        e->active = 3;
                        mountain_player_x += 32;
                        mountain_player_state = 9;
                        mountain_player_frame = 10;
                        mountain_player_picture = mountain_player_wide_sprite;
                        mountain_full_screen_restore_countdown = 2;
                    } else {
                        sl->st = 1;
                    }
                    break;
                case 3:
                    if (--e->t <= 0) {
                        sl->st = 3;
                        e->active = 0;
                    } else {
                        sl->st = 2;
                    }
                    break;
                }
                draw_masked_sprite(sl);
                break;
            case 6:
                sl = &mountain_thing_sprites[0];
                sl->y = 160 - (i - P) * 40 + Q - 30;
                x = e->pos;
                sl->x = x;
                sl->st = 0;
                draw_masked_sprite(sl);
                sl = &mountain_thing_sprites[5];
                sl->y = 160 - (i - P) * 40 + Q - 36;
                switch (e->active) {
                case 0:
                    if (i == mountain_player_row && mountain_player_state != 10) {
                        if (++e->t >= 40) {
                            e->active = 1;
                            e->t = 20;
                            play_sound(18);
                        }
                    }
                    break;
                case 1:
                    e->active = 2;
                    sl->st = 0;
                    draw_masked_sprite(sl);
                    mountain_player_frame = 10;
                    mountain_player_state = 9;
                    mountain_full_screen_restore_countdown = 2;
                    mountain_player_picture = mountain_player_wide_sprite;
                    if (--e->t <= 0) {
                        e->active = 3;
                    }
                    break;
                case 2:
                    e->active = 1;
                    sl->st = 1;
                    draw_masked_sprite(sl);
                    mountain_player_frame = 11;
                    mountain_player_state = 9;
                    mountain_full_screen_restore_countdown = 2;
                    mountain_player_picture = mountain_player_wide_sprite;
                    if (--e->t <= 0) {
                        e->active = 3;
                    }
                    break;
                case 3:
                    e->t = 0;
                    e->active = 0;
                    mountain_player_frame = 10;
                    mountain_player_picture = mountain_player_wide_sprite;
                    mountain_player_state = 9;
                    mountain_full_screen_restore_countdown = 2;
                    mountain_player_countdown = 0;
                    draw_masked_sprite(sl);
                    break;
                }
                break;
            case 1:
                sl = &mountain_thing_sprites[0];
                sl->y = 160 - (i - P) * 40 + Q - 30;
                x = e->pos;
                sl->x = x;
                sl->st = 0;
                draw_masked_sprite(sl);
                if (i == mountain_player_row) {
                    x = x >> 4;
                    if (mountain_player_column >= x && mountain_player_column <= x + 1 && mountain_player_state != 10) {
                        mountain_player_is_at_passage = 1;
                        if (e->active == 1) {
                            for (k = i + 1; k < 25; k++) {
                                if (mountain_things[k].kind == 1) {
                                    mountain_passage_row = k;
                                    mountain_passage_x = mountain_things[k].pos & 0xfff0;
                                    break;
                                }
                            }
                        } else {
                            for (k = i - 1; k > 0; k--) {
                                if (mountain_things[k].kind == 1) {
                                    mountain_passage_row = k;
                                    mountain_passage_x = mountain_things[k].pos & 0xfff0;
                                    break;
                                }
                            }
                        }
                    }
                }
                break;
            case 8:
                sl = &mountain_thing_sprites[7];
                sl->y = 160 - (i - P) * 40 + Q - 29;
                x = e->pos;
                sl->x = x;
                sl->st = 0;
                draw_masked_sprite(sl);
                break;
            case 9:
                sl = &mountain_thing_sprites[8];
                sl->y = 160 - (i - P) * 40 + Q - 12;
                x = e->pos;
                sl->x = x;
                sl->st = 0;
                if (e->active == 0) {
                    draw_masked_sprite(sl);
                    if (i == mountain_player_row && mountain_player_state != 10) {
                        x = x >> 4;
                        if (mountain_player_column >= x && mountain_player_column <= x + 1) {
                            e->active = 1;
                            play_sound(32);
                            total_money += 50;
                            draw_mountain_status();
                        }
                    }
                }
                break;
            default:
                break;
            }
        }
    }

    e = &mountain_beagle_boy_on_rope;
    sl = &mountain_thing_sprites[6];
    switch (e->active) {
    case 0:
        if ((unsigned char)mountain_idle_passes > 100 - (20 << difficulty_level)) {
            x = mountain_player_faces_left == 0 ? mountain_player_x : mountain_player_x - 16;
            if (x < 0) {
                x = 0;
            } else if (x >= 320 - sl->t) {
                x = 320 - (sl->t << 3);
            }
            e->active = 1;
            mountain_idle_passes = 0;
            sl->y = -30;
        }
        break;
    case 1:
        x = e->pos;
        e->pos = x;
        sl->x = x;
        sl->st = 0;
        sl->y += 2;
        draw_masked_sprite(sl);
        if (e->t & 1)
            sl->st = 2;
        else
            sl->st = 3;
        draw_masked_sprite(sl);
        if (sl->y >= 0) {
            sl->y = 0;
            e->active = 2;
            e->t = 40;
            play_sound(13);
        }
        break;
    case 2:
        x = e->pos;
        if (mountain_player_faces_left == 0) {
            if (x < mountain_player_x) {
                x += 8;
            } else if (x > mountain_player_x) {
                x -= 8;
            }
        } else {
            if (x < mountain_player_x - 16) {
                x += 8;
            } else if (x > mountain_player_x - 16) {
                x -= 8;
            }
        }
        if (x < 0) {
            x = 0;
        } else if (x > 320 - sl->t) {
            x = 320 - (sl->t << 3);
        }
        e->pos = x;
        sl->x = x;
        sl->st = 0;
        draw_masked_sprite(sl);
        if (e->t & 1)
            sl->st = 2;
        else
            sl->st = 3;
        draw_masked_sprite(sl);
        if (--e->t <= 0 && mountain_player_state != 7) {
            e->active = 4;
            e->t = 0;
        }
        break;
    case 4:
        sl->x = e->pos;
        sl->st = 1;
        draw_masked_sprite(sl);
        if (e->t & 1)
            sl->st = 2;
        else
            sl->st = 3;
        draw_masked_sprite(sl);
        sl = &mountain_thing_sprites[4];
        sl->st = 1;
        sl->x = e->pos + 18;
        sl->y = 40;
        draw_masked_sprite(sl);
        e->t = 5;
        e->active = 5;
        play_sound(11);
        break;
    case 5:
        sl->x = e->pos;
        sl->st = 1;
        draw_masked_sprite(sl);
        if (e->t & 1)
            sl->st = 2;
        else
            sl->st = 3;
        draw_masked_sprite(sl);
        sl = &mountain_thing_sprites[4];
        sl->st = 1;
        sl->x = e->pos + 18;
        sl->y = e->t++ << 3;
        if (sl->y + 16 > 168) {
            sl->y = 152;
            e->active = 0;
            play_sound(0);
        }
        draw_masked_sprite(sl);
        if ((160 - sl->y) / 40 + P == mountain_player_row) {
            x = sl->x >> 4;
            if ((mountain_player_column == x && mountain_player_state != 10) || (mountain_player_frame == 22 && mountain_player_column + 1 == x) || (mountain_player_frame == 28 && mountain_player_column - 1 == x)) {
                mountain_player_picture = mountain_player_wide_sprite;
                mountain_player_frame = mountain_player_faces_left == 0 ? 5 : 11;
                mountain_player_state = 8;
                mountain_full_screen_restore_countdown = 2;
                play_sound(56);
                play_sound(15);
                e->active = 0;
            }
        }
        mountain_idle_passes = 0;
        break;
    }

    e = &mountain_boulder;
    sl = &mountain_thing_sprites[9];
    x = e->pos;
    switch (e->active) {
    case 0:
        if (--e->t <= 0) {
            mountain_boulder_row = 24;
            mountain_boulder_height = 40;
            sl->st = 0;
            e->pos = next_random_number() % 320 & 0xfff0;
            e->active = 1;
            if ((mountain_boulder_row - mountain_player_row < 0 ? -(mountain_boulder_row - mountain_player_row) : mountain_boulder_row - mountain_player_row) < 4) {
                play_sound(11);
            }
        }
        break;
    case 1:
        mountain_boulder_height -= 8;
        if (mountain_boulder_height < 0) {
            x = e->pos;
            if (mountain_map[(long)mountain_boulder_row * 21 + (x >> 4)] != 0x46) {
                if (x > 160)
                    e->active = 3;
                else
                    e->active = 2;
                if ((mountain_boulder_row - mountain_player_row < 0 ? -(mountain_boulder_row - mountain_player_row) : mountain_boulder_row - mountain_player_row) < 6) {
                    play_sound(28);
                }
                if (mountain_boulder_row - P == 0) {
                    mountain_boulder_height = 0;
                }
            } else {
                mountain_boulder_row--;
                mountain_boulder_height = 40;
            }
        }
        break;
    case 2:
        e->pos += 2;
        x = e->pos;
        mountain_boulder_height = -2;
        sl->st++;
        if ((unsigned char)sl->st > 2) {
            sl->st = 0;
        }
        if (x <= 0) {
            e->pos = 0;
            e->active = 0;
            e->t = 5;
            break;
        }
        if (x + 16 >= 320) {
            e->pos = 303;
            e->active = 0;
            e->t = 5;
        }
        if (mountain_map[(long)mountain_boulder_row * 21 + (x >> 4)] == 0x46) {
            mountain_boulder_row--;
            mountain_boulder_height = 40;
            e->active = 1;
            if ((mountain_boulder_row - mountain_player_row < 0 ? -(mountain_boulder_row - mountain_player_row) : mountain_boulder_row - mountain_player_row) < 4) {
                play_sound(11);
            }
        } else if (mountain_player_row == mountain_boulder_row) {
            if (((mountain_player_column << 4) - x < 0 ? -((mountain_player_column << 4) - x) : (mountain_player_column << 4) - x) < 8 && mountain_player_state != 2 && mountain_player_state != 3) {
                mountain_player_picture = mountain_player_wide_sprite;
                mountain_player_frame = mountain_player_faces_left == 0 ? 5 : 11;
                mountain_player_state = 8;
                mountain_full_screen_restore_countdown = 2;
                play_sound(56);
                play_sound(15);
            }
        }
        break;
    case 3:
        e->pos -= 2;
        mountain_boulder_height = -2;
        sl->st--;
        if (sl->st < 0) {
            sl->st = 2;
        }
        x = e->pos;
        if (x <= 0) {
            e->pos = 0;
            e->active = 0;
            e->t = 5;
            break;
        }
        if (x + 16 >= 320) {
            e->pos = 303;
            e->active = 0;
            e->t = 5;
        }
        if (mountain_map[(long)mountain_boulder_row * 21 + (x >> 4)] == 0x46) {
            mountain_boulder_row--;
            mountain_boulder_height = 40;
            e->active = 1;
            if ((mountain_boulder_row - mountain_player_row < 0 ? -(mountain_boulder_row - mountain_player_row) : mountain_boulder_row - mountain_player_row) < 4) {
                play_sound(11);
            }
        } else if (mountain_player_row == mountain_boulder_row) {
            if (((mountain_player_column << 4) - x < 0 ? -((mountain_player_column << 4) - x) : (mountain_player_column << 4) - x) < 8 && mountain_player_state != 2 && mountain_player_state != 3) {
                mountain_player_picture = mountain_player_wide_sprite;
                mountain_player_frame = mountain_player_faces_left == 0 ? 5 : 11;
                mountain_player_state = 8;
                mountain_full_screen_restore_countdown = 2;
                play_sound(56);
                play_sound(15);
            }
        }
        break;
    }

    if (e - n) {
        if (mountain_boulder_row < P + 5 && mountain_boulder_row >= P) {
            sl->x = e->pos;
            sl->y = 160 - (mountain_boulder_row - P) * 40 + Q - mountain_boulder_height - 14;
            if (sl->x >= 0 && sl->x < 304) {
                draw_masked_sprite(sl);
            }
        }
    }
}
