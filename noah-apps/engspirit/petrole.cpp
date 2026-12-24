/*
 * petrole.cpp: the pet (T_smart_role: values, saving, walking pictures),
 * the pet property tables and the save-data check code, the pet status
 * windows (T_pet_status, T_pet_status_shape) and the upgrade animation
 * (T_upgrade_congratulation). Vendor TU 0x5ad1e0..0x5bd590; its <iostream>
 * static initialiser sits at 0x5addb8, after pet_data_valid_check.
 * File name is a guess.
 */
#include <iostream>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <stdlib.h>

#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */
#include <qpixmap.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qlabel.h>
#include <qpalette.h>
#include <qfont.h>
#include <qcolor.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "petrole.h"
#include "mybutton.h"
#include "respack.h"
#include "ressave.h"
#include "graph.h"
#include "startwin.h"
#include "room.h"
#include "nsrfile.h"
#include "backpack.h"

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

#define PET_DATA_FILE           "/Settings/pe/petData"
#define PET_DATA_VERSION        11
#define PET_DATA_VERSION_BASE   11
#define PET_DATA_SIZE           0x188
#define UPGRADE_PIC_FILE        "/mnt/UsrDisk/学习/宠物创世纪/upgrade_pic.dat"

/* Converters from version BASE + i to BASE + i + 1 (vendor .data 0x722850). */
int (*version_convert_func_array[])(T_smart_role *) = {
    pet_version_convert_v11_to_v12,
};

T_smart_role::T_smart_role(bool active, int id, T_VOCATION vocation)
    : QObject(0, 0)
{
    this->active = active;
    QDateTime now;
    now = QDateTime::currentDateTime();
    energy_time = now;
    value_time = now;
    time_228 = now;
    time_234 = now;
    time_240 = now;
    friendly_time = now;
    health_time = now;
    road.pts = NULL;
    road.count = 0;
    this->id = id;
    grade = 1;
    grade_max = 29;
    if (vocation > 2)
        vocation = (T_VOCATION)2;
    this->vocation = vocation;
    version = PET_DATA_VERSION;
    walk_animation_pic_load();
    QPixmap pix;
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons");
    strcat(file, "/walk_animation/");
    strcat(file, walk_pic[0][0]);
    if (pix.load(QString(file)))
        walk_size = pix.size();
    money = 200;
    experience = 100;
    force = pet_property_init_data[vocation][1];
    intelligence = pet_property_init_data[vocation][2];
    charm = pet_property_init_data[vocation][3];
    energy_value_init();
    hunger_value_init();
    cleanness_value_init();
    friendly_value_init();
    friendly = 80;
    temper = 80;
    health = 80;
    potential = pet_property_init_data[vocation][10];
    history_potential = 0;
    temper_max = 100;
    health_max = 100;
    energy_min = 1;
    hunger_min = 1;
    cleanness_min = 1;
    temper_min = 1;
    friendly_min = 1;
    health_min = 1;
    val_17c = 0;
    val_180 = 0;
    val_184 = 0;
    val_188 = 0;
    val_18c = 0;
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timerOutDone()));
    timer->start(180000);
}

T_smart_role::~T_smart_role()
{
#if defined(__LP64__) || defined(_WIN64) // RE: whole pointers
    printf("\n**pet**   this = %p\n", this);
    printf("\n**pet**   pet = %p\n", pet);
#else
    printf("\n**pet**   this = 0x%x\n", this);
    printf("\n**pet**   pet = 0x%x\n", pet);
#endif
    if (this == pet) {
        puts("\n**pet**   pet destroy !!!!!!!!!!!!!!!!!!!!");
        pet_save(pet);
    }
    road_free();
    walk_animation_pic_free();
}

/* Builds the 16 walking picture names pet<id>_level_<n>_<dir><frame>.png.
 * Vendor quirk: the old names are not freed (pet_load frees them first,
 * update_grade does not). */
int T_smart_role::walk_animation_pic_load()
{
    int id;
    int level;
    int i;
    int j;
    int len = 60;
    QString num;
    const char *dir_name[4] = { "_front_", "_back_", "_left_", "_right_" };

    id = this->id;
    level = (grade - 1) / 10;
    level++;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if ((walk_pic[i][j] = (char *)malloc(len + 1)) == NULL) {
                puts("\n**pet**  malloc error !");
                return -1;
            }
            char *name = walk_pic[i][j];
            strcpy(name, "pet");
            num = QString::number(id);
            strcat(name, num.data());
            strcat(name, "_level_");
            num = QString::number(level);
            strcat(name, num.data());
            strcat(name, dir_name[i]);
            num = QString::number(j + 1);
            strcat(name, num.data());
            strcat(name, ".png");
        }
    }
    return 0;
}

void T_smart_role::walk_animation_pic_free()
{
    int i;
    int j;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            free(walk_pic[i][j]);
            walk_pic[i][j] = NULL;
        }
    }
}

/* Whole hours since last; moves last on by them. 0 if the clock went back. */
int T_smart_role::times_passed(QDateTime &last)
{
    QDateTime now = QDateTime::currentDateTime();
    int secs = last.secsTo(QDateTime::currentDateTime());
    if (secs < 0) {
        printf("\n**PET**  %s(),  passed times < 0 \n", "times_passed");
        printf("\n**PET**  %s(),  old_time = %d - %d - %d, %d : %d : %d \n", "times_passed",
               last.date().year(), last.date().month(), last.date().day(),
               last.time().hour(), last.time().minute(), last.time().second());
        printf("\n**PET**  %s(),  cur_time = %d - %d - %d, %d : %d : %d \n", "times_passed",
               now.date().year(), now.date().month(), now.date().day(),
               now.time().hour(), now.time().minute(), now.time().second());
        return 0;
    }
    secs = secs / 3600;
    last = last.addSecs(secs * 3600);
    return secs;
}

