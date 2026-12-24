/*
 * room.cpp: the pet's home (vendor TU 0x5f2060..0x611710): T_room,
 * myMessageBox, next_page_tip, tip_flag, T_pet_status_tip and the free
 * helpers, in vendor address order.
 */
#include <iostream>
#include <qapplication.h>
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */
#include <qtimer.h>
#include <qimage.h>
#include <qtextcodec.h>
#include <qbitmap.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "backpack.h"
#include "nsrfile.h"
#include "qpettasklist.h"
#include "qpetnwfplayer.h"
#include "randtrigger.h"
#include "petrole.h"
#include "room.h"
#include "mybutton.h"
#include "mypopmenu.h"
#include "decorateobj.h"
#include "respack.h"
#include "sysset.h"
#include "startwin.h"
#include "qpetsoundplayer.h"
#include "qmydatabase.h"
#include "inifile.h"
#include "ressave.h"
#include "QScreenWindows.h"
#include "pecommon.h"

/* .bss in definition order: 0x73ac90 up to 0x73acb8 */
T_room *bathroom;
T_room *parlor;
T_room *bedroom;
QWidget *dialog_base_win;
T_pet_status_tip *pet_status_pad_win;
bool T_room::at_home;
QDateTime T_room::at_home_start_time = QDateTime::currentDateTime();
QPixmap *scene_layer_1_pixmap_backup;
std::list<void *> *res_list;

std::list<void *>::iterator *T_room::decoration_seek(std::list<void *> *l, DecorateObject *obj)
{
    std::list<void *>::iterator *it = new std::list<void *>::iterator;
    for (*it = l->begin(); *it != l->end(); (*it)++) {
        DecorateObject *cur = (DecorateObject *)**it;
        if (cur == obj)
            return it;
    }
    delete it;
    return NULL;
}

T_room::T_room(int a, int kind, int wall_h, int floor_h, int e, int f)
    : QWidget(0, 0, 0)
{
    flag_484 = true;
    flag_485 = false;
    menu_base_hidden = false;
    flag_487 = false;
    flag_488 = false;
    flag_489 = false;
    energy_obj = NULL;
    obj_490 = NULL;
    outPort_frame = 0;
    outPort_x = 15;
    outPort_y = 170;
    outPort_w = 40;
    outPort_h = 30;
    res_list = (std::list<void *> *)res_pack->get_DecorateList();
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_ACTUAL(this, size())
    setBackgroundMode(NoBackground);
    room_a = a;
    room_kind = kind;
    wall_height = wall_h;
    floor_height = floor_h;
    pet_x0 = e;
    pet_y0 = f;
    mode = 0;
    scene_x = 0;
    scene_y = 0;
    floor_top = 195 - pet->walk_size.height();
    floor_top2 = floor_top + 30;
    decoration_list_create();
    room_width_calculate();
    layer_1_pixmap = new QPixmap(room_width, wall_h + floor_h);
    layer_2_pixmap = new QPixmap(room_width, wall_h + floor_h);
    layer_3_pixmap = new QPixmap(room_width, wall_h + floor_h);
    layer_4_pixmap = new QPixmap(room_width, wall_h + floor_h);
    scene_pixmap = new QPixmap(room_width, wall_h + floor_h);
    scene_pixmap2 = new QPixmap(room_width, wall_h + floor_h);
    screen_pixmap = new QPixmap(320, 240);
    scene_painter.begin(scene_pixmap);
    scene_painter2.begin(scene_pixmap2);
    screen_painter.begin(this);
    create_layer_1_pixmap();
    create_layer_2_pixmap();
    create_layer_3_pixmap();
    create_layer_4_pixmap();
    combine_layers_to_scenePixmap();
    if (kind == 1)
        outPort_timer = new QTimer(this);
    else
        outPort_timer = NULL;
    dialog_event_interval = 30000;
    dialog_event_timer = new QTimer(this);
    connect(dialog_event_timer, SIGNAL(timeout()), this, SLOT(dialog_event_timerOut()));
    dialog_event_timer->start(dialog_event_interval);
    pet_moving_timer = new QTimer(this);
    connect(pet_moving_timer, SIGNAL(timeout()), this, SLOT(pet_moving_timerOut()));
    scene_moving_timer = new QTimer(this);
    connect(scene_moving_timer, SIGNAL(timeout()), this, SLOT(scene_moving_timerOut()));
    energy_grow_timer = new QTimer(this);
    connect(energy_grow_timer, SIGNAL(timeout()), this, SLOT(energy_grow_timerOut()));
    btn_menu = new myButton(this, 0, 255, 210, 65, 30, "/mnt/Data/pe/icons/btn_origin_home_menu.png",
                            "/mnt/Data/pe/icons//btn_press_home_menu.png", 0, 0x40, 0, true);
    connect(btn_menu, SIGNAL(clicked()), this, SLOT(btn_menu_click()));
    btn_ok = new myButton(this, 0, 255, 210, 65, 30, "/mnt/Data/pe/icons/btn_origin_home_ok.png",
                          "/mnt/Data/pe/icons/btn_press_home_ok.png", 0, 0x40, 0, true);
    connect(btn_ok, SIGNAL(clicked()), this, SLOT(btn_ok_click()));
    btn_ok->hide();
    btn_left_arrow = new myButton(this, 0, 0, 0, 16, 22,
                                  "/mnt/Data/pe/icons/btn_origin_left_arrow.png",
                                  "/mnt/Data/pe/icons/btn_press_left_arrow.png", 0, 0x40, 0, true);
    connect(btn_left_arrow, SIGNAL(clicked()), this, SLOT(btn_left_arrow_click()));
    btn_left_arrow->hide();
    btn_right_arrow = new myButton(this, 0, 0, 0, 16, 22,
                                   "/mnt/Data/pe/icons/btn_origin_right_arrow.png",
                                   "/mnt/Data/pe/icons/btn_press_right_arrow.png", 0, 0x40, 0,
                                   true);
    connect(btn_right_arrow, SIGNAL(clicked()), this, SLOT(btn_right_arrow_click()));
    btn_right_arrow->hide();
    menu_base = new myPopMenu(this);
    menu_base->setGeometry(34, 210, 216, 18);
    connect(menu_base, SIGNAL(clicked(void *)), this, SLOT(menu_base_click(void *)));
    menu_base->insertItem(0, 0, 36, 18, "/mnt/Data/pe/icons/menu_base_status_origin.png",
                          "/mnt/Data/pe/icons/menu_base_status_press.png",
                          "/mnt/Data/pe/icons/menu_base_status_disable.png", true, (void *)1);
    menu_base->insertItem(36, 0, 36, 18, "/mnt/Data/pe/icons/menu_base_article_origin.png",
                          "/mnt/Data/pe/icons/menu_base_article_press.png",
                          "/mnt/Data/pe/icons/menu_base_article_disable.png", true, (void *)2);
    menu_base->insertItem(72, 0, 36, 18, "/mnt/Data/pe/icons/menu_base_decorate_origin.png",
                          "/mnt/Data/pe/icons/menu_base_decorate_press.png",
                          "/mnt/Data/pe/icons/menu_base_decorate_disable.png", true, (void *)4);
    menu_base->insertItem(108, 0, 36, 18, "/mnt/Data/pe/icons/menu_base_task_origin.png",
                          "/mnt/Data/pe/icons/menu_base_task_press.png",
                          "/mnt/Data/pe/icons/menu_base_task_disable.png", true, (void *)5);
    menu_base->insertItem(144, 0, 36, 18, "/mnt/Data/pe/icons/menu_base_help_origin.png",
                          "/mnt/Data/pe/icons/menu_base_help_press.png",
                          "/mnt/Data/pe/icons/menu_base_help_disable.png", true, (void *)6);
    menu_base->insertItem(180, 0, 36, 18, "/mnt/Data/pe/icons/menu_base_system_origin.png",
                          "/mnt/Data/pe/icons/menu_base_system_press.png",
                          "/mnt/Data/pe/icons/menu_base_system_disable.png", true, (void *)7);
    menu_base->hide();
    menu_operate = new myPopMenu(this);
    menu_operate->setGeometry(0, 0, 39, 54);
    connect(menu_operate, SIGNAL(clicked(void *)), this, SLOT(menu_operate_click(void *)));
    menu_item_move = menu_operate->insertItem(0, 0, 39, 18, "/mnt/Data/pe/icons/menu_operate_move_origin.png",
                                  "/mnt/Data/pe/icons/menu_operate_move_press.png",
                                  "/mnt/Data/pe/icons/menu_operate_move_disable.png", true, (void *)1);
    menu_item_replace = menu_operate->insertItem(0, 18, 39, 18, "/mnt/Data/pe/icons/menu_operate_replace_origin.png",
                                  "/mnt/Data/pe/icons/menu_operate_replace_press.png",
                                  "/mnt/Data/pe/icons/menu_operate_replace_disable.png", true, (void *)2);
    menu_item_delete = menu_operate->insertItem(0, 36, 39, 18, "/mnt/Data/pe/icons/menu_operate_delete_origin.png",
                                  "/mnt/Data/pe/icons/menu_operate_delete_press.png",
                                  "/mnt/Data/pe/icons/menu_operate_delete_disable.png", true, (void *)3);
    menu_operate->hide();
    if (IsFirstIn()) {
        QPixmap hint((QString("/mnt/Data/pe/icons/public/MailHint.png")));
        if (!hint.isNull()) {
            QPixmap back(hint.width(), hint.height());
            bitBlt(&back, 0, 0, scene_pixmap, 0, 240 - hint.height(), back.width(), back.height(),
                   CopyROP, false);
            QPixmap front(back);
            bitBlt(&front, 0, 0, &hint, 0, 0, -1, -1, CopyROP, false);
            mail_tip = new tip_flag(this, 0, 240 - hint.height(), &front, &back);
        }
    }
}

void T_room::room_width_calculate()
{
    /* Vendor: three (or four) unused locals (frame of 32 bytes) */
    int i, j, k;

    room_width = 320;
    room_width = 320;
}

void T_room::menu_base_hide()
{
    menu_base_hidden = true;
    menu_base->hide();
}

void T_room::dialog_event_gossip_ok_click()
{
    puts("\n**PET**  dialog_event_gossip_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_ignore();
}

void T_room::sys_env_set_reserved()
{
    G_sys_env.reserved[0] = 1;
}

bool compFunction(void *a, void *b)
{
    if (((DecorateObject *)a)->x_coordinate < ((DecorateObject *)b)->x_coordinate)
        return true;
    return false;
}

void myMessageBox::dialog_text_end()
{
}

void myMessageBox::dialog_scroll_end()
{
    text_view->hide();
    if (button_0 != NULL)
        button_0->show();
    if (button_1 != NULL)
        button_1->show();
    if (button_2 != NULL)
        button_2->show();
}

void T_pet_status_tip::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        delete this;
        break;
    }
}

myMessageBox::~myMessageBox()
{
}

next_page_tip::~next_page_tip()
{
}

tip_flag::~tip_flag()
{
}

