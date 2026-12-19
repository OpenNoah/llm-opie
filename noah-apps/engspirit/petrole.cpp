/*
 * petrole.cpp: part of the pet (T_smart_role) code, the pet property tables
 * and the save-data check code (vendor 0x5ad1e0..0x5adf28). The same vendor
 * TU continues in petstatus.cpp (the rest of T_smart_role and the
 * T_pet_status windows); to be merged.
 */
#include <iostream>
#include <stdlib.h>

#include <qpixmap.h>

#include "petrole.h"

/* .data is laid out in definition order: pet_property_init_data first. */
int pet_property_init_data[3][11] = {
    { 50, 50, 20, 30, 30, 0, 30, 30, 80, 80, 0 },
    { 30, 15, 50, 35, 30, 0, 30, 30, 80, 80, 0 },
    { 40, 30, 30, 40, 30, 0, 30, 30, 80, 80, 0 },
};

int experience_data[29] = {
    100, 310, 740, 1500, 2700, 4450, 6860, 10040, 14100, 19150,
    25300, 32600, 41340, 51540, 63100, 76400, 91460, 108390, 127300, 148300,
    171500, 197010, 224940, 254000, 288500, 324350, 363060, 404740, 449500
};

/* Main direction from (x1, y1) to (x2, y2): 0/1 vertical (1 when y2 < y1),
 * 2/3 horizontal (3 when x2 > x1). The enum names are guesses. */
T_WALK_DIR T_smart_role::walk_get_orientation(int x1, int y1, int x2, int y2)
{
    int dx = x2 - x1;
    int dy = y1 - y2;

    if (abs(dx) <= abs(dy)) {
        if (dy > 0)
            return WALK_DOWN;
        else
            return WALK_UP;
    } else {
        if (dx > 0)
            return WALK_RIGHT;
        else
            return WALK_LEFT;
    }
}

char *T_smart_role::walk_get_next_animation_pic(_road *road)
{
    T_WALK_DIR dir = walk_get_orientation(pos_x, pos_y, road->pts[road->cur + 1].x(),
                                   road->pts[road->cur + 1].y());
    if (walk_dir == dir) {
        walk_frame++;
        walk_frame &= 3;
    } else {
        walk_dir = dir;
        walk_frame = 0;
    }
    if (road->cur + 2 >= road->count)
        walk_frame = 0;
    return walk_pic[walk_dir][walk_frame];
}

/* Never called, so not exported by the vendor's link; name unknown. */
void T_smart_role::get_pos(int *x, int *y)
{
    *x = pos_x;
    *y = pos_y;
}

void T_smart_role::set_active(bool b)
{
    active = b;
}

void T_smart_role::energy_value_init()
{
    energy_max = pet_property_init_data[vocation][0] * grade + force * 2 + intelligence + charm;
    energy = energy_max;
}

void T_smart_role::hunger_value_init()
{
    hunger_max = pet_property_init_data[vocation][4] * grade + 70;
    hunger = hunger_max;
}

void T_smart_role::cleanness_value_init()
{
    cleanness_max = pet_property_init_data[vocation][7] * grade + 70;
    cleanness = cleanness_max;
}

void T_smart_role::friendly_value_init()
{
    friendly_max = pet_property_init_data[vocation][6] * grade + 70;
    friendly = friendly_max;
}

/* Vendor quirk: thirst is not implemented; this does nothing. */
void T_smart_role::thirst_add(int n)
{
}

/* Accessors never called (so not exported by the vendor's link); names
 * unknown. */
void T_smart_role::set_val_17c(int v)
{
    val_17c = v;
}

void T_smart_role::set_val_180(int v)
{
    val_180 = v;
}

void T_smart_role::set_val_184(int v)
{
    val_184 = v;
}

void T_smart_role::set_val_188(int v)
{
    val_188 = v;
}

void T_smart_role::set_val_18c(int v)
{
    val_18c = v;
}

int T_smart_role::get_val_17c()
{
    return val_17c;
}

int T_smart_role::get_val_180()
{
    return val_180;
}

int T_smart_role::get_val_184()
{
    return val_184;
}

int T_smart_role::get_val_188()
{
    return val_188;
}

int T_smart_role::get_val_18c()
{
    return val_18c;
}

void T_upgrade_congratulation::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (can_close)
            delete this;
        break;
    }
}

void T_pet_status::btn_quit()
{
    close();
    delete this;
}

void T_pet_status_shape::btn_quit()
{
    delete this;
}

/* XOR of the len bytes at data. */
int pet_save_check_code_generate(const unsigned char *data, int len, unsigned char *code)
{
    unsigned char c = *data;

    for (; len > 1; len--) {
        data++;
        c ^= *data;
    }
    *code = c;
    return 0;
}

/* 0 if code is the check code of data, else -1. */
int pet_data_valid_check(unsigned char *data, int len, unsigned char code)
{
    unsigned char c;

    pet_save_check_code_generate(data, len, &c);
    if (code == c)
        return 0;
    else
        return -1;
}