/* Frame index of the upgrade animation for the pet's id and level, read
 * from upgrade_pic.dat (46 frames per level, 6 levels per pet). */
QPixmap T_upgrade_congratulation::get_animation_pixmap(int index)
{
    QString unused;
    int id = pet->id;
    int level = pet->grade;
    level--;
    level /= 5;
    level++;

    printf("\n**pet**  %s(), pet_id =%d\n", "get_animation_pixmap", id);
    printf("\n**pet**  %s(), level =%d\n", "get_animation_pixmap", level);
    printf("\n**pet**  %s(), index =%d\n", "get_animation_pixmap", index);
    int pic_id = (id - 1) * 276 + (level - 1) * 46 + index;
    printf("\n**pet**  %s(), pic id =%d\n", "get_animation_pixmap", pic_id);
    NfbinFile file(UPGRADE_PIC_FILE);
    char unused_buf[16];    /* never used (keeps the vendor's frame size) */
    return file.getIdContent(pic_id);
}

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

void T_pet_status::btn_prev_clicked()
{
    btn_next->set_enable(true);
    page--;
    if (page == 1)
        btn_prev->set_enable(false);
    if (page == 2) {
        btn_force_add->hide();
        btn_intelligence_add->hide();
        btn_charm_add->hide();
        btn_auto_distribute->hide();
        update(156, 30, 155, 151);
    } else {
        disp_page(page);
    }
}