void T_room::paintEvent(QPaintEvent *)
{
    if (flag_484) {
        flag_484 = false;
        screen_painter.drawPixmap(0, 0, *scene_pixmap, scene_x, scene_y, -1, -1);
        QPainter p(screen_pixmap);
        p.drawPixmap(0, 0, *scene_pixmap, scene_x, scene_y, 320, 240);
        pet->init_show(&screen_painter, pet_x0, pet_y0, 0, 1);
        screen_painter.drawPixmap(0, 0, *layer_4_pixmap, scene_x, scene_y, -1, -1);
    } else {
        QPixmap buf(320, 240);
        QPainter p;
        p.begin(&buf);
        p.drawPixmap(0, 0, *scene_pixmap, scene_x, scene_y, -1, -1);
        if (flag_487 || flag_488) {
            DecorateObject *obj;
            if (flag_487)
                obj = energy_obj;
            else
                obj = obj_490;
            if (obj != NULL) {
                char path[256];
                strcpy(path, "/mnt/Data/pe/icons");
                strcat(path, "/walk_animation/");
                strcat(path, pet->walk_pic[0][0]);
                QPixmap pic((QString(path)));
                p.drawPixmap(obj->x_coordinate + (obj->put_length - pet->walk_size.width()) / 2,
                             wall_height - pet->walk_size.height() * 2 / 3, pic, 0, 0, -1, -1);
                pic = obj->getPicture();
                p.drawPixmap(obj->x_coordinate, wall_height, pic, 0,
                             wall_height - obj->y_coordinate, -1, -1);
            }
        } else {
            if (mode != 1)
                pet->show(&p);
        }
        p.drawPixmap(0, 0, *layer_4_pixmap, scene_x, scene_y, -1, -1);
        screen_painter.drawPixmap(0, 0, buf, 0, 0, -1, -1);
        if (flag_487)
            sleep_energy_grow_disp();
    }
    if (menu_base_hidden) {
        menu_base_hidden = false;
    } else {
        if (!at_home) {
            puts("\n**PET**  go home! set at home flag , set begin time point.");
            at_home = true;
            at_home_start_time = QDateTime::currentDateTime();
            dialog_event_timer->start(dialog_event_interval);
        }
        if (flag_485) {
            puts("\n**PET**  return from menu function.");
            flag_485 = false;
            dialog_event_timer->start(dialog_event_interval);
        }
    }
}

/* tiles the wall paper (ID class 0x00xxxx) of layer 1 */
void T_room::pave_wall(QPixmap *pix)
{
    QPainter p;
    std::list<void *>::iterator it;

    p.begin(pix);
    for (it = layer_1_list.begin(); it != layer_1_list.end(); it++) {
        DecorateObject *obj = (DecorateObject *)*it;
        int type = obj->getID() & 0xff0000;
        if (type == 0) {
            QPixmap pic;
            pic = obj->getPicture();
            if (pic.isNull())
                printf("\n**PET**  picture is null !       decoration id: %d \n", obj->getID());
            move_step = obj->put_length;
            printf("\n**PET**  wall paper unit width = %d\n", move_step);
            if (move_step > 0) {
                int x;
                int y;
                for (y = 0; y < wall_height; y += obj->put_width)
                    for (x = 0; x < room_width; x += obj->put_length)
                        p.drawPixmap(x, y, pic);
            }
            break;
        }
    }
}

void T_room::combine_layers_to_scenePixmap()
{
    scene_painter.drawPixmap(0, 0, *layer_1_pixmap);
    scene_painter.drawPixmap(0, 0, *layer_2_pixmap);
    scene_painter.drawPixmap(0, 0, *layer_3_pixmap);
}

void T_room::create_layer_3_pixmap()
{
    std::list<void *>::iterator it;
    QPixmap pic;
    QPainter p;

    p.begin(layer_3_pixmap);
    for (it = layer_3_list.begin(); it != layer_3_list.end(); it++) {
        DecorateObject *obj = (DecorateObject *)*it;
        pic = obj->getPicture();
        if (pic.isNull())
            printf("\n**PET** WARNING : picture is null !       decoration id: %d \n", obj->getID());
        bitBlt(layer_3_pixmap, obj->x_coordinate, obj->y_coordinate, &pic, 0, 0, -1, -1,
               CopyROP, false);
    }
    QImage img;
    img = *layer_3_pixmap;
    img.setAlphaBuffer(true);
    *layer_3_pixmap = img;
}

void T_room::pet_hide()
{
    screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *scene_pixmap,
                              scene_x + pet->pos_x, scene_y + pet->pos_y,
                              pet->walk_size.width(), pet->walk_size.height());
    screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *layer_4_pixmap,
                              scene_x + pet->pos_x, scene_y + pet->pos_y,
                              pet->walk_size.width(), pet->walk_size.height());
}

T_room::~T_room()
{
    scene_painter.end();
    scene_painter2.end();
    screen_painter.end();
    delete layer_1_pixmap;
    delete layer_2_pixmap;
    delete layer_3_pixmap;
    delete layer_4_pixmap;
    delete scene_pixmap;
    delete scene_pixmap2;
    delete screen_pixmap;
    if (pet_status_pad_win != NULL)
        delete pet_status_pad_win;
}

void T_room::btn_left_arrow_click()
{
    QPixmap pix;
    DecorateObject *obj = (DecorateObject *)*cur_iter;
    erase_decoraton_pixmap(obj);
    if (left_obj != NULL)
        erase_decoraton_pixmap(left_obj);
    if (left_obj == NULL) {
        pix = obj->getPicture();
        draw_decoraton_to_layerPixmap(pix, obj->x_coordinate - move_step, obj->y_coordinate, 0);
        obj->setCoordinate(obj->x_coordinate - move_step, obj->y_coordinate);
        printf("\n**PET**  object moved, cur decoration x = %d, y = %d\n", obj->x_coordinate,
               obj->y_coordinate);
    } else {
        pix = obj->getPicture();
        draw_decoraton_to_layerPixmap(pix, left_obj->x_coordinate, obj->y_coordinate, 0);
        obj->setCoordinate(left_obj->x_coordinate, obj->y_coordinate);
        pix = left_obj->getPicture();
        draw_decoraton_to_layerPixmap(pix, left_obj->x_coordinate + obj->put_length,
                                      left_obj->y_coordinate, 0);
        left_obj->setCoordinate(left_obj->x_coordinate + obj->put_length,
                                left_obj->y_coordinate);
        printf("\n**PET**  object moved, cur decoration x = %d, y = %d\n", obj->x_coordinate,
               obj->y_coordinate);
        printf("\n**PET**  object moved, swap_left decoration x = %d, y = %d\n",
               left_obj->x_coordinate, left_obj->y_coordinate);
    }
    combine_layers_to_scenePixmap();
    arrow_button_deal();
}

void T_room::btn_right_arrow_click()
{
    QPixmap pix;
    DecorateObject *obj = (DecorateObject *)*cur_iter;
    erase_decoraton_pixmap(obj);
    if (right_obj != NULL)
        erase_decoraton_pixmap(right_obj);
    if (right_obj == NULL) {
        pix = obj->getPicture();
        draw_decoraton_to_layerPixmap(pix, obj->x_coordinate + move_step, obj->y_coordinate, 0);
        obj->setCoordinate(obj->x_coordinate + move_step, obj->y_coordinate);
        printf("\n**PET**  object moved, cur decoration x = %d, y = %d\n", obj->x_coordinate,
               obj->y_coordinate);
    } else {
        pix = right_obj->getPicture();
        draw_decoraton_to_layerPixmap(pix, obj->x_coordinate, right_obj->y_coordinate, 0);
        right_obj->setCoordinate(obj->x_coordinate, right_obj->y_coordinate);
        pix = obj->getPicture();
        draw_decoraton_to_layerPixmap(pix, obj->x_coordinate + right_obj->put_length,
                                      obj->y_coordinate, 0);
        obj->setCoordinate(obj->x_coordinate + right_obj->put_length, obj->y_coordinate);
        printf("\n**PET**  object moved, cur decoration x = %d, y = %d\n", obj->x_coordinate,
               obj->y_coordinate);
        printf("\n**PET**  object moved, swap decoration x = %d, y = %d\n",
               right_obj->x_coordinate, right_obj->y_coordinate);
    }
    combine_layers_to_scenePixmap();
    arrow_button_deal();
}

void T_room::decoration_list_create()
{
    std::list<void *>::iterator it;

    for (it = res_list->begin(); it != res_list->end(); it++) {
        DecorateObject *obj = (DecorateObject *)*it;
        if (obj->getVerdict() == 1) {
            if (obj->getRoom() == room_kind) {
                int pos = obj->position;
                if (pos == 4 || pos == 5) {
                    layer_1_list.push_back(obj);
                } else if (pos == 3) {
                    layer_4_list.push_back(obj);
                } else if (pos == 2) {
                    layer_3_list.push_back(obj);
                } else if (pos == 6) {
                    energy_obj = obj;
                    layer_3_list.push_back(obj);
                } else if (pos == 7) {
                    obj_490 = obj;
                    layer_3_list.push_back(obj);
                } else {
                    layer_2_list.push_back(obj);
                }
            }
        }
    }
    layer_2_list.sort(compFunction);
#ifdef __mips__
    printf("\n**PET**  list decoration layer 1 = 0x%x\n", (unsigned int)&layer_1_list);
#else
    printf("\n**PET**  list decoration layer 1 = %p\n", (void *)&layer_1_list);
#endif
    printf("\n**PET**  list decoration layer 1 ammount = %d\n", layer_1_list.size());
#ifdef __mips__
    printf("\n**PET**  list decoration layer 2 = 0x%x\n", (unsigned int)&layer_2_list);
#else
    printf("\n**PET**  list decoration layer 2 = %p\n", (void *)&layer_2_list);
#endif
    printf("\n**PET**  list decoration layer 2 ammount = %d\n", layer_2_list.size());
#ifdef __mips__
    printf("\n**PET**  list decoration layer 3 = 0x%x\n", (unsigned int)&layer_3_list);
#else
    printf("\n**PET**  list decoration layer 3 = %p\n", (void *)&layer_3_list);
#endif
    printf("\n**PET**  list decoration layer 3 ammount = %d\n", layer_3_list.size());
#ifdef __mips__
    printf("\n**PET**  list decoration layer 4 = 0x%x\n", (unsigned int)&layer_4_list);
#else
    printf("\n**PET**  list decoration layer 4 = %p\n", (void *)&layer_4_list);
#endif
    printf("\n**PET**  list decoration layer 4 ammount = %d\n", layer_4_list.size());
}

void T_room::dialog_event_forest_ignore_click()
{
    puts("\n**PET**  dialog_event_forest_ignore_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_ignore();
}

void T_room::dialog_event_ignore()
{
    delete dialog_base_win;
    dialog_event_timer->start(dialog_event_interval, false);
}

void T_room::dialog_event_articles_ignore_click()
{
    puts("\n**PET**  dialog_event_articles_ignore_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_ignore();
}

void T_room::outPort_timerOut()
{
    int x = outPort_x;
    int y = outPort_y;
    QPixmap frame;

    frame = get_outPort_animation_pixmap(outPort_frame);
    outPort_frame++;
    if (outPort_frame > 2)
        outPort_frame = 0;
    if (!frame.isNull()) {
        QPixmap pix;
        int w = frame.width();
        int h = frame.height();
        pix.resize(w, h);
        QPainter p(&pix);
        p.drawPixmap(0, 0, *scene_pixmap, scene_x + x, scene_y + y, w, h);
        p.drawPixmap(0, 0, frame);
        QRect r;
        QRect port_rect(x, y, w, h);
        r = port_rect.intersect(QRect(pet->pos_x, pet->pos_y, pet->walk_size.width(),
                                      pet->walk_size.height()));
        if (r.isValid()) {
            char path[256];
            strcpy(path, "/mnt/Data/pe/icons");
            strcat(path, "/walk_animation/");
            strcat(path, pet->walk_pic[pet->walk_dir][pet->walk_frame]);
            QPixmap pic((QString(path)));
            p.drawPixmap(r.x() - x, r.y() - y, pic, r.x() - pet->pos_x, r.y() - pet->pos_y,
                         r.width(), r.height());
        }
        p.end();
        screen_painter.drawPixmap(x, y, pix);
        screen_painter.drawPixmap(x, y, *layer_4_pixmap, scene_x + x, scene_y + y, w, h);
    }
}

void T_room::sleep_energy_grow_disp()
{
    QPainter p(this);
    p.drawPixmap(205, 185, QPixmap(QString("/mnt/Data/pe/icons/track.png")));
    p.drawPixmap(247, 194, get_bar_pixmap(pet->energy, pet->energy_max,
                                          QString("/mnt/Data/pe/icons/status_tip_slot_blue.png")));
}

void next_page_tip::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    p.drawPixmap(0, 0, pix_0);
    count++;
}

void T_room::road_data_generate(int x1, int y1, int x2, int y2)
{
    int nx = 0;
    int ny1 = 0;
    int ny2 = 0;
    int *dx = NULL;
    int *dy1 = NULL;
    int *dy2 = NULL;
    int y;
    int i;

    pet->road.count = 0;
    pet->road.cur = 0;
    delete[] pet->road.pts;
    y = y1;
    if (y1 < floor_top) {
        dy1 = road_data_generate_inter(y1, floor_top, &ny1);
        y = floor_top;
    }
    dx = road_data_generate_inter(x1, x2, &nx);
    dy2 = road_data_generate_inter(y, y2, &ny2);
    pet->road.pts = new QPoint[nx + ny1 + ny2 + 2];
    if (dy1 != NULL) {
        for (i = 0; i < ny1; i++) {
            pet->road.pts[pet->road.count] = QPoint(x1, dy1[i]);
            pet->road.count++;
        }
        delete[] dy1;
    }
    if (dx != NULL) {
        for (i = 0; i < nx; i++) {
            pet->road.pts[pet->road.count] = QPoint(dx[i], y);
            pet->road.count++;
        }
        delete[] dx;
    }
    if (dy2 != NULL) {
        for (i = 0; i < ny2; i++) {
            pet->road.pts[pet->road.count] = QPoint(x2, dy2[i]);
            pet->road.count++;
        }
        delete[] dy2;
    }
}

void next_page_tip::timerOut()
{
    QPainter p(this);
    if (count == 0) {
        p.drawPixmap(0, 0, pix_0);
        count++;
    } else {
        p.drawPixmap(0, 0, pix_1);
        count = 0;
    }
}

void tip_flag::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    p.drawPixmap(0, 0, pix_0);
    count++;
}

void tip_flag::timerOut()
{
    QPainter p(this);
    if (count % 2 == 0)
        p.drawPixmap(0, 0, pix_0);
    else
        p.drawPixmap(0, 0, pix_1);
    count++;
}

std::list<void *>::iterator *T_room::which_decoration_pointed_layer(int x, int y,
                                                                    std::list<void *> *l)
{
    QRect r;
    std::list<void *>::iterator *it = new std::list<void *>::iterator;
    for (*it = l->begin(); *it != l->end(); (*it)++) {
        DecorateObject *obj = (DecorateObject *)**it;
        r = QRect(obj->x_coordinate, obj->y_coordinate, obj->put_length, obj->put_width);
        if (r.contains(x, y))
            return it;
    }
    delete it;
    return NULL;
}

void T_room::show_status_pad(int x, int y)
{
    pet_status_pad_win = new T_pet_status_tip(x, y);
    pet_status_pad_win->show();
}

void T_room::btn_ok_click()
{
    mode = 0;
    btn_ok->hide();
    btn_left_arrow->hide();
    btn_right_arrow->hide();
    menu_operate->hide();
    dialog_event_timer->start(dialog_event_interval, false);
}

void T_room::dialog_event_shop_ignore_click()
{
    puts("\n**PET**  dialog_event_shop_ignore_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_ignore();
}

void T_room::dialog_event_hospital_ignore_click()
{
    puts("\n**PET**  dialog_event_hospital_ignore_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_ignore();
}

void T_room::dialog_event_sports_ignore_click()
{
    /* Vendor quirk: deletes dialog_base_win here and again in
     * dialog_event_ignore() (the pointer is not cleared): double delete. */
#ifndef NOAH_HOST_PORT
    delete dialog_base_win;
#endif
    dialog_event_ignore();
}

QPixmap T_room::get_screenshot(int w, int h, DecorateObject *obj, DecorateObject *swap)
{
    std::list<void *> *l;
    std::list<void *> *l2;
    int kind;
    int put_x;
    int put_y;
    int off_x;
    int off_y;
    QPixmap pic;
    QPixmap shot(w, h);
    QPainter p(&shot);

    pic = obj->getPicture();
    if (swap == NULL) {
        QRect rect;
        if (pic.isNull()) {
            puts("\n**PET**  decoration's picture null !!! ");
            return shot;
        }
        kind = obj->getID() & 0xff0000;
        if (kind == 0 || kind == 0x10000) {
            QPixmap bg;
            bg.resize(room_width, wall_height + floor_height);
            if (kind == 0) {
                pave_wall_extra(&bg, obj);
                std::list<void *>::iterator it;
                for (it = layer_1_list.begin(); it != layer_1_list.end(); it++) {
                    DecorateObject *o = (DecorateObject *)*it;
                    int k = o->getID() & 0xff0000;
                    if (k == 0x10000) {
                        pave_floor_extra(&bg, o);
                        break;
                    }
                }
                p.drawPixmap(0, 0, bg, 0, 0, w, h);
                p.drawPixmap(0, 0, *layer_2_pixmap, 0, 0, w, h);
            } else {
                std::list<void *>::iterator it;
                for (it = layer_1_list.begin(); it != layer_1_list.end(); it++) {
                    DecorateObject *o = (DecorateObject *)*it;
                    int k = o->getID() & 0xff0000;
                    if (k == 0) {
                        pave_wall_extra(&bg, o);
                        break;
                    }
                }
                pave_floor_extra(&bg, obj);
                p.drawPixmap(0, 0, bg, 0, bg.height() - h, w, h);
                p.drawPixmap(0, 0, *layer_2_pixmap, 0, layer_2_pixmap->height() - h, w, h);
            }
        } else {
            switch (obj->position) {
            case 0:
                put_y = 0;
                l = &layer_2_list;
                l2 = NULL;
                break;
            case 1:
                put_y = move_step;
                l = &layer_2_list;
                l2 = NULL;
                break;
            case 2:
                put_y = wall_height - obj->put_width + 20;
                l = &layer_3_list;
                l2 = &layer_2_list;
                break;
            case 3:
                put_y = wall_height + floor_height - obj->put_width;
                l = &layer_4_list;
                l2 = NULL;
                break;
            default:
                return shot;
            }
            for (put_x = scene_x; put_x < scene_x + 320; put_x += move_step) {
                rect = QRect(put_x, put_y, obj->put_length, obj->put_width);
                if (!detect_have_intersects(l, rect, 0, 0, l2, 0x40000, 0))
                    goto found;
            }
            puts("\n**PET**  无摆放空间! ");
        }
    } else {
        if (pic.isNull()) {
            puts("\n**PET**  decoration's picture null !!! ");
            return shot;
        }
        put_x = swap->x_coordinate;
        put_y = swap->y_coordinate;
found:
        printf("\n**PET**  put_x: %d \n", put_x);
        printf("\n**PET**  put_y: %d \n", put_y);
        off_x = put_x - (w - obj->put_length) / 2;
        off_y = put_y - (h - obj->put_width) / 2;
        if (off_x < 0)
            off_x = 0;
        if (off_x > room_width - w)
            off_x = room_width - w;
        if (off_y < 0)
            off_y = 0;
        if (off_y > wall_height + floor_height - h)
            off_y = wall_height + floor_height - h;
        p.drawPixmap(0, 0, *scene_pixmap, off_x, off_y, w, h);
        p.drawPixmap(put_x - off_x, put_y - off_y, pic);
        p.drawPixmap(0, 0, *layer_4_pixmap, off_x, off_y, w, h);
    }
    return shot;
}

void T_room::dialog_event_school_ignore_click()
{
    puts("\n**PET**  dialog_event_school_ignore_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_ignore();
}

bool T_room::is_pet_pointed(int x, int y)
{
    QRect r(pet->pos_x, pet->pos_y, pet->walk_size.width(), pet->walk_size.height());
    if (r.contains(x, y)) {
        QPixmap pix;
        pix = pet->get_walk_pixmap_cur();
        if (!pix.isNull()) {
            QImage img;
            img = pix;
            unsigned int px = img.pixel(x - r.x(), y - r.y());
            if (px > 0x80000000)
                return true;
        }
    }
    return false;
}

/* unexported (never called; name is a guess): appends n points to the
 * pet's road, (data[i], fixed) if horizontal, else (fixed, data[i]).
 * Vendor bug: the old points are memcpy'd with a length of `count` bytes,
 * not count * sizeof(QPoint) */
void T_room::road_data_append(int *data, int n, bool horizontal, int fixed)
{
    int i;

    QPoint *pts = new QPoint[pet->road.count + n + 2];
    memcpy(pts, pet->road.pts, pet->road.count);
    delete[] pet->road.pts;
    pet->road.pts = pts;
    for (i = 0; i < n; i++) {
        if (horizontal)
            pet->road.pts[pet->road.count] = QPoint(data[i], fixed);
        else
            pet->road.pts[pet->road.count] = QPoint(fixed, data[i]);
        pet->road.count++;
    }
}

myMessageBox::myMessageBox(int x, int y, int w, int h, const char *back,
                           int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                           int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                           int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                           bool modal)
    : QWidget(0, 0, modal ? WStyle_Customize | WType_Modal : WStyle_Customize)
{
    myButton *btn;

    setGeometry(x, y, w, h);
    NOAH_VIEW_BELOW(this)
    QPixmap pix((QString(back)));
    setBackgroundPixmap(pix);
    if (n0 != NULL) {
        btn = new myButton(this, 0, x0, y0, w0, h0, n0, p0, 0, 0x40, 0, true);
        connect(btn, SIGNAL(clicked()), this, SLOT(button_0_click_emit()));
    }
    if (n1 != NULL) {
        btn = new myButton(this, 0, x1, y1, w1, h1, n1, p1, 0, 0x40, 0, true);
        connect(btn, SIGNAL(clicked()), this, SLOT(button_1_click_emit()));
    }
    if (n2 != NULL) {
        btn = new myButton(this, 0, x2, y2, w2, h2, n2, p2, 0, 0x40, 0, true);
        connect(btn, SIGNAL(clicked()), this, SLOT(button_2_click_emit()));
    }
}

/* clears (to transparent) the part of r that lies inside pix */
void T_room::erase_rect(QPixmap *pix, QRect r)
{
    QImage img;
    QRect rect;

    img = *pix;
    rect = r.intersect(QRect(0, 0, pix->width(), pix->height()));
    if (rect.isValid()) {
        int x, y;
        for (y = 0; y < rect.height(); y++)
            for (x = 0; x < rect.width(); x++)
                img.setPixel(rect.x() + x, rect.y() + y, qRgba(0, 0, 0, 0));
    }
    img.setAlphaBuffer(true);
    *pix = img;
}

void T_room::erase_decoraton_pixmap(DecorateObject *obj)
{
#ifdef NOAH_HOST_PORT
    QPixmap *pix = NULL;
#else
    QPixmap *pix;
#endif

#ifndef __mips__
    pix = NULL;
#endif
    /* Vendor quirk: pix stays uninitialised when cur_list is none of the
     * four layer lists */
    if (cur_list == &layer_4_list)
        pix = layer_4_pixmap;
    else if (cur_list == &layer_3_list)
        pix = layer_3_pixmap;
    else if (cur_list == &layer_2_list)
        pix = layer_2_pixmap;
    else if (cur_list == &layer_1_list)
        pix = layer_1_pixmap;
    if (pix != NULL)
        erase_rect(pix, QRect(obj->x_coordinate, obj->y_coordinate, obj->put_length,
                              obj->put_width));
}

void T_room::scene_moving_timerOut()
{
    int step = 1;

    if (scene_moving_state == 2) {
        if (scene_moving_x < scene_x) {
            scene_moving_x += step;
            if (scene_moving_x > scene_x)
                scene_moving_x = scene_x;
            screen_painter.drawPixmap(0, 0, *scene_pixmap2, scene_moving_x, scene_moving_y);
        }
    } else if (scene_moving_x > scene_x) {
        scene_moving_x -= step;
        if (scene_moving_x < scene_x)
            scene_moving_x = scene_x;
        screen_painter.drawPixmap(0, 0, *scene_pixmap2, scene_moving_x, scene_moving_y);
    }
    if (scene_moving_x == scene_x) {
        scene_moving_timer->stop();
        mode = 0;
        QPainter p(screen_pixmap);
        p.drawPixmap(0, 0, *scene_pixmap, scene_x, scene_y, 320, 240);
    }
}

/* the door picture with the room's name plate drawn on it */
QPixmap T_room::stick_doorplate(DecorateObject *obj)
{
    QPixmap pix;
    QPixmap plate;

    pix = obj->getPicture();
    if (pix.isNull())
        return pix;
    {
        QPainter p(&pix);
        if (room_kind == 0 || room_kind == 2)
            plate = QPixmap(QString("/mnt/Data/pe/icons/doorplate_palor.png"));
        else if (obj->x_coordinate < 160)
            plate = QPixmap(QString("/mnt/Data/pe/icons/doorplate_bathroom.png"));
        else
            plate = QPixmap(QString("/mnt/Data/pe/icons/doorplate_bedroom.png"));
        p.drawPixmap((pix.width() - plate.width()) / 2, 0, plate);
    }
    return pix;
}

void T_room::pave_wall_extra(QPixmap *pix, DecorateObject *obj)
{
    QPainter p;
    p.begin(pix);
    QPixmap pic;
    int x;
    int y;

    if (obj->put_length <= 0) {
        printf("\n**PET**  WARING : %s(), wall paper's putWidth = 0\n", __FUNCTION__);
        return;
    }
    pic = obj->getPicture();
    for (y = 0; y < wall_height; y += obj->put_width)
        for (x = 0; x < room_width; x += obj->put_length)
            p.drawPixmap(x, y, pic);
}

void T_room::create_layer_1_pixmap()
{
    pave_wall(layer_1_pixmap);
    pave_floor(layer_1_pixmap);
    if (scene_layer_1_pixmap_backup != NULL)
        delete scene_layer_1_pixmap_backup;
    scene_layer_1_pixmap_backup = new QPixmap(*layer_1_pixmap);
    if (room_kind == 1) {
        QPixmap port(QString("/mnt/Data/pe/icons/home_outPort.png"));
        QPainter p(layer_1_pixmap);
        p.drawPixmap(5, 205, port);
        p.end();
        rect_4b0 = QRect(2, 202, port.width() + 6, port.height() + 10);
    }
}

void T_room::btn_menu_click()
{
    if (mode == 2) {
        pet_moving_timer->stop();
        char path[256];
        strcpy(path, "/mnt/Data/pe/icons");
        strcat(path, "/walk_animation/");
        strcat(path, pet->walk_pic[pet->walk_dir][0]);
        QPixmap pic((QString(path)));
        screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *scene_pixmap, scene_x + pet->pos_x,
                                  scene_y + pet->pos_y, pet->walk_size.width(), pet->walk_size.height());
        screen_painter.drawPixmap(pet->pos_x, pet->pos_y, pic);
        screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *layer_4_pixmap,
                                  scene_x + pet->pos_x, scene_y + pet->pos_y,
                                  pet->walk_size.width(), pet->walk_size.height());
    }
    if (menu_base->isHidden())
        menu_base->show();
    else
        menu_base_hide();
}

void T_room::play_background_music()
{
    QPetSoundPlayer::RepeatPlaySound("宠物家背景音乐 5.mp3", -1, true);
}

void T_room::draw_decoraton_to_layerPixmap(QPixmap &pix, int x, int y, std::list<void *> *l)
{
    QPixmap *dst = NULL;
    std::list<void *> *list = (l == NULL) ? cur_list : l;

    if (&layer_4_list == list)
        dst = layer_4_pixmap;
    else if (&layer_3_list == list)
        dst = layer_3_pixmap;
    else if (&layer_2_list == list)
        dst = layer_2_pixmap;
    else if (&layer_1_list == list)
        dst = layer_1_pixmap;
    if (dst != NULL)
        draw_to_pixmap(dst, pix, x, y);
}

/* unexported (never called; name is a guess) */
void T_room::play_sleep_sound()
{
    QPetSoundPlayer::RepeatPlaySound("宠物行动音效—睡觉.mp3", -1, true);
}

void T_room::focusInEvent(QFocusEvent *e)
{
    if (!IsFirstIn())
        play_background_music();
}

/* frame n of the door (outPort) animation */
QPixmap T_room::get_outPort_animation_pixmap(int n)
{
    QString num;
    QString file;

    file.append(QString("/mnt/Data/pe/icons"));
    file.append(QString("/home_outPort_animation_"));
    num = QString::number(n);
    file.append(num);
    file.append(QString(".png"));
    return QPixmap(file);
}

/* unexported (never called; name is a guess) */
void T_room::play_bath_sound()
{
    QPetSoundPlayer::RepeatPlaySound("宠物行为音效—洗澡.mp3", -1, true);
}

/* tiles the floor decoration (ID class 0x01xxxx) of layer 1 */
void T_room::pave_floor(QPixmap *pix)
{
    QPainter p;
    std::list<void *>::iterator it;

    p.begin(pix);
    for (it = layer_1_list.begin(); it != layer_1_list.end(); it++) {
        DecorateObject *obj = (DecorateObject *)*it;
        int type = obj->getID() & 0xff0000;
        if (type == 0x10000) {
            QPixmap pic;
            pic = obj->getPicture();
            int x;
            int y;
            for (y = wall_height; y < wall_height + floor_height; y += obj->put_width)
                for (x = 0; x < room_width; x += obj->put_length)
                    p.drawPixmap(x, y, pic);
            break;
        }
    }
}

bool T_room::can_move_left(std::list<void *> *l, DecorateObject *obj)
{
    QRect rect;
    std::list<void *> *l2;

    if (l == &layer_3_list)
        l2 = &layer_2_list;
    else
        l2 = NULL;
    rect = QRect(obj->x_coordinate - move_step, obj->y_coordinate, obj->put_length,
                 obj->put_width);
    left_obj = NULL;
    if (detect_have_intersects(l, rect, obj, 0, l2, 0x40000, &left_obj)) {
        if (left_obj->moved == 0)
            return false;
        rect = QRect(left_obj->x_coordinate, obj->y_coordinate, obj->put_length,
                     obj->put_width);
        if (detect_have_intersects(l, rect, obj, left_obj, 0, 0, 0))
            return false;
        rect = QRect(left_obj->x_coordinate + obj->put_length, left_obj->y_coordinate,
                     left_obj->put_length, left_obj->put_width);
        if (detect_have_intersects(l, rect, obj, left_obj, 0, 0, 0))
            return false;
    }
    return true;
}

void T_room::arrow_button_deal()
{
    btn_left_arrow->hide();
    btn_right_arrow->hide();
    DecorateObject *obj = (DecorateObject *)*cur_iter;
    if (obj->x_coordinate - scene_x >= move_step) {
        if (can_move_left(cur_list, obj)) {
            btn_left_arrow->setGeometry(obj->x_coordinate - scene_x - 18,
                                        obj->y_coordinate - scene_y + 10, 16, 22);
            btn_left_arrow->show();
        }
    }
    if (obj->x_coordinate - scene_x < 320 - move_step) {
        if (can_move_right(cur_list, obj)) {
            btn_right_arrow->setGeometry(obj->x_coordinate - scene_x + obj->put_length,
                                         obj->y_coordinate - scene_y + 10, 16, 22);
            btn_right_arrow->show();
        }
    }
}

bool T_room::can_move_right(std::list<void *> *l, DecorateObject *obj)
{
    QRect rect;
    std::list<void *> *l2;

    if (l == &layer_3_list)
        l2 = &layer_2_list;
    else
        l2 = NULL;
    rect = QRect(obj->x_coordinate + move_step, obj->y_coordinate, obj->put_length,
                 obj->put_width);
    right_obj = NULL;
    if (detect_have_intersects(l, rect, obj, 0, l2, 0x40000, &right_obj)) {
        if (right_obj->moved == 0)
            return false;
        rect = QRect(obj->x_coordinate, right_obj->y_coordinate, right_obj->put_length,
                     right_obj->put_width);
        if (detect_have_intersects(l, rect, obj, right_obj, 0, 0, 0))
            return false;
        rect = QRect(obj->x_coordinate + right_obj->put_length, obj->y_coordinate,
                     obj->put_length, obj->put_width);
        if (detect_have_intersects(l, rect, obj, right_obj, 0, 0, 0))
            return false;
    }
    return true;
}

void T_room::dialog_event_goout()
{
    delete dialog_base_win;
    setGoingToScreenCoordinate(19, 24);
    QScreenWindows *screen = new QScreenWindows(0, 0, 2);
    screen->show();
    bathroom = NULL;
    parlor = NULL;
    bedroom = NULL;
    delete this;
}

void T_room::dialog_event_hospital_ok_click()
{
    puts("\n**PET**  dialog_event_hospital_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_goout();
}

void T_room::decoration_add(Back_DepositArea *area, DecorateObject *obj)
{
    std::list<void *> *l;
    std::list<void *> *l2;
    int type;
    int x;
    int y;
    DecorateObject *old;
    QRect rect;
    QPixmap pix;

    pix = obj->getPicture();
    if (pix.isNull()) {
        puts("\n**PET**  the decoration's picture null !!! ");
    } else {
        printf("\n**PET**  decoration_new->position = %d \n", obj->position);
        printf("\n**PET**  decoration_new->putWidth = %d \n", obj->put_length);
        printf("\n**PET**  decoration_new->putHeight = %d \n", obj->put_width);
        type = obj->getID() & 0xff0000;
        if (type == 0 || type == 0x10000) {
            /* Vendor quirk: if no piece of the same kind is found, `old` is the
             * last one of the other kind, and not set if the list is empty */
#ifndef __mips__
            old = NULL;
#endif
            if (type == 0) {
                std::list<void *>::iterator it;
                for (it = layer_1_list.begin(); it != layer_1_list.end(); it++) {
                    old = (DecorateObject *)*it;
                    type = old->getID() & 0xff0000;
                    if (type == 0) {
                        old->setVerdict(0);
                        layer_1_list.erase(it);
                        layer_1_list.push_back(obj);
                        create_layer_1_pixmap();
                        combine_layers_to_scenePixmap();
                        break;
                    }
                }
            } else {
                std::list<void *>::iterator it;
                for (it = layer_1_list.begin(); it != layer_1_list.end(); it++) {
                    old = (DecorateObject *)*it;
                    type = old->getID() & 0xff0000;
                    if (type == 0x10000) {
                        old->setVerdict(0);
                        layer_1_list.erase(it);
                        layer_1_list.push_back(obj);
                        create_layer_1_pixmap();
                        combine_layers_to_scenePixmap();
                        break;
                    }
                }
            }
            QStringList text;
            text.append(qApp->defaultCodec()->toUnicode("物品已经摆到房间内! "));
            myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             85, 120, QFont(QString("noah"), 12, 75, false),
                                             QColor(255, 255, 255), text, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
            box->show();
            obj->setRoom(room_kind);
            area->ress_use_error(1, 1, old);
            return;
        }
        switch (obj->position) {
        case 0:
            y = 0;
            l = &layer_2_list;
            l2 = NULL;
            break;
        case 1:
            y = move_step;
            l = &layer_2_list;
            l2 = NULL;
            break;
        case 2:
            y = wall_height - obj->put_width + 20;
            l = &layer_3_list;
            l2 = &layer_2_list;
            break;
        case 3:
            y = wall_height + floor_height - obj->put_width;
            l = &layer_4_list;
            l2 = NULL;
            break;
        default: {
            QStringList text;
            text.append(qApp->defaultCodec()->toUnicode("真是对不起，此物品"));
            text.append(qApp->defaultCodec()->toUnicode("无法添加 ! "));
            myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             86, 120, QFont(QString("noah"), 12, 75, false),
                                             QColor(255, 255, 255), text, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
            box->show();
            goto failed;
            break;      /* unreachable; gives the vendor's cleanup dispatch */
        }
        }
        for (x = scene_x; x < scene_x + 320; x += move_step) {
            rect = QRect(x, y, obj->put_length, obj->put_width);
            if (!detect_have_intersects(l, rect, 0, 0, l2, 0x40000, 0)) {
                obj->setRoom(room_kind);
                obj->setCoordinate(x, y);
                printf("\n**PET**  added decoration id: %d \n", obj->getID());
                printf("\n**PET**  added decoration's room index: %d \n", obj->getRoom());
                printf("\n**PET**  added decoration putWidth: %d \n", obj->put_length);
                printf("\n**PET**  added decoration putHeight: %d \n", obj->put_width);
                draw_decoraton_to_layerPixmap(pix, obj->x_coordinate, obj->y_coordinate, l);
                combine_layers_to_scenePixmap();
                l->push_back(obj);
                QStringList text;
                text.append(qApp->defaultCodec()->toUnicode("物品已经摆到房间内! "));
                myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             85, 120, QFont(QString("noah"), 12, 75, false),
                                             QColor(255, 255, 255), text, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
                box->show();
                area->ress_use_error(1, 1, 0);
                return;
            }
        }
        {
            QStringList text;
            text.append(qApp->defaultCodec()->toUnicode("东西很漂亮，"));
            text.append(qApp->defaultCodec()->toUnicode("可惜摆不下 ! "));
            myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                                 120, 120, QFont(QString("noah"), 12, 75, false),
                                                 QColor(255, 255, 255), text, 229, 79, 20, 20,
                                                 "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                                 "/mnt/Data/pe/icons/public/btn_press_close.png",
                                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
            box->show();
        }
    }
failed:
    area->ress_use_error(0, 1, 0);
}

void T_room::dialog_event_shop_ok_click()
{
    puts("\n**PET**  dialog_event_shop_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_goout();
}

void T_room::pave_wall_extra2(QPixmap *pix, DecorateObject *obj)
{
    QPainter p;
    p.begin(pix);
    QPixmap pic;
    int x;
    int y;
    int w = 320;
    int h = 160;

    if (obj->put_length <= 0) {
        printf("\n**PET**  WARING : %s(), wall paper's putWidth = 0\n", __FUNCTION__);
        return;
    }
    pic = obj->getPicture();
    for (y = 0; y < h; y += obj->put_width)
        for (x = 0; x < w; x += obj->put_length)
            p.drawPixmap(x, y, pic);
}

void T_room::dialog_event_articles_ok_click()
{
    puts("\n**PET**  dialog_event_articles_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_goout();
}

void T_room::dialog_event_school_ok_click()
{
    puts("\n**PET**  dialog_event_school_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_goout();
}

void T_room::create_layer_4_pixmap()
{
    std::list<void *>::iterator it;
    QPixmap pic;
    QPainter p;

    p.begin(layer_4_pixmap);
    for (it = layer_4_list.begin(); it != layer_4_list.end(); it++) {
        DecorateObject *obj = (DecorateObject *)*it;
        pic = obj->getPicture();
        if (pic.isNull())
            printf("\n**PET**  picture is null !       decoration id: %d \n", obj->getID());
        bitBlt(layer_4_pixmap, obj->x_coordinate, obj->y_coordinate, &pic, 0, 0, -1, -1,
               CopyROP, false);
    }
    QImage img;
    img = *layer_4_pixmap;
    img.setAlphaBuffer(true);
    *layer_4_pixmap = img;
}

void T_room::create_layer_2_pixmap()
{
    std::list<void *>::iterator it;
    QPixmap pic;
    QPainter p;

    p.begin(layer_2_pixmap);
    for (it = layer_2_list.begin(); it != layer_2_list.end(); it++) {
        DecorateObject *obj = (DecorateObject *)*it;
        unsigned int kind = obj->getID() & 0xff0000;
        if (kind == 0x40000)
            pic = stick_doorplate(obj);
        else
            pic = obj->getPicture();
        if (pic.isNull())
            printf("\n**PET**  picture is null !       decoration id: %d \n", obj->getID());
        bitBlt(layer_2_pixmap, obj->x_coordinate, obj->y_coordinate, &pic, 0, 0, -1, -1,
               CopyROP, false);
    }
    QImage img;
    img = *layer_2_pixmap;
    img.setAlphaBuffer(true);
    *layer_2_pixmap = img;
}

std::list<void *>::iterator *T_room::which_decoration_point(int x, int y, std::list<void *> **l,
                                                            bool *pet_pointed)
{
    std::list<void *>::iterator *it;

    if (l != NULL)
        *l = NULL;
    *pet_pointed = false;
    it = which_decoration_pointed_layer(x, y, &layer_4_list);
    if (it != NULL) {
        if (l != NULL)
            *l = &layer_4_list;
        return it;
    }
    if (is_pet_pointed(x - scene_x, y - scene_y)) {
        *pet_pointed = true;
        return NULL;
    }
    it = which_decoration_pointed_layer(x, y, &layer_3_list);
    if (it != NULL) {
        if (l != NULL)
            *l = &layer_3_list;
        return it;
    }
    it = which_decoration_pointed_layer(x, y, &layer_2_list);
    if (it != NULL) {
        if (l != NULL)
            *l = &layer_2_list;
        return it;
    }
    return NULL;
}

/* the coordinates from `from` (inclusive) towards `to` in steps of 6, plus
 * `to` itself at [*count]; NULL if from == to */
int *T_room::road_data_generate_inter(int from, int to, int *count)
{
    int n;
    int step;
    int i;
    int *data = NULL;
    int v;

    if (from < to)
        step = 6;
    else
        step = -6;
    n = abs(from - to) / abs(step);
    if (abs(from - to) % abs(step) != 0)
        n++;
    if (n > 0) {
        data = new int[n + 2];
        for (i = 0, v = from; i < n; i++) {
            data[i] = v;
            v += step;
        }
        data[i] = to;
    }
    *count = n;
    return data;
}

void T_room::pave_floor_extra(QPixmap *pix, DecorateObject *obj)
{
    QPainter p;
    p.begin(pix);
    QPixmap pic;
    int x;
    int y;

    if (obj->put_length <= 0) {
        printf("\n**PET**  WARING : %s(), floor's putWidth = 0\n", __FUNCTION__);
        return;
    }
    pic = obj->getPicture();
    for (y = wall_height; y < wall_height + floor_height; y += obj->put_width)
        for (x = 0; x < room_width; x += obj->put_length)
            p.drawPixmap(x, y, pic);
}

QPixmap T_room::get_screenshot_extra(int w, int h, DecorateObject *obj)
{
    int unused_0, unused_00;    /* Vendor: unused locals in the frame */
    int kind;
    int put_x;
    int put_y;
    int unused_1, unused_11;
    int a = 40;
    int b = 160;
    int c = 80;
    int off;
    QPixmap pic;
    QPixmap shot(w, h);
    QPainter p(&shot);

    pic = obj->getPicture();
    if (pic.isNull()) {
        puts("\n**PET**  decoration's picture null !!! ");
        return shot;
    }
    kind = obj->getID() & 0xff0000;
    if (kind == 0 || kind == 0x10000) {
        QPixmap bg;
        bg.resize(320, 240);
        if (kind == 0) {
            pave_wall_extra2(&bg, obj);
            bitBlt(&bg, 0, 160, scene_layer_1_pixmap_backup, 0, 160, -1, -1, CopyROP, false);
            p.drawPixmap(0, 0, bg, 0, bg.height() - h, w, h);
        } else {
            bitBlt(&bg, 0, 0, scene_layer_1_pixmap_backup, 0, 0, -1, 160, CopyROP, false);
            pave_floor_extra2(&bg, obj);
            p.drawPixmap(0, 0, bg, 0, bg.height() - h, w, h);
        }
    } else {
        switch (obj->position) {
        case 0:
            put_y = 0;
            break;
        case 1:
            put_y = a;
            break;
        case 2:
            put_y = b - obj->put_width + 20;
            break;
        case 3:
            put_y = b + c - obj->put_width;
            break;
        case 6:
            put_y = 120;
            break;
        case 7:
            put_y = 120;
            break;
        case 8:
            put_y = 80;
            break;
        default:
            return shot;
        }
        QPixmap back;
        back = *scene_layer_1_pixmap_backup;
        put_x = (w - obj->put_length) / 2;
        p.end();
        p.begin(&back);
        p.drawPixmap(put_x, put_y, pic, 0, 0, -1, -1);
        printf("\n**PET**  put_x: %d \n", put_x);
        printf("\n**PET**  put_y: %d \n", put_y);
        off = put_y - (h - pic.height()) / 2;
        if (off < 0)
            off = 0;
        if (off + h > 240)
            off = 240 - h;
        printf("\n**PET**  y: %d \n", off);
        p.end();
        p.begin(&shot);
        p.drawPixmap(0, 0, back, 0, off, -1, -1);
    }
    return shot;
}

void T_room::dialog_event_timerOut()
{
    T_DIALOG_EVENT ev;

    dialog_event_interval = 180000;
    dialog_event_timer->changeInterval(dialog_event_interval);
    menu_base_hide();
    if (mode == 2) {
        mode = 0;
        pet_moving_timer->stop();
    }
    if (mode == 3) {
        mode = 0;
        scene_moving_timer->stop();
    }
    dialog_event_timer->stop();
    QString text;
    if (have_dialog_event(&ev, &text)) {
        printf("\n**PET**  dialog event type = %d\n", ev);
        show_dialog_win(ev, text);
    }
}

void T_room::energy_grow_timerOut()
{
    if (pet->energy < pet->energy_max && energy_obj != NULL) {
        printf("\n**PET**  %s(), energy add = %d\n", "energy_grow_timerOut",
               energy_obj->blood_per_sec);
        pet->energy_add(energy_obj->blood_per_sec);
        if (pet->energy > pet->energy_max)
            pet->energy_set(pet->energy_max);
        sleep_energy_grow_disp();
    }
}

void T_room::pet_moving_timerOut()
{
    int ret;
    int unused_1, unused_2, unused_3, unused_4;     /* Vendor: unused locals */
    int d;
    QPixmap buf(320, 240);
    QPainter p(&buf);

    p.drawPixmap(0, 0, *scene_pixmap, scene_x, scene_y, 320, 240);
    ret = pet->step_move(&p);
    p.drawPixmap(0, 0, *layer_4_pixmap, scene_x, scene_y, 320, 240);
    screen_painter.drawPixmap(0, 0, buf, 0, 0, -1, -1);
    p.end();
    if (ret == 2 || ret == -1) {
        mode = 0;
        pet_moving_timer->stop();
        pet->road.count = 0;
        scene_moving_x = scene_x;
        scene_moving_y = scene_y;
        if (outPort_timer != NULL) {
            if (rect_4b0.isValid()) {
                if (rect_4b0.contains(pet->pos_x + pet->walk_size.width() / 2,
                                      pet->pos_y + pet->walk_size.height())) {
                    dialog_event_timer->stop();
                    flag_485 = true;
                    at_home = false;
                    QPetSoundPlayer::StopPlay();
                    setGoingToScreenCoordinate(19, 24);
                    QScreenWindows *screen = new QScreenWindows(0, 0, 2);
                    screen->show();
                    delete parlor;
                    parlor = NULL;
                    pet->temper_add(2);
                }
            }
        }
        if (cur_list != NULL) {
            unsigned int kind;
            DecorateObject *obj = (DecorateObject *)*cur_iter;
            kind = obj->getID() & 0xff0000;
            if (kind == 0x40000) {
                if (bathroom != NULL) {
                    if (pet->pos_x > 160) {
                        delete bathroom;
                        bathroom = NULL;
                        parlor = new T_room(1, 1, 160, 80, 3, 170 - pet->walk_size.height());
                        parlor->show();
                    }
                } else if (parlor != NULL) {
                    if (pet->pos_x > 160) {
                        delete parlor;
                        parlor = NULL;
                        bedroom = new T_room(2, 2, 160, 80, 3, 170 - pet->walk_size.height());
                        bedroom->show();
                    } else {
                        delete parlor;
                        parlor = NULL;
                        bathroom = new T_room(0, 0, 160, 80, 320 - pet->walk_size.width(),
                                              170 - pet->walk_size.height());
                        bathroom->show();
                    }
                } else if (bedroom != NULL && pet->pos_x < 160) {
                    delete bedroom;
                    bedroom = NULL;
                    parlor = new T_room(1, 1, 160, 80, 320 - pet->walk_size.width(),
                                        170 - pet->walk_size.height());
                    parlor->show();
                }
            } else if (kind == 0x20000 || kind == 0x30000) {
                if (kind == 0x20000)
                    flag_487 = true;
                else
                    flag_488 = true;
                char path[256];
                strcpy(path, "/mnt/Data/pe/icons");
                strcat(path, "/walk_animation/");
                strcat(path, pet->walk_pic[0][0]);
                QPixmap pic((QString(path)));
                screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *scene_pixmap,
                                          scene_x + pet->pos_x, scene_y + pet->pos_y,
                                          pet->walk_size.width(), pet->walk_size.height());
                screen_painter.drawPixmap(obj->x_coordinate +
                                              (obj->put_length - pet->walk_size.width()) / 2,
                                          wall_height - pet->walk_size.height() * 2 / 3, pic, 0, 0,
                                          -1, -1);
                pic = obj->getPicture();
                screen_painter.drawPixmap(obj->x_coordinate, wall_height, pic, 0,
                                          wall_height - obj->y_coordinate, -1, -1);
                screen_painter.drawPixmap(obj->x_coordinate, wall_height, *layer_4_pixmap,
                                          obj->x_coordinate, scene_y + wall_height, pic.width(),
                                          pic.height());
                if (flag_487) {
                    energy_grow_timer->start(10000);
                    sleep_energy_grow_disp();
                }
            } else {
                pet->walk_dir = WALK_DOWN;
                char path[256];
                strcpy(path, "/mnt/Data/pe/icons");
                strcat(path, "/walk_animation/");
                strcat(path, pet->walk_pic[pet->walk_dir][0]);
                QPixmap pic((QString(path)));
                screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *scene_pixmap,
                                          scene_x + pet->pos_x, scene_y + pet->pos_y,
                                          pet->walk_size.width(), pet->walk_size.height());
                screen_painter.drawPixmap(pet->pos_x, pet->pos_y, pic, 0, 0, -1, -1);
                screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *layer_4_pixmap,
                                          scene_x + pet->pos_x, scene_y + pet->pos_y,
                                          pet->walk_size.width(), pet->walk_size.height());
            }
        }
        if (pet->walk_dir == WALK_LEFT) {
            if (scene_x > 0 && pet->pos_x < 80) {
                if (scene_x > 240) {
                    scene_x -= 240;
                    d = 240;
                } else {
                    d = scene_x;
                    scene_x = 0;
                }
                scene_painter2.drawPixmap(0, 0, *scene_pixmap, 0, 0, -1, -1);
                pet->show(&scene_painter2, pet->pos_x + scene_moving_x,
                          pet->pos_y + scene_moving_y);
                pet->pos_x += d;
                mode = 3;
                scene_moving_state = 3;
                scene_moving_timer->start(20);
            }
        } else if (pet->walk_dir == WALK_RIGHT && room_width - scene_x > 320 &&
                   pet->pos_x > 240) {
            if (room_width - scene_x >= 560) {
                scene_x += 240;
                d = 240;
            } else {
                d = room_width - scene_x - 320;
                scene_x += room_width - scene_x - 320;
            }
            scene_painter2.drawPixmap(0, 0, *scene_pixmap, 0, 0, -1, -1);
            pet->show(&scene_painter2, pet->pos_x - scene_moving_x, pet->pos_y);
            pet->pos_x -= d;
            mode = 3;
            scene_moving_state = 2;
            scene_moving_timer->start(20);
        }
    }
}

void T_room::menu_base_click(void *data)
{
    unsigned int n = (unsigned int)data;
    switch (n) {
    case 1: {
        dialog_event_timer->stop();
        flag_485 = true;
        menu_base_hide();
        T_pet_status *status = new T_pet_status(0);
        status->show();
        break;
    }
    case 2:
        dialog_event_timer->stop();
        flag_485 = true;
        menu_base_hide();
        exe_ResBackpack(this, 0, 10, 0);
        break;
    case 4:
        dialog_event_timer->stop();
        mode = 1;
        pet_hide();
        menu_base_hide();
        btn_ok->show();
        break;
    case 5:
        dialog_event_timer->stop();
        flag_485 = true;
        menu_base_hide();
        new QPetTaskList(0, 0);
        break;
    case 6:
        dialog_event_timer->stop();
        flag_485 = true;
        menu_base_hide();
        help_show("[我的家]");
        break;
    case 7: {
        dialog_event_timer->stop();
        flag_485 = true;
        menu_base_hide();
        system_set *set = new system_set(0, 0, 17);
        set->show();
        break;
    }
    case 8:
        menu_base_hide();
        break;
    }
}

bool T_room::detect_have_intersects(std::list<void *> *l, QRect &r, DecorateObject *a,
                                    DecorateObject *b, std::list<void *> *l2, int kind,
                                    DecorateObject **hit)
{
    std::list<void *>::iterator it;
    QRect rect;
    DecorateObject *obj;
    int id;

    for (it = l->begin(); it != l->end(); it++) {
        obj = (DecorateObject *)*it;
        if (obj == a || obj == b)
            continue;
        rect = QRect(obj->x_coordinate, obj->y_coordinate, obj->put_length, obj->put_width);
        if (rect.intersects(r)) {
            if (hit != NULL)
                *hit = obj;
            return true;
        }
    }
    if (l2 != NULL) {
        for (it = l2->begin(); it != l2->end(); it++) {
            obj = (DecorateObject *)*it;
            id = obj->getID() & 0xff0000;
            if (id == kind) {
                rect = QRect(obj->x_coordinate, obj->y_coordinate, obj->put_length,
                             obj->put_width);
                if (rect.intersects(r)) {
                    if (hit != NULL)
                        *hit = obj;
                    return true;
                }
            }
        }
    }
    return false;
}

void T_room::decoration_replace(Back_DepositArea *area, DecorateObject *obj)
{
    int type;
    DecorateObject *old = (DecorateObject *)*cur_iter;
    if (obj->position != old->position) {
        QStringList text;
        text.append(qApp->defaultCodec()->toUnicode("类型不同，无法替换! "));
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             90, 120, QFont(QString("noah"), 12, 75, false),
                                             QColor(255, 255, 255), text, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
        box->show();
        area->ress_use_error(0, 0, 0);
        return;
    }
    erase_decoraton_pixmap(old);
    old->setVerdict(0);
    cur_list->erase(cur_iter);
    obj->setRoom(room_kind);
    obj->setCoordinate(old->x_coordinate, old->y_coordinate);
    printf("\n**PET**  replaced decoration id: %d \n", obj->getID());
    printf("\n**PET**  replaced decoration room index: %d \n", obj->getRoom());
    printf("\n**PET**  replaced decoration putWidth: %d \n", obj->put_length);
    printf("\n**PET**  replaced decoration putHeight: %d \n", obj->put_width);
    QPixmap pix;
    type = obj->getID() & 0xff0000;
    if (type == 0x40000)
        pix = stick_doorplate(obj);
    else
        pix = obj->getPicture();
    draw_decoraton_to_layerPixmap(pix, obj->x_coordinate, obj->y_coordinate, 0);
    combine_layers_to_scenePixmap();
    cur_list->push_back(obj);
    std::list<void *>::iterator *it = decoration_seek(cur_list, obj);
    cur_iter = *it;
    QStringList text;
    text.append(qApp->defaultCodec()->toUnicode("物品已经摆到房间内! "));
    myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                         85, 120, QFont(QString("noah"), 12, 75, false),
                                         QColor(255, 255, 255), text, 229, 79, 20, 20,
                                         "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                         "/mnt/Data/pe/icons/public/btn_press_close.png",
                                         0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
    box->show();
    area->ress_use_error(1, 0, 0);
    type = obj->getID() & 0xff0000;
    if (type == 0x20000)
        energy_obj = obj;
    if (type == 0x30000)
        obj_490 = obj;
}

void T_room::decoration_delete(std::list<void *> *l, std::list<void *>::iterator it)
{
    DecorateObject *obj = (DecorateObject *)*it;
    erase_decoraton_pixmap(obj);
    combine_layers_to_scenePixmap();
    obj->setVerdict(0);
    l->erase(it);
    res_pack->get_delete_decorate(obj);
    reSave->ress_add(obj->getID(), 1, 0);
}

bool T_room::have_dialog_event(T_DIALOG_EVENT *ev, QString *text)
{
    QString key;

    if ((float)pet->hunger / (float)pet->hunger_max < 0.1) {
        *ev = DIALOG_EVENT_4;
        key = QString("dialog_3");
    } else if ((float)pet->hunger / (float)pet->hunger_max < 0.4) {
        *ev = DIALOG_EVENT_4;
        key = QString("dialog_4");
    } else if ((float)pet->hunger / (float)pet->hunger_max < 0.5) {
        *ev = DIALOG_EVENT_4;
        key = QString("dialog_5");
    } else if ((float)pet->hunger / (float)pet->hunger_max < 0.7) {
        *ev = DIALOG_EVENT_4;
        key = QString("dialog_6");
    } else if ((float)pet->health / (float)pet->health_max < 0.2) {
        *ev = DIALOG_EVENT_6;
        key = QString("dialog_7");
    } else if ((float)pet->health / (float)pet->health_max < 0.5) {
        *ev = DIALOG_EVENT_6;
        key = QString("dialog_8");
    } else {
        NsrFile *nsr = get_nsrhandle();
        nsr->generateReviewReport();
        if (nsr->haveReviewWord()) {
            *ev = DIALOG_EVENT_1;
            key = QString("dialog_9");
        } else {
            int minutes = at_home_start_time.secsTo(QDateTime::currentDateTime()) / 60;
            if (minutes > 30) {
                *ev = DIALOG_EVENT_0;
                key = QString("dialog_1");
            } else if (((float)pet->temper / (float)pet->temper_max < 0.5
                        && (float)pet->temper / (float)pet->temper_max > 0.1)
                       || ((float)pet->friendly / (float)pet->friendly_max < 0.5
                           && (float)pet->friendly / (float)pet->friendly_max > 0.1)) {
                *ev = DIALOG_EVENT_0;
                key = QString("dialog_2");
            } else {
                int n = rand() % 3;
                n = n + 1;
                printf("\n**PET**  rand event id: %d \n", n);
                switch (n) {
                case 1:
                    *ev = DIALOG_EVENT_5;
                    key = QString("dialog_random_1");
                    break;
                case 2:
                    *ev = DIALOG_EVENT_0;
                    key = QString("dialog_random_2");
                    break;
                case 3:
                    *ev = DIALOG_EVENT_5;
                    key = QString("dialog_random_3");
                    break;
                }
            }
        }
    }
    IniFile ini(QString("/mnt/Data/pe/ini/home_dialog.ini"), false);
    QString segment = QString::number(pet->id);
    printf("\n**PET**  segment = %s\n", segment.ascii());
    printf("\n**PET**  key string = %s\n", key.ascii());
    ini.ini_file_read_string((char *)segment.ascii(), (char *)key.ascii(), *text);
    printf("\n**PET**  dialog text length = %d\n", text->length());
    return true;
}

/* the dialog of a random home event (see have_dialog_event) over a grab of
 * the screen */
void T_room::show_dialog_win(T_DIALOG_EVENT ev, QString &text)
{
    QString name;
    QPainter p;

    dialog_base_win = new QWidget(0, 0, NOAH_BELOW_FLAGS);
    dialog_base_win->setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(dialog_base_win)
    QWidget *active = qApp->activeWindow();
    QPixmap screen = QPixmap::grabWindow(active->winId(), 0, 0, 320, 240);
    p.begin(&screen);
    p.drawPixmap(0, 0, T_pet_status::get_portrait_pixmap_extra());
    dialog_base_win->setBackgroundPixmap(screen);
    dialog_base_win->show();

    QPixmap dlg_pix(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    p.end();
    p.begin(&dlg_pix);
    p.setFont(QFont(QString("noah"), 12, 50, false));
    p.setPen(QColor(255, 255, 255));
    name = QString((QChar *)pet->nickname, pet->nickname_len);
    p.drawText(22, 151, name);

    QRect ok_rect(10, 157, 35, 20);
    QRect ignore_rect(10, 180, 35, 20);

    QPixmap ok_pix(ok_rect.width(), ok_rect.height());
    p.end();
    p.begin(&ok_pix);
    p.setFont(QFont(QString("noah"), 12, 75, false));
    p.setPen(QColor(255, 255, 255));
    p.drawPixmap(0, 0, dlg_pix, ok_rect.x(), ok_rect.y(), ok_rect.width(), ok_rect.height());
    p.drawText(0, 17, qApp->defaultCodec()->toUnicode("确定"));
    p.drawLine(0, 18, ok_rect.width(), 18);

    QPixmap ignore_pix(ignore_rect.width(), ignore_rect.height());
    p.end();
    p.begin(&ignore_pix);
    p.setFont(QFont(QString("noah"), 12, 75, false));
    p.setPen(QColor(255, 255, 255));
    p.drawPixmap(0, 0, dlg_pix, ignore_rect.x(), ignore_rect.y(), ignore_rect.width(),
                 ignore_rect.height());
    p.drawText(0, 17, qApp->defaultCodec()->toUnicode("忽略"));
    /* Vendor quirk: the underline uses ok_rect's width */
    p.drawLine(0, 18, ok_rect.width(), 18);

    switch (ev) {
    case DIALOG_EVENT_0: {
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, dlg_pix, text, 15, 160, 285, 70,
                                             true, QFont(QString("noah"), 12, 75, false),
                                             QColor(255, 255, 255), ok_rect.x(), ok_rect.y(),
                                             ok_rect.width(), ok_rect.height(), &ok_pix,
                                             &ok_pix, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                             true);
        connect(box, SIGNAL(button_0_clicked()), this, SLOT(dialog_event_gossip_ok_click()));
        box->show();
        break;
    }
    /* Vendor quirk: events 1..6 all connect the forest slots */
    case DIALOG_EVENT_1:
    case DIALOG_EVENT_2:
    case DIALOG_EVENT_3:
    case DIALOG_EVENT_4:
    case DIALOG_EVENT_5:
    case DIALOG_EVENT_6: {
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, dlg_pix, text, 15, 160, 285, 70,
                                             true, QFont(QString("noah"), 12, 75, false),
                                             QColor(255, 255, 255), ok_rect.x(), ok_rect.y(),
                                             ok_rect.width(), ok_rect.height(), &ok_pix,
                                             &ok_pix, ignore_rect.x(), ignore_rect.y(),
                                             ignore_rect.width(), ignore_rect.height(),
                                             &ignore_pix, &ignore_pix, 0, 0, 0, 0, 0, 0,
                                             true);
        connect(box, SIGNAL(button_0_clicked()), this, SLOT(dialog_event_forest_ok_click()));
        connect(box, SIGNAL(button_1_clicked()), this,
                SLOT(dialog_event_forest_ignore_click()));
        box->show();
        break;
    }
    }
}

/* unexported (never called; name is a guess): restarts the background music
 * at the remembered position */
void T_room::music_resume()
{
    QPetSoundPlayer::RepeatPlaySound("宠物家背景音乐 5.mp3", -1, true);
    setPlayerPostion(music_pos);
}

void T_room::menu_operate_click(void *data)
{
    int n = (int)data;
    switch (n) {
    case 1:
        arrow_button_deal();
        menu_operate->hide();
        break;
    case 2:
        exe_ResBackpack(this, (DecorateObject *)*cur_iter, 10, 0);
        menu_operate->hide();
        break;
    case 3:
        decoration_delete(cur_list, cur_iter);
        menu_operate->hide();
        break;
    }
}

/* unexported (never called; name is a guess): stops the background music,
 * remembering its position */
void T_room::music_pause()
{
    music_pos = getCurTime();
    QPetSoundPlayer::StopPlay();
}

/* unexported (never called; name is a guess): walk_pet<n>.mp3 */
void T_room::play_walk_sound()
{
    QString file;

    file.append(QString("walk_pet"));
    file.append(QString::number(pet->id));
    file.append(QString(".mp3"));
    QPetSoundPlayer::RepeatPlaySound(file, -1, true);
}

/* draws src onto *dst at (x, y), keeping dst's alpha channel */
void T_room::draw_to_pixmap(QPixmap *dst, QPixmap src, int x, int y)
{
    QImage dimg;
    QImage simg;

    dimg = dst->convertToImage();
    simg = src.convertToImage();
    bitBlt(&dimg, x, y, &simg, 0, 0, -1, -1, 0);
    dimg.setAlphaBuffer(true);
    dst->convertFromImage(dimg, QPixmap::Auto);
}

/* unexported (never called; name is a guess): draws the pet's current walk
 * frame over the scene */
void T_room::pet_draw()
{
    char path[256];

    strcpy(path, "/mnt/Data/pe/icons/walk_animation/");
    strcat(path, pet->walk_pic[pet->walk_dir][pet->walk_frame]);
    QPixmap pic((QString(path)));
    screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *scene_pixmap, scene_x + pet->pos_x,
                              scene_y + pet->pos_y, pet->walk_size.width(), pet->walk_size.height());
    screen_painter.drawPixmap(pet->pos_x, pet->pos_y, pic, 0, 0, pet->walk_size.width(),
                              pet->walk_size.height());
    screen_painter.drawPixmap(pet->pos_x, pet->pos_y, *layer_4_pixmap, scene_x + pet->pos_x,
                              scene_y + pet->pos_y, pet->walk_size.width(), pet->walk_size.height());
}