void T_smart_role::energy_add(int n)
{
    int dec;
    int hours = times_passed(energy_time);
    dec = force * force / (force + intelligence + charm);
    dec = dec * hours;
    energy = energy - dec + n;
    if (energy < energy_min)
        energy = energy_min;
    if (energy > energy_max)
        energy = energy_max;
    pet_save(pet);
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

void T_smart_role::hunger_add(int n)
{
    int dec;
    int hours = times_passed(value_time);
    dec = (force + intelligence + charm) * grade * hours / force;
    hunger = hunger - dec + n;
    if (hunger <= hunger_min) {
        printf("\n**pet**  hunger_value = %d\n", hunger);
        puts("\n**pet**  pet dead !!!");
        hunger = hunger_min;
    }
    if ((float)hunger / (float)hunger_max < 0.3) {
        dec = (force + intelligence + charm) * grade * hours * 3 / 2 / force;
        health = health - dec;
    } else if ((float)hunger / (float)hunger_max < 0.5f
               || (float)hunger / (float)hunger_max > 1.0f) {
        dec = (force + intelligence + charm) * grade * hours * 6 / 5 / force;
        health = health - dec;
    }
    if (health < health_min)
        health = health_min;
    if (health > health_max)
        health = health_max;
    pet_save(pet);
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

int pet_version_convert_v11_to_v12(T_smart_role *role)
{
    puts("\n**PET**  ERROR: 版本转换错误, 版本V11----->版本V12 !!!");
    return -1;
}

void T_smart_role::road_free()
{
    delete[] road.pts;
}

void T_pet_status::charm_add()
{
    if (pet->potential > 0) {
        switch (pet->vocation) {
        case T_VOCATION_0:
            pet->charm_add(1);
            break;
        case T_VOCATION_1:
            pet->charm_add(1);
            break;
        default:
            pet->charm_add(2);
            break;
        }
        pet->potential_add_only(-1);
        pet->history_potential_add(1);
    }
}

void T_pet_status::intelligence_add()
{
    if (pet->potential > 0) {
        switch (pet->vocation) {
        case T_VOCATION_0:
            pet->intelligence_add(1);
            break;
        case T_VOCATION_1:
            pet->intelligence_add(2);
            break;
        default:
            pet->intelligence_add(1);
            break;
        }
        pet->potential_add_only(-1);
        pet->history_potential_add(1);
    }
}

void T_smart_role::potential_add(int n)
{
    potential += n;
    update_grade();
    pet_save(pet);
}

void T_smart_role::force_add(int n)
{
    force += n;
    pet_save(pet);
}

void T_smart_role::intelligence_add(int n)
{
    intelligence += n;
    pet_save(pet);
}

void T_smart_role::charm_add(int n)
{
    charm += n;
    pet_save(pet);
}

void T_smart_role::energy_set(int n)
{
    energy = n;
    pet_save(pet);
}

void T_smart_role::energy_add_percent(float f, bool of_max)
{
    if (of_max)
        energy = (int)(energy + energy_max * f);
    else
        energy = (int)(energy + energy * f);
    if (energy < energy_min)
        energy = energy_min;
    if (energy > energy_max)
        energy = energy_max;
    pet_save(pet);
}

void T_smart_role::hunger_add_percent(float f)
{
    hunger = (int)(hunger + hunger * f);
    if (hunger < hunger_min)
        hunger = hunger_min;
    if (hunger > hunger_max)
        hunger = hunger_max;
    pet_save(pet);
}

void T_smart_role::potential_add_only(int n)
{
    potential += n;
    pet_save(pet);
}

void T_smart_role::history_potential_add(int n)
{
    history_potential += n;
    pet_save(pet);
}

/* Never called (not exported); name a guess. */
void T_smart_role::experience_add_only(int n)
{
    experience += n;
    pet_save(pet);
}

void T_smart_role::money_add(int n)
{
    money += n;
    pet_save(pet);
}

T_pet_status::T_pet_status(QScreenWindows *screen)
    : QWidget(0, 0, 0)
{
    myButton *btn;

    flag_99 = true;
    setGeometry(0, 0, 320, 240);
    this->screen = screen;
    page = 1;
    QPixmap back(QString("/mnt/Data/pe/icons/pet_status_back.png"));
    setBackgroundPixmap(back);
    portrait_cut_pic_load(pet->id, pet->grade);

    QString money = QString::number(pet->money);
    QLabel *label = new QLabel(money, this);
    label->setGeometry(180, 187, 62, 14);
    label->setBackgroundOrigin(WindowOrigin);
    label->setBackgroundPixmap(back);
    label->setFont(QFont(QString("noah"), 12, 50, false));
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, white);
    label->setPalette(pal);

    btn = new myButton(this, 0, 263, 5, 20, 20,
                                 "/mnt/Data/pe/icons/public/btn_origin_help.png",
                                 "/mnt/Data/pe/icons/public/btn_press_help.png",
                                 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_help()));
    btn = new myButton(this, 0, 285, 5, 20, 20,
                       "/mnt/Data/pe/icons/public/btn_origin_close.png",
                       "/mnt/Data/pe/icons/public/btn_press_close.png",
                       0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));

    btn_prev = new myButton(this, 0, 255, 180, 20, 20,
                            "/mnt/Data/pe/icons/btn_origin_petStatus_left_arrow.png",
                            "/mnt/Data/pe/icons/btn_press_petStatus_left_arrow.png",
                            0, 0,
                            "/mnt/Data/pe/icons/btn_disable_petStatus_left_arrow.png", false);
    connect(btn_prev, SIGNAL(clicked()), this, SLOT(btn_prev_clicked()));
    btn_next = new myButton(this, 0, 282, 180, 20, 20,
                            "/mnt/Data/pe/icons/btn_origin_petStatus_right_arrow.png",
                            "/mnt/Data/pe/icons/btn_press_petStatus_right_arrow.png",
                            0, 0,
                            "/mnt/Data/pe/icons/btn_disable_petStatus_right_arrow.png", true);
    connect(btn_next, SIGNAL(clicked()), this, SLOT(btn_next_clicked()));

    btn = new myButton(this, 0, 165, 208, 62, 26,
                       "/mnt/Data/pe/icons/btn_origin_petStatus_articles.png",
                       "/mnt/Data/pe/icons/btn_press_petStatus_articles.png",
                       0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_articles()));
    btn = new myButton(this, 0, 238, 208, 62, 26,
                       "/mnt/Data/pe/icons/btn_origin_petStatus_shape.png",
                       "/mnt/Data/pe/icons/btn_press_petStatus_shape.png",
                       0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_shape()));

    btn_force_add = new myButton(this, 0, 282, 50, 20, 20,
                                 "/mnt/Data/pe/icons/btn_origin_potential_add.png",
                                 "/mnt/Data/pe/icons/btn_press_potential_add.png",
                                 0, 0,
                                 "/mnt/Data/pe/icons/btn_disable_potential_add.png", true);
    connect(btn_force_add, SIGNAL(clicked()), this, SLOT(btn_force_add_click()));
    btn_force_add->hide();
    btn_intelligence_add = new myButton(this, 0, 282, 82, 20, 20,
                                        "/mnt/Data/pe/icons/btn_origin_potential_add.png",
                                        "/mnt/Data/pe/icons/btn_press_potential_add.png",
                                        0, 0,
                                        "/mnt/Data/pe/icons/btn_disable_potential_add.png", true);
    connect(btn_intelligence_add, SIGNAL(clicked()), this, SLOT(btn_intelligence_add_click()));
    btn_intelligence_add->hide();
    btn_charm_add = new myButton(this, 0, 282, 113, 20, 20,
                                 "/mnt/Data/pe/icons/btn_origin_potential_add.png",
                                 "/mnt/Data/pe/icons/btn_press_potential_add.png",
                                 0, 0,
                                 "/mnt/Data/pe/icons/btn_disable_potential_add.png", true);
    connect(btn_charm_add, SIGNAL(clicked()), this, SLOT(btn_charm_add_click()));
    btn_charm_add->hide();
    btn_auto_distribute = new myButton(this, 0, 172, 148, 124, 27,
                                       "/mnt/Data/pe/icons/btn_origin_auto_distribute.png",
                                       "/mnt/Data/pe/icons/btn_press_auto_distribute.png",
                                       0, 0,
                                       "/mnt/Data/pe/icons/btn_disable_auto_distribute.png", true);
    connect(btn_auto_distribute, SIGNAL(clicked()), this, SLOT(btn_auto_distribute_click()));
    btn_auto_distribute->hide();
    potential_button_status_set();
}

void T_smart_role::money_set(int n)
{
    money = n;
    pet_save(pet);
}

void T_pet_status::force_add()
{
    if (pet->potential > 0) {
        switch (pet->vocation) {
        case T_VOCATION_0:
            pet->force_add(2);
            break;
        case T_VOCATION_1:
            pet->force_add(1);
            break;
        default:
            pet->force_add(1);
            break;
        }
        pet->potential_add_only(-1);
        pet->history_potential_add(1);
    }
}

void T_pet_status::potential_button_status_set()
{
    if (pet->potential <= 0) {
        btn_force_add->set_enable(false);
        btn_intelligence_add->set_enable(false);
        btn_charm_add->set_enable(false);
        btn_auto_distribute->set_enable(false);
    }
}

void T_pet_status_shape::btn_prev_clicked()
{
    if (index_cur > 1) {
        index_cur--;
        update(64, 54, 192, 136);
        btn_next->set_enable(true);
        if (index_cur == 1)
            btn_prev->set_enable(false);
    }
}

QPixmap T_pet_status::get_portrait_pixmap_extra()
{
    QString num;
    int id = pet->id;
    int grade = pet->grade;
    grade--;
    grade /= 5;
    grade++;
    QString file;

    file.append(QString("/mnt/Data/pe/icons"));
    file.append(QString("/portrait/"));
    file.append(QString("pet"));
    num = QString::number(id);
    file.append(num);
    file.append(QString("_level_"));
    num = QString::number(grade);
    file.append(num);
    file.append(QString("_cut.png"));
    return QPixmap(file);
}