bool T_room::IsFirstIn()
{
    if (QMyDatabase::QueueValue("task0_hint0") == NULL)
        return true;
    return false;
}

void T_room::pave_floor_extra2(QPixmap *pix, DecorateObject *obj)
{
    QPainter p;
    p.begin(pix);
    QPixmap pic;
    int x;
    int y;
    int w = 320;
    int h = 80;
    int top = 240 - h;

    if (obj->put_length <= 0) {
        printf("\n**PET**  WARING : %s(), floor's putWidth = 0\n", __FUNCTION__);
        return;
    }
    pic = obj->getPicture();
    for (y = top; y < top + h; y += obj->put_width)
        for (x = 0; x < w; x += obj->put_length)
            p.drawPixmap(x, y, pic);
}

void T_room::mousePressEvent(QMouseEvent *e)
{
    int unused;                 /* Vendor: an unused local */
    std::list<void *>::iterator *it;
    std::list<void *> *l;
    bool pet_pointed;

    if (IsFirstIn()) {
        mail_tip->hide();
        dialog_event_timer->stop();
        flag_489 = true;
        QPetNwfPlayer::Play("宠物之家帮助.nwf");
        QMyDatabase::SetKeyValue("task0_hint0", "宠物之家帮助");
        QMyDatabase::SetKeyValue("task0", "新手帮助");
        return;
    }
    if (flag_489) {
        flag_489 = false;
        dialog_event_timer->start(dialog_event_interval);
    }
    if (!menu_base->isHidden())
        return;
    int x = e->x();
    int y = e->y();
    switch (e->button()) {
    case LeftButton: {
        if (mode != 1)
            cur_list = NULL;
        if ((it = which_decoration_point(scene_x + x, scene_y + y, &l, &pet_pointed)) == NULL) {
not_found:
            if (mode == 0 || mode == 2) {
                if (mode == 0) {
                    if (pet_pointed) {
                        puts("\n**PET**  点到宠物了! ");
                        show_status_pad(x, y);
                        return;
                    }
                }
                if (y > wall_height) {
                    int tx = x - pet->walk_size.width() / 2;
                    if (tx > 320 - pet->walk_size.width())
                        tx = 320 - pet->walk_size.width();
                    int ty = y - pet->walk_size.height() + 8;
                    if (ty < floor_top)
                        ty = floor_top;
                    road_data_generate(pet->pos_x, pet->pos_y, tx, ty);
                    if (flag_487) {
                        flag_487 = false;
                        energy_grow_timer->stop();
                        if (energy_obj != NULL) {
                            QPixmap pic;
                            pic = energy_obj->getPicture();
                            screen_painter.drawPixmap(energy_obj->x_coordinate, energy_obj->y_coordinate,
                                                      pic, 0, 0, -1, -1);
                            screen_painter.drawPixmap(energy_obj->x_coordinate, energy_obj->y_coordinate,
                                                      *layer_4_pixmap, energy_obj->x_coordinate,
                                                      energy_obj->y_coordinate, pic.width(), pic.height());
                        }
                    }
                    if (flag_488) {
                        flag_488 = false;
                        if (obj_490 != NULL) {
                            QPixmap pic;
                            pic = obj_490->getPicture();
                            screen_painter.drawPixmap(obj_490->x_coordinate, obj_490->y_coordinate,
                                                      pic, 0, 0, -1, -1);
                            screen_painter.drawPixmap(obj_490->x_coordinate, obj_490->y_coordinate,
                                                      *layer_4_pixmap, obj_490->x_coordinate,
                                                      obj_490->y_coordinate, pic.width(), pic.height());
                        }
                    }
                    mode = 2;
                    if (!pet_moving_timer->isActive())
                        pet_moving_timer->start(100);
                }
            } else if (mode == 1) {
                menu_operate->hide();
            }
        } else {
found:
            cur_list = l;
            cur_iter = *it;
            DecorateObject *obj = (DecorateObject *)*cur_iter;
            puts("\n**PET**  点到物品了! ");
            printf("\n**PET**  %s(): cur list = 0x%x\n", "mousePressEvent", (unsigned int)l);
            printf("\n**PET**  %s(): cur decoration = 0x%x\n", "mousePressEvent", (int)obj);
            if (mode == 1) {
                if (obj->moved == 0) {
                    puts("\n**PET**  this object can't move!");
                    menu_item_move->set_enable(false);
                    menu_item_replace->set_enable(true);
                    menu_item_delete->set_enable(false);
                } else {
                    menu_item_move->set_enable(true);
                    menu_item_replace->set_enable(false);
                    menu_item_delete->set_enable(true);
                }
                if (btn_left_arrow->isVisible())
                    btn_left_arrow->hide();
                if (btn_right_arrow->isVisible())
                    btn_right_arrow->hide();
                menu_operate->pop_up(x, y);
            } else if (mode == 0 || mode == 2) {
                if (l == &layer_4_list) {
                    puts("\n**PET**  点到盖住宠物层物品，作没点到物品处理!!!");
                    cur_list = NULL;
                    if (mode == 0) {
                        if (is_pet_pointed(x, y)) {
                            puts("\n**PET**  点到宠物了! ");
                            show_status_pad(x, y);
                            return;     /* Vendor quirk: leaks it */
                        }
                    }
                    /* Vendor quirk: leaks the first it */
                    it = which_decoration_pointed_layer(scene_x + x, scene_y + y, &layer_3_list);
                    if (it == NULL)
                        goto not_found;
                    l = &layer_3_list;
                    goto found;
                }
                unsigned int kind = obj->getID() & 0xff0000;
                int tx = obj->x_coordinate + obj->put_length / 2;
                int ty;
                if (room_kind == 2 && energy_obj != NULL && tx >= energy_obj->x_coordinate)
                    tx = energy_obj->x_coordinate;
                if (room_kind == 0 && obj_490 != NULL &&
                    tx <= obj_490->x_coordinate + obj_490->put_length)
                    tx = obj_490->x_coordinate + obj_490->put_length;
                tx -= scene_x;
                tx -= pet->walk_size.width() / 2;
                if (tx > 320 - pet->walk_size.width())
                    tx = 320 - pet->walk_size.width();
                if (kind == 0x40000)
                    ty = obj->y_coordinate + obj->put_width - pet->walk_size.height();
                else
                    ty = floor_top;
                road_data_generate(pet->pos_x, pet->pos_y, tx, ty);
                if (flag_487) {
                    flag_487 = false;
                    energy_grow_timer->stop();
                    if (energy_obj != NULL) {
                        QPixmap pic;
                        pic = energy_obj->getPicture();
                        screen_painter.drawPixmap(energy_obj->x_coordinate, energy_obj->y_coordinate,
                                                  pic, 0, 0, -1, -1);
                        screen_painter.drawPixmap(energy_obj->x_coordinate, energy_obj->y_coordinate,
                                                  *layer_4_pixmap, energy_obj->x_coordinate,
                                                  energy_obj->y_coordinate, pic.width(), pic.height());
                    }
                }
                if (flag_488) {
                    flag_488 = false;
                    if (obj_490 != NULL) {
                        QPixmap pic;
                        pic = obj_490->getPicture();
                        screen_painter.drawPixmap(obj_490->x_coordinate, obj_490->y_coordinate,
                                                  pic, 0, 0, -1, -1);
                        screen_painter.drawPixmap(obj_490->x_coordinate, obj_490->y_coordinate,
                                                  *layer_4_pixmap, obj_490->x_coordinate,
                                                  obj_490->y_coordinate, pic.width(), pic.height());
                    }
                }
                mode = 2;
                if (!pet_moving_timer->isActive())
                    pet_moving_timer->start(100);
            }
            delete it;
        }
        break;
    }
    }
}

void pixmap_copy_pixels(QPixmap *dst, int dx, int dy, QPixmap *src, int sx, int sy,
                        int sw, int sh)
{
    int i;
    int j;
    unsigned int c;
    QImage src_img;
    QImage dst_img;
    QRect src_rect;
    QRect dst_rect;

    if (sw == -1)
        sw = src->width() - sx;
    if (sh == -1)
        sh = src->height() - sy;
    src_rect = QRect(sx, sy, sw, sh);
    src_rect = src_rect.intersect(QRect(0, 0, src->width(), src->height()));
    dst_rect = QRect(dx, dy, sw, sh);
    dst_rect = dst_rect.intersect(QRect(0, 0, dst->width(), dst->height()));
    src_img = *src;
    dst_img = *dst;
    if (dst_rect.isValid()) {
        for (j = 0; j < dst_rect.height(); j++) {
            for (i = 0; i < dst_rect.width(); i++) {
                c = src_img.pixel(sx + i, sy + j);
                if ((c & 0xff000000) != 0)
                    c = c & 0xffffff;
                dst_img.setPixel(dx + i, dy + j, c);
            }
        }
    }
    dst_img.setAlphaBuffer(true);
    *dst = dst_img;
}

myMessageBox::myMessageBox(int x, int y, int w, int h, const QPixmap &back, QString text,
                           int tx, int ty, int tw, int th, bool b, QFont font, QColor color,
                           int x0, int y0, int w0, int h0, const QPixmap *n0, const QPixmap *p0,
                           int x1, int y1, int w1, int h1, const QPixmap *n1, const QPixmap *p1,
                           int x2, int y2, int w2, int h2, const QPixmap *n2, const QPixmap *p2,
                           bool modal)
    : QWidget(0, 0, modal ? WStyle_Customize | WType_Modal : WStyle_Customize)
{
    setGeometry(x, y, w, h);
    NOAH_VIEW_BELOW(this)
    setBackgroundPixmap(back);
    const QBitmap *mask = back.mask();
    if (mask != NULL)
        setMask(*mask);
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode((const char *)text),
                               tx, ty, tw, th, b, font, color);
    connect(text_view, SIGNAL(text_end()), this, SLOT(dialog_text_end()));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
    button_0 = NULL;
    button_1 = NULL;
    button_2 = NULL;
    if (n0 != NULL) {
        QPixmap normal;
        QPixmap press;
        normal = *n0;
        press = *p0;
        button_0 = new myButton(this, 0, normal, press);
        button_0->setGeometry(x0, y0, w0, h0);
        connect(button_0, SIGNAL(clicked()), this, SLOT(button_0_click_emit()));
        button_0->hide();
    }
    if (n1 != NULL) {
        QPixmap normal;
        QPixmap press;
        normal = *n1;
        press = *p1;
        button_1 = new myButton(this, 0, normal, press);
        button_1->setGeometry(x1, y1, w1, h1);
        connect(button_1, SIGNAL(clicked()), this, SLOT(button_1_click_emit()));
        button_1->hide();
    }
    if (n2 != NULL) {
        QPixmap normal;
        QPixmap press;
        normal = *n2;
        press = *p2;
        button_2 = new myButton(this, 0, normal, press);
        button_2->setGeometry(x2, y2, w2, h2);
        connect(button_2, SIGNAL(clicked()), this, SLOT(button_2_click_emit()));
        button_2->hide();
    }
}