void T_pet_status_shape::paintEvent(QPaintEvent *e)
{
    printf("\n**pet**  %s(), index_cur = %d\n", "paintEvent", index_cur);
    disp_page(index_cur);
}

T_upgrade_congratulation::~T_upgrade_congratulation()
{
}

T_pet_status::~T_pet_status()
{
}

void T_pet_status::btn_shape()
{
    T_pet_status_shape *w = new T_pet_status_shape();
    w->show();
}

void T_pet_status::btn_next_clicked()
{
    btn_prev->set_enable(true);
    page++;
    if (page > 2)
        btn_next->set_enable(false);
    disp_page(page);
}

void T_smart_role::cleanness_add(int n)
{
    int dec;
    int hours = times_passed(value_time);
    dec = (force + intelligence + charm) * grade * hours / charm;
    cleanness = cleanness - dec + n;
    if (cleanness < cleanness_min)
        cleanness = cleanness_min;
    if (cleanness > cleanness_max)
        cleanness = cleanness_max;
    if ((float)cleanness / (float)cleanness_max < 0.3) {
        dec = (force + intelligence + charm) * grade * hours * 3 / 2 / charm;
        health = health - dec;
    } else {
        dec = (force + intelligence + charm) * grade * hours * 6 / 5 / charm;
        health = health - dec;
    }
    if (health < health_min)
        health = health_min;
    if (health > health_max)
        health = health_max;
    pet_save(pet);
}

void T_pet_status::btn_force_add_click()
{
    if (pet->potential > 0) {
        force_add();
        refresh_after_add();
        potential_button_status_set();
    }
}

QPixmap T_pet_status_shape::getPetPortrail()
{
    QString num;
    int id = pet->id;
    int grade = pet->grade;
    grade--;
    grade /= 5;
    grade++;
    QString file;

    file.append(QString("/mnt/Data/pe/icons"));
    file.append(QString("/portrait/"));
    file.append(QString("pet"));
    num = QString::number(id);
    file.append(num);
    file.append(QString("_level_"));
    num = QString::number(grade);
    file.append(num);
    file.append(QString(".png"));
    return QPixmap(file);
}

T_upgrade_congratulation::T_upgrade_congratulation()
    : QWidget(0, 0, WType_TopLevel | WType_Modal | WStyle_Customize)
{
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(this)
    frame = 0;
    can_close = false;
    setBackgroundPixmap(get_animation_pixmap(frame));
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(timerOutDone()));
    timer->start(100);
}

void T_smart_role::init_show(QPainter *p, int x, int y, int dir, int frame)
{
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons");

    strcat(file, "/walk_animation/");
    strcat(file, walk_pic[dir][frame]);
    walk_dir = (T_WALK_DIR)dir;
    walk_frame = frame;
    QPixmap pix((QString(file)));
    p->drawPixmap(x, y, pix);
    pos_x = x;
    pos_y = y;
}

void T_smart_role::show(QPainter *p, int x, int y)
{
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons");

    strcat(file, "/walk_animation/");
    strcat(file, walk_pic[walk_dir][walk_frame]);
    QPixmap pix((QString(file)));
    p->drawPixmap(x, y, pix);
}

void T_smart_role::show(QPainter *p)
{
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons");

    strcat(file, "/walk_animation/");
    strcat(file, walk_pic[walk_dir][walk_frame]);
    QPixmap pix((QString(file)));
    p->drawPixmap(pos_x, pos_y, pix);
}

QPixmap T_smart_role::get_walk_pixmap_cur()
{
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons/walk_animation/");

    strcat(file, walk_pic[walk_dir][walk_frame]);
    return QPixmap(QString(file));
}

/* One step along road: draws the next walking picture at the next point.
 * -1 no road, 0 walking, 2 end reached. */
int T_smart_role::step_move(QPainter *p)
{
    char *pic;

    if (road.count <= 0)
        return -1;
    if (road.cur + 1 >= road.count)
        return 2;
    if ((pic = walk_get_next_animation_pic(&road)) != NULL) {
        char file[256];

        strcpy(file, "/mnt/Data/pe/icons");
        strcat(file, "/walk_animation/");
        strcat(file, pic);
        QPixmap pix((QString(file)));
        road.cur++;
        pos_x = road.pts[road.cur].x();
        pos_y = road.pts[road.cur].y();
        p->drawPixmap(pos_x, pos_y, pix);
    }
    if (road.cur + 1 >= road.count) {
        puts("\n road end reached !");
        return 2;
    }
    return 0;
}

QPixmap T_pet_status::getPetPortrail()
{
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons");

    strcat(file, "/portrait/");
    strcat(file, portrait_cut_pic.data());
    return QPixmap(QString(file));
}

void T_pet_status::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    QPixmap pix;
    char file[260];

    strcpy(file, "/mnt/Data/pe/icons");

    strcat(file, "/portrait/");
    strcat(file, portrait_cut_pic.data());
    pix = QPixmap(QString(file));
    p.drawPixmap(0, 0, pix);
    QString text;
    p.setFont(QFont(QString("noah"), 12, 50, false));
    p.setPen(QColor(255, 255, 255));
    text = QString::number(pet->potential);
    p.drawText(190, 25, text);
    if (res_pack->get_weapon_id() != 0)
        p.drawPixmap(16, 11, res_pack->get_weapon_pix());
    if (res_pack->get_protect_tool_id() != 0)
        p.drawPixmap(57, 11, res_pack->get_protect_tool_pix());
    if (res_pack->get_magic_tool_id() != 0)
        p.drawPixmap(98, 11, res_pack->get_magic_tool_pix());
    if (res_pack->get_head_cosmetic_id() != 0)
        p.drawPixmap(17, 192, res_pack->get_head_cosmetic_pix());
    if (res_pack->get_back_cosmetic_id() != 0)
        p.drawPixmap(97, 190, res_pack->get_back_cosmetic_pix());
    disp_page(page);
}