void myMessageBox::button_0_click_emit()
{
    emit button_0_clicked();
    delete this;
}

void myMessageBox::button_1_click_emit()
{
    emit button_1_clicked();
    delete this;
}

void myMessageBox::button_2_click_emit()
{
    emit button_2_clicked();
    delete this;
}

next_page_tip::next_page_tip(QWidget *parent, int x, int y, const char *normal,
                             const char *press)
    : QWidget(parent, 0, 0)
{
    if (normal != NULL) {
        QPixmap pix;
        pix.load(QString(normal));
        setGeometry(x, y, pix.width(), pix.height());
        pix_0.resize(pix.width(), pix.height());
        pix_1.resize(pix.width(), pix.height());
        QPixmap back;
        back.resize(pix_0.width(), pix_0.height());
        back.fill(parent, x, y);
        QPainter p;
        p.begin(&pix_0);
        p.drawPixmap(0, 0, back);
        p.drawPixmap(0, 0, pix);
        p.end();
        pix.load(QString(press));
        p.begin(&pix_1);
        p.drawPixmap(0, 0, back);
        p.drawPixmap(0, 0, pix);
        p.end();
        QTimer *timer = new QTimer(this, 0);
        connect(timer, SIGNAL(timeout()), this, SLOT(timerOut()));
        timer->start(500, false);
        count = 0;
    }
}