void T_pet_status::btn_help()
{
    help_show("[宠物状态]");
}

void T_pet_status::btn_articles()
{
    exe_ResBackpack(0, 0, 10, screen);
    close();
    delete this;
}

void T_pet_status::refresh_after_add()
{
    QPainter p(this);

    p.drawPixmap(190, 0, QPixmap(QString("/mnt/Data/pe/icons/pet_status_back.png")),
                 190, 0, 30, 30);
    QString text;
    p.setFont(QFont(QString("noah"), 12, 50, false));
    p.setPen(QColor(255, 255, 255));
    text = QString::number(pet->potential);
    p.drawText(190, 25, text);
    p.end();
    disp_page(3);
}

void T_pet_status::portrait_cut_pic_load(int id, int grade)
{
    QString num;

    grade--;
    grade /= 5;
    grade++;
    portrait_cut_pic.append(QString("pet"));
    num = QString::number(id);
    portrait_cut_pic.append(num);
    portrait_cut_pic.append(QString("_level_"));
    num = QString::number(grade);
    portrait_cut_pic.append(num);
    portrait_cut_pic.append(QString("_cut"));
    portrait_cut_pic.append(QString(".png"));
    printf("\n**pet**  %s(), portrait_cut_pic =%s\n", "portrait_cut_pic_load",
           portrait_cut_pic.data());
}

void T_pet_status::disp_page(int page)
{
    QString text;
    QPainter p(this);

    p.setFont(QFont(QString("noah"), 12, 50, false));
    p.setPen(QColor(255, 255, 255));
    switch (page) {
    case 1: {
        puts("\n**pet**  display page 1 !!!");
        QPixmap back(QString("/mnt/Data/pe/icons/pet_status_page_1_back.png"));
        p.drawPixmap(156, 30, back);
        text = QString((QChar *)pet->nickname, pet->nickname_len);
        p.drawText(200, 56, text);
        QDateTime birth(QDate(pet->birth_year, pet->birth_month, pet->birth_day),
                        QTime(pet->birth_hour, pet->birth_minute, pet->birth_second));
        pet->age_hours = birth.secsTo(QDateTime::currentDateTime()) / 3600;
        text = QString::number(pet->age_hours);
        text.append(qApp->defaultCodec()->toUnicode("小时"));
        p.drawText(200, 82, text);
        text = QString::number(pet->birth_year);
        text.append(QString("-"));
        text.append(QString::number(pet->birth_month));
        text.append(QString("-"));
        text.append(QString::number(pet->birth_day));
        p.drawText(200, 106, text);
        printf("\n**pet**  birth year = %d\n", pet->birth_year);
        printf("\n**pet**  birth month = %d\n", pet->birth_month);
        printf("\n**pet**  birth day = %d\n", pet->birth_day);
        printf("\n**pet**  birth hour = %d\n", pet->birth_hour);
        printf("\n**pet**  birth minute = %d\n", pet->birth_minute);
        printf("\n**pet**  birth second = %d\n", pet->birth_second);
        text = QString::number(pet->grade);
        p.drawText(200, 131, text);
        text = QString::number(pet->experience);
        p.drawText(200, 156, text);
        break;
    }
    case 2: {
        puts("\n**pet**  display page 2 !!!");
        QPixmap back(QString("/mnt/Data/pe/icons/pet_status_page_2_back.png"));
        p.drawPixmap(156, 30, back);
        text = "";
        text.append(QString::number(pet->hunger));
        text.append(QString("/"));
        text.append(QString::number(pet->hunger_max));
        p.drawText(200, 57, text);
        text = "";
        text.append(QString::number(pet->cleanness));
        text.append(QString("/"));
        text.append(QString::number(pet->cleanness_max));
        p.drawText(200, 80, text);
        text = "";
        text.append(QString::number(pet->temper));
        text.append(QString("/"));
        text.append(QString::number(pet->temper_max));
        p.drawText(200, 103, text);
        text = "";
        text.append(QString::number(pet->health));
        text.append(QString("/"));
        text.append(QString::number(pet->health_max));
        p.drawText(200, 125, text);
        text = "";
        text.append(QString::number(pet->friendly));
        text.append(QString("/"));
        text.append(QString::number(pet->friendly_max));
        p.drawText(200, 149, text);
        text = "";
        text.append(QString::number(pet->energy));
        text.append(QString("/"));
        text.append(QString::number(pet->energy_max));
        p.drawText(200, 172, text);
        break;
    }
    case 3: {
        puts("\n**pet**  display page 3 !!!");
        QPixmap back(QString("/mnt/Data/pe/icons/pet_status_page_3_back.png"));
        p.drawPixmap(156, 30, back);
        text = "";
        text.append(QString::number(pet->force));
        p.drawText(200, 65, text);
        text = "";
        text.append(QString::number(pet->intelligence));
        p.drawText(200, 99, text);
        text = "";
        text.append(QString::number(pet->charm));
        p.drawText(200, 132, text);
        btn_force_add->show();
        btn_intelligence_add->show();
        btn_charm_add->show();
        btn_auto_distribute->show();
        break;
    }
    }
}

/* Applies the time the game was off (since the last save) to the values;
 * moves a birthday in the future back to now.
 * Vendor quirk: divides by force / charm / intelligence (traps when 0). */
void T_smart_role::shutdown_time_deal()
{
    puts("\n**pet**  shutdown tiem deal !!! ");
    QDateTime now = QDateTime::currentDateTime();
    QDateTime save_time(QDate(save_year, save_month, save_day),
                        QTime(save_hour, save_minute, save_second));
    int hours = save_time.secsTo(now) / 3600;
    printf("\n**pet**  shutdown hours : %d \n", hours);
    if (hours < 0)
        hours = -hours;
#ifdef NOAH_HOST_PORT
    /* no value of 0 to divide by; and no overflow after years */
    const int force = QMAX(1, this->force);
    const int charm = QMAX(1, this->charm);
    const int intelligence = QMAX(1, this->intelligence);
    if (hours > 10000)
        hours = 10000;
#endif
    if (now.secsTo(QDateTime(QDate(birth_year, birth_month, birth_day),
                             QTime(birth_hour, birth_minute, birth_second))) > 0) {
        puts("\n**pet**  birthday < system time, modify birthday = system time! ");
        birth_year = now.date().year();
        birth_month = now.date().month();
        birth_day = now.date().day();
        birth_hour = now.time().hour();
        birth_minute = now.time().minute();
        birth_second = now.time().second();
    }
#ifdef __mips__
    hunger -= (force + intelligence + charm) * grade * hours / force / 5;
#else
    hunger -= (force + intelligence + charm) * grade * hours / (force ? force : 1) / 5;
#endif
    if (hunger < hunger_min)
        hunger = hunger_min;
#ifdef __mips__
    cleanness -= (force + intelligence + charm) * grade * hours / charm / 5;
#else
    cleanness -= (force + intelligence + charm) * grade * hours / (charm ? charm : 1) / 5;
#endif
    if (cleanness < cleanness_min)
        cleanness = cleanness_min;
#ifdef __mips__
    temper -= (force + intelligence + charm) * grade * hours / intelligence / 5;
#else
    temper -= (force + intelligence + charm) * grade * hours / (intelligence ? intelligence : 1) / 5;
#endif
    if (temper < temper_min)
        temper = temper_min;
    friendly -= hours / 5;
    if (friendly < friendly_min)
        friendly = friendly_min;
}

QString T_smart_role::get_pet_nick_name()
{
    return QString((QChar *)pet->nickname, pet->nickname_len);
}

T_pet_status_shape::T_pet_status_shape()
    : QWidget(0, 0, 0)
{
    myButton *btn;

    setGeometry(0, 0, 320, 240);
    setBackgroundMode(NoBackground);
    QWidget *win = qApp->activeWindow();
    back = QPixmap::grabWindow(win->winId(), 0, 0, 320, 240);
    QPainter p(&back);
    p.drawPixmap(0, 0, QPixmap(QString("/mnt/Data/pe/icons/pet_status_shape_back.png")));
    index_max = pet->grade;
    index_max--;
    index_max /= 5;
    index_max++;
    printf("\n**pet**  %s(), index_max = %d\n", "T_pet_status_shape", index_max);
    index_cur = index_max;

    btn = new myButton(this, 0, 230, 61, 20, 20,
                                 "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                 "/mnt/Data/pe/icons/public/btn_press_close.png",
                                 0, 64, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));

    btn_prev = new myButton(this, 0, 47, 104, 17, 33,
                            "/mnt/Data/pe/icons/btn_origin_pet_shape_left_arrow.png",
                            "/mnt/Data/pe/icons/btn_press_pet_shape_left_arrow.png",
                            0, 0,
                            "/mnt/Data/pe/icons/btn_disable_pet_shape_left_arrow.png", true);
    connect(btn_prev, SIGNAL(clicked()), this, SLOT(btn_prev_clicked()));
    if (index_max < 2)
        btn_prev->set_enable(false);

    btn_next = new myButton(this, 0, 257, 104, 17, 33,
                            "/mnt/Data/pe/icons/btn_origin_pet_shape_right_arrow.png",
                            "/mnt/Data/pe/icons/btn_press_pet_shape_right_arrow.png",
                            0, 0,
                            "/mnt/Data/pe/icons/btn_disable_pet_shape_right_arrow.png", false);
    connect(btn_next, SIGNAL(clicked()), this, SLOT(btn_next_clicked()));
}

T_pet_status_shape::~T_pet_status_shape()
{
}

void T_pet_status_shape::disp_page(int index)
{
    QPainter p(this);
    QPixmap pic;

    p.drawPixmap(0, 0, back);
    pic = portrait_pic_load(pet->id, index);
    int x = (320 - pic.size().width()) / 2;
    int y = (240 - pic.size().height()) / 2;
    p.drawPixmap(x, y, pic);
}

QPixmap T_pet_status_shape::portrait_pic_load(int id, int level)
{
    QString num;
    QString file;

    file.append(QString("/mnt/Data/pe/icons/portrait/"));
    file.append(QString("pet"));
    num = QString::number(id);
    file.append(num);
    file.append(QString("_level_"));
    num = QString::number(level);
    file.append(num);
    file.append(QString(".png"));
    return QPixmap(file);
}

void T_upgrade_congratulation::timerOutDone()
{
    QPainter p(this);

    frame++;
    if (frame < 46) {
        p.drawPixmap(0, 0, get_animation_pixmap(frame));
    } else {
        can_close = true;
        frame = 28;
        p.drawPixmap(0, 0, get_animation_pixmap(frame));
    }
}

void congratulation_show()
{
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( UPGRADE_PIC_FILE ), "r")) == NULL) {
        puts("\n**PET**  WARNING : no upgrade_pic.dat !");
    } else {
        fclose(fp);
        T_upgrade_congratulation *w = new T_upgrade_congratulation();
        w->show();
    }
}