tip_flag::tip_flag(QWidget *parent, int x, int y, QPixmap *p0, QPixmap *p1)
    : QWidget(parent, 0, 0)
{
    setGeometry(x, y, p0->width(), p0->height());
    setBackgroundMode(NoBackground);
    pix_0 = *p0;
    pix_1 = *p1;
    QTimer *timer = new QTimer(this, 0);
    connect(timer, SIGNAL(timeout()), this, SLOT(timerOut()));
    timer->start(500, false);
    count = 0;
}

void T_room::go_home()
{
    parlor = new T_room(1, 1, 160, 80, 55, 230 - pet->walk_size.height());
    parlor->show();
}

myMessageBox::myMessageBox(int x, int y, int w, int h, const char *back, int tx, int ty,
                           QFont font, QColor color, QStringList &text,
                           int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                           int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                           int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                           bool modal)
    : QWidget(0, 0, modal ? WStyle_Customize | WType_Modal : WStyle_Customize)
{
    myButton *btn;

    setGeometry(x, y, w, h);
    NOAH_VIEW_BELOW(this)
    QPixmap pix((QString(back)));
    QString line("");
    QPainter p(&pix);
    p.setFont(font);
    p.setPen(color);
    QFontMetrics fm = p.fontMetrics();
    int i;
    int fh = fm.height();
    for (i = 0; i < text.count(); i++) {
        line = text[i];
        p.drawText(tx, ty, line);
        ty += fh + 3;
    }
    setBackgroundPixmap(pix);
    if (n0 != NULL) {
        btn = new myButton(this, 0, x0, y0, w0, h0, n0, p0, 0, 0x40, 0, true);
        connect(btn, SIGNAL(clicked()), this, SLOT(button_0_click_emit()));
    }
    if (n1 != NULL) {
        btn = new myButton(this, 0, x1, y1, w1, h1, n1, p1, 0, 0x40, 0, true);
        connect(btn, SIGNAL(clicked()), this, SLOT(button_1_click_emit()));
    }
    if (n2 != NULL) {
        btn = new myButton(this, 0, x2, y2, w2, h2, n2, p2, 0, 0x40, 0, true);
        connect(btn, SIGNAL(clicked()), this, SLOT(button_2_click_emit()));
    }
}