void T_smart_role::temper_add(int n)
{
    int dec;
    int hours = times_passed(value_time);
    dec = (force + intelligence + charm) * grade * hours / intelligence;
    temper = temper - dec + n;
    if (temper < temper_min)
        temper = temper_min;
    if (temper > temper_max)
        temper = temper_max;
    if ((float)temper / (float)temper_max < 0.3) {
        dec = (force + intelligence + charm) * grade * hours * 3 / 2 / intelligence;
        health = health - dec;
    } else {
        dec = (force + intelligence + charm) * grade * hours * 6 / 5 / intelligence;
        health = health - dec;
    }
    if (health < health_min)
        health = health_min;
    if (health > health_max)
        health = health_max;
    pet_save(pet);
}

void T_smart_role::friendly_add(int n)
{
    int hours = times_passed(friendly_time);
    friendly -= hours * 2;
    friendly += n;
    if (friendly < friendly_min)
        friendly = friendly_min;
    if (friendly > friendly_max)
        friendly = friendly_max;
    pet_save(pet);
}

/* Every 3 minutes: updates the values and saves everything. */
void T_smart_role::timerOutDone()
{
    if (active) {
        energy_add(0);
        hunger_add(0);
        thirst_add(0);
        cleanness_add(0);
        temper_add(0);
        friendly_add(0);
        health_add(0);
    }
    NsrFile *nsr = get_nsrhandle();
    nsr->save();
    res_pack->close_home();
    res_pack->close_arms();
    reSave->ress_Save();
    pet_save(this);
    sync();
}

void T_smart_role::health_add(int n)
{
    if ((float)hunger / (float)hunger_max > 0.5f
        && (float)cleanness / (float)cleanness_max > 0.5f
        && (float)temper / (float)temper_max > 0.5f) {
        int hours = times_passed(health_time);
        health += hours * 2;
    }
    health += n;
    if (health <= health_min) {
        printf("\n**pet**  health value = %d\n", health);
        puts("\n**pet**  pet dead !!!");
        health = health_min;
    }
    if (health > health_max)
        health = health_max;
    pet_save(pet);
}

void T_pet_status_shape::btn_next_clicked()
{
    if (index_cur < index_max) {
        index_cur++;
        update(64, 54, 192, 136);
        btn_prev->set_enable(true);
        if (index_cur == index_max)
            btn_next->set_enable(false);
    }
}

/* Writes the saved block of role to the save file: length (4 bytes), the
 * block, check flag, check code. The check flag is always 0 (no check). */
int pet_save(T_smart_role *role)
{
    if (role == NULL)
        return -1;

    puts("\n**PET**  WARNING: 开始保存宠物数据 !!!");
    QDateTime now = QDateTime::currentDateTime();
    role->save_year = now.date().year();
    role->save_month = now.date().month();
    role->save_day = now.date().day();
    role->save_hour = now.time().hour();
    role->save_minute = now.time().minute();
    role->save_second = now.time().second();
    role->version = PET_DATA_VERSION;
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( PET_DATA_FILE ), "w")) == NULL) {
        printf("\n**PET**  open %s , error !!!\n", PET_DATA_FILE);
        return -1;
    }
    int len = PET_DATA_SIZE;
    len += 2;
    fwrite(&len, 1, 4, fp);
    printf("\n**PET**  WARNING: 数据长度信息: %d字节 !!!\n", 4);
    printf("\n**PET**  WARNING: 总数据长度: %d !!!\n", len);
    len -= 2;
    fwrite(&role->data_head, 1, len, fp);
    printf("\n**PET**  WARNING: 宠物信息数据长度: %d字节 !!!\n", len);
    unsigned char code;
    unsigned char check;
    code = 0;
    check = 0;
    puts("\n**PET**  WARNING: 校验码信息长度: 2字节 !!!");
    if (check) {
        pet_save_check_code_generate((const unsigned char *)&role->data_head, len, &code);
        printf("\n**PET**  WARNING: 校验码有效 !!!, check code = 0x%x\n", code);
    } else {
        puts("\n**PET**  WARNING: 校验码无效 !!!");
    }
    fwrite(&check, 1, 1, fp);
    fwrite(&code, 1, 1, fp);
    fclose(fp);
    puts("\n**PET**  WARNING: 保存宠物数据OK !!!");
    sync();
    return 0;
}

/* Reads the save file: *data = new[] block, *len = its length without the
 * two check bytes. 0 or -1.
 * Vendor quirk: the file is left open on the error paths. */
int pet_data_file_read(char **data, int *len)
{
    if (data == NULL)
        return -1;

    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( PET_DATA_FILE ), "r")) == NULL) {
        printf("\n**PET**  open %s , error !!!\n", PET_DATA_FILE);
        return -1;
    }
    puts("\n**PET**  WARNING: 开始从文件读入宠物数据 !!!");
    fseek(fp, 0, SEEK_END);
    int file_size = ftell(fp);
    if (file_size < 6) {
        puts("\n**PET**  ERROR: file_size < 6 !!!");
        return -1;
    }
    fseek(fp, 0, SEEK_SET);
    int size;
    fread(&size, 1, 4, fp);
    if (size + 4 != file_size) {
        puts("\n**PET**  ERROR: 文件大小和数据块大小不一致 !!!");
        return -1;
    }
    unsigned char *buf = new unsigned char[size];
    fread(buf, 1, size, fp);
    fclose(fp);
    unsigned char check = buf[size - 2];
    unsigned char code = buf[size - 1];
    if (check) {
        puts("\n**PET**  WARNING: 检验数据 !!!");
        if (pet_data_valid_check(buf, size - 2, code) != 0) {
            delete[] buf;
            puts("\n**PET**  ERROR: 检验数据错误 !!!");
            return -1;
        }
        printf("\n**PET**  WARNING: 检验数据OK !!!, check code = 0x%x\n", code);
    } else {
        puts("\n**PET**  WARNING: 不检验数据 !!!");
    }
    *data = (char *)buf;
    *len = size - 2;
    printf("\n**PET**  WARNING: 读出数据OK, 长度: %d !!!\n", *len);
    return 0;
}