T_pet_status_tip::T_pet_status_tip(int x, int y)
    : QWidget(0, 0, NOAH_BELOW_FLAGS)
{
    QString unused;
    QPainter p;

    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(this)
    QWidget *active = qApp->activeWindow();
    QPixmap screen = QPixmap::grabWindow(active->winId(), 0, 0, 320, 240);
    QPixmap pad(QString("/mnt/Data/pe/icons/home_dialog_pet_status_pad.png"));
    if (!pad.isNull()) {
        p.begin(&pad);
        p.drawPixmap(39, 19, get_bar_pixmap(pet->hunger, pet->hunger_max));
        p.drawPixmap(39, 37, get_bar_pixmap(pet->energy, pet->energy_max));
        p.drawPixmap(39, 55, get_bar_pixmap(pet->friendly, pet->friendly_max));
        p.drawPixmap(39, 73, get_bar_pixmap(pet->cleanness, pet->cleanness_max));
        p.drawPixmap(39, 91, get_bar_pixmap(pet->health, pet->health_max));
        p.end();
    }
    if (y >= pad.height())
        y = y - pad.height();
    if (x > 320 - pad.width())
        x = x - pad.width();
    p.begin(&screen);
    p.drawPixmap(x, y, pad);
    p.end();
    setBackgroundPixmap(screen);
}

T_pet_status_tip::~T_pet_status_tip()
{
    puts("\n**PET**   T_pet_status_tip destroy !!!");
    pet_status_pad_win = NULL;
}

void T_room::dialog_event_forest_ok_click()
{
    puts("\n**PET**  dialog_event_forest_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_goout();
}

void T_room::dialog_event_sports_ok_click()
{
    puts("\n**PET**  dialog_event_sports_ok_click () !!!!!!!!!!!!!!!!!!!!");
    dialog_event_goout();
}

QPixmap T_pet_status_tip::get_bar_pixmap(int value, int max)
{
    float ratio = (float)value / (float)max;
    if (value > max) {
        QPixmap pix(QString("/mnt/Data/pe/icons/status_tip_slot_red.png"));
        return pix;
    } else if (ratio < 0.2) {
        QPixmap pix(QString("/mnt/Data/pe/icons/status_tip_slot_red.png"));
        pix.resize(pix.width() * value / max, pix.height());
        return pix;
    } else if (ratio < 0.5) {
        QPixmap pix(QString("/mnt/Data/pe/icons/status_tip_slot_yellow.png"));
        pix.resize(pix.width() * value / max, pix.height());
        return pix;
    } else {
        QPixmap pix(QString("/mnt/Data/pe/icons/status_tip_slot_blue.png"));
        pix.resize(pix.width() * value / max, pix.height());
        return pix;
    }
}

QPixmap T_room::get_bar_pixmap(int value, int max, const QString &file)
{
    QPixmap pix(file);
    pix.resize(pix.width() * value / max, pix.height());
    return pix;
}