/* Raises the grade while experience and the potential points allow it. */
void T_smart_role::update_grade()
{
    int potential_need[3] = { 40, 80, 120 };
    int total;
    int need = 0;
    int g = grade;
    int i;
    int step = 10;
    bool upgraded = false;

    if (grade < grade_max) {
        for (i = 0; g >= step; i++) {
            need += potential_need[i] * step;
            g -= step;
        }
        need += potential_need[i] * g;
        total = history_potential + potential;
        while (grade < grade_max && total >= need && experience >= experience_data[grade]) {
            grade++;
            need += potential_need[(grade - 1) / step];
            upgraded = true;
        }
        if (upgraded) {
            congratulation_show();
            pet->walk_animation_pic_load();
            pet->energy_value_init();
            pet->hunger_value_init();
            pet->cleanness_value_init();
            pet->friendly_value_init();
        } else if (experience >= experience_data[grade]) {
            myMessageBox *box = new myMessageBox(0, 0, 320, 240,
                                                 "/mnt/Data/pe/icons/experience_ok_tip.png",
                                                 242, 58, 21, 21,
                                                 "/mnt/Data/pe/icons/btn_origin_tip_quit.png",
                                                 "/mnt/Data/pe/icons/btn_press_tip_quit.png",
                                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
            box->show();
        } else if (total >= need) {
            myMessageBox *box = new myMessageBox(0, 0, 320, 240,
                                                 "/mnt/Data/pe/icons/potential_ok_tip.png",
                                                 242, 58, 21, 21,
                                                 "/mnt/Data/pe/icons/btn_origin_tip_quit.png",
                                                 "/mnt/Data/pe/icons/btn_press_tip_quit.png",
                                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
            box->show();
        }
    }
}

void T_smart_role::experience_add(int n)
{
    experience += n;
    update_grade();
    pet_save(pet);
}

/* Loads the pet from the save file into a new global pet. 0 or -1. */
int pet_load()
{
    char *data = NULL;
    int len;

    puts("\n**PET**  WARNING: 开始加载宠物数据 !!!");
    if (pet_data_file_read(&data, &len) == 0) {
        pet = new T_smart_role(false, 1, T_VOCATION_0);
        if (pet_version_convert(pet, data, len) == 0) {
            pet->walk_animation_pic_free();
            pet->walk_animation_pic_load();
            pet->shutdown_time_deal();
            delete[] data;
            puts("\n**PET**  WARNING: 开始加载宠物数据OK !!!");
            return 0;
        } else {
            delete pet;
            delete[] data;
            puts("\n**PET**  WARNING: 开始加载宠物数据失败 !!!");
            return -1;
        }
    } else {
        puts("\n**PET**  WARNING: 加载宠物数据失败 !!!");
        return -1;
    }
}

void T_pet_status::btn_intelligence_add_click()
{
    if (pet->potential > 0) {
        intelligence_add();
        refresh_after_add();
        potential_button_status_set();
    }
}

void T_pet_status::btn_charm_add_click()
{
    if (pet->potential > 0) {
        charm_add();
        refresh_after_add();
        potential_button_status_set();
    }
}

void T_pet_status::btn_auto_distribute_click()
{
    if (pet->potential > 0) {
        while (pet->potential > 0) {
            force_add();
            intelligence_add();
            charm_add();
        }
        refresh_after_add();
        potential_button_status_set();
    }
}

/* Copies the saved block data (len bytes, version at +4) into role and runs
 * the version converters. 0 or -1. */
int pet_version_convert(T_smart_role *role, const char *data, int len)
{
    int new_size;
    int convert_func_max;
    int first_func_index;
    int cur_version;
    int old_version;
    int i;

    puts("\n**PET**  WARNING: 开始宠物数据版本转换 !!!");
    cur_version = role->version;
    old_version = *(int *)(data + 4);
    printf("\n**PET**  WARNING: 当前版本: %d !!!\n", cur_version);
    printf("\n**PET**  WARNING: 旧版本: %d !!!\n", old_version);
    if (old_version < PET_DATA_VERSION_BASE) {
        puts("\n**PET**  ERROR: old version < PET_DATA_VERSION_BASE !!!");
        return -1;
    }
    if (cur_version < old_version) {
        puts("\n**PET**  ERROR: cur version < old version !!!");
        return -1;
    }
    new_size = PET_DATA_SIZE;
    printf("\n**PET**  新数据大小 = %d\n", new_size);
    printf("\n**PET**  旧数据大小 = %d\n", len);
    memcpy(&role->data_head, data, len);
    role->version = cur_version;
    if (cur_version == old_version) {
        if (new_size != len) {
            puts("\n**PET**  ERROR: 版本相同, 但数据大小不匹配 !!!");
            return -1;
        }
        puts("\n**PET**  宠物数据版本转换 OK !!!");
        return 0;
    }
    convert_func_max = 1;
    if (convert_func_max < 1) {
        puts("\n**PET**  ERROR: convert_func_max < 1 !!!");
        return -1;
    }
    first_func_index = old_version - PET_DATA_VERSION_BASE;
    if (first_func_index < 0 || first_func_index >= convert_func_max) {
        puts("\n**PET**  ERROR: ((first_func_index < 0) || (first_func_index >= convert_func_max)) !!!");
        return -1;
    }
    for (i = first_func_index; i < convert_func_max; i++) {
        if (version_convert_func_array[i](role) != 0)
            return -1;
    }
    puts("\n**PET**  宠物数据版本转换 OK !!!");
    return 0;
}
