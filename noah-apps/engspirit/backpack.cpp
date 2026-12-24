/*
 * backpack.cpp: the pet's backpack window (vendor TU 0x4f7860..0x51e0e0):
 * Back_ButtonArea, Back_DepositArea, Back_Variety, backMessageBox and
 * exe_ResBackpack. Function order follows the vendor's addresses.
 *
 * The repeated picture-loading sequences were written once and expanded
 * mechanically; this file is the source now.
 *
 * Vendor quirks kept are marked "Vendor quirk" at each place.
 */
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <qapplication.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qfont.h>

#include "backpack.h"
#include "ressave.h"
#include "respack.h"
#include "resbase.h"
#include "consumeobj.h"
#include "decorateobj.h"
#include "equipobj.h"
#include "mybutton.h"
#include "petrole.h"
#include "room.h"
#include "randtrigger.h"
#include "startwin.h"
#include "QScreenWindows.h"

using namespace std;

static int back_box_show;           /* 0x73a8d4 a dialog box is open */
static int depo_row[3];             /* 0x73a8d8 grid rows in use (1, 2, 3 or 0) */

void Back_ButtonArea::Init_button_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/backpack/backdrop.png")) {
    } else {
        cout << endl << " **backpack** Backdrop.png load error !" << endl;
    }
    if (deco == NULL) {
        if (consume_heng_up.load("/mnt/Data/pe/icons/backpack/button/consume_heng_up.png")) {
        } else {
            cout << endl << " **backpack** consume_heng_up.png load error !" << endl;
        }
        if (decorate_heng_up.load("/mnt/Data/pe/icons/backpack/button/decorate_heng_up.png")) {
        } else {
            cout << endl << " **backpack** decorate_heng_up.png load error !" << endl;
        }
        if (equip_heng_up.load("/mnt/Data/pe/icons/backpack/button/equip_heng_up.png")) {
        } else {
            cout << endl << " **backpack** equip_heng_up.png load error !" << endl;
        }
    } else {
        if (consume_heng_up.load("/mnt/Data/pe/icons/backpack/button/consume_heng_wu.png")) {
        } else {
            cout << endl << " **backpack** consume_heng_wu.png load error !" << endl;
        }
        if (decorate_heng_up.load("/mnt/Data/pe/icons/backpack/button/decorate_heng_wu.png")) {
        } else {
            cout << endl << " **backpack** decorate_heng_wu.png load error !" << endl;
        }
        if (equip_heng_up.load("/mnt/Data/pe/icons/backpack/button/equip_heng_wu.png")) {
        } else {
            cout << endl << " **backpack** equip_heng_wu.png load error !" << endl;
        }
    }
    if (button_s2.load("/mnt/Data/pe/icons/backpack/button/button_s2.png")) {
    } else {
        cout << endl << " **backpack** Button_s2.png load error !" << endl;
    }
    if (button_s1.load("/mnt/Data/pe/icons/backpack/button/button_s1.png")) {
    } else {
        cout << endl << " **backpack** Button_s1.png load error !" << endl;
    }
    if (button_s3.load("/mnt/Data/pe/icons/backpack/button/button_s3.png")) {
    } else {
        cout << endl << " **backpack** Button_s3.png load error !" << endl;
    }
}

void Back_DepositArea::Init_depo_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/backpack/backdrop.png")) {
    } else {
        cout << endl << " **backpack** Backdrop.png load error ! " << endl;
    }
    if (left_up.load("/mnt/Data/pe/icons/backpack/button/left_up.png")) {
    } else {
        cout << endl << " **backpack** Left_up.png load error ! " << endl;
    }
    if (right_up.load("/mnt/Data/pe/icons/backpack/button/right_up.png")) {
    } else {
        cout << endl << " **backpack** Right_up.png load error ! " << endl;
    }
    if (box.load("/mnt/Data/pe/icons/backpack/button/box.png")) {
    } else {
        cout << endl << " **backpack** Box.png load error ! " << endl;
    }
    if (button_s2.load("/mnt/Data/pe/icons/backpack/button/button_s2.png")) {
    } else {
        cout << endl << " **backpack** Button_s2.png load error ! " << endl;
    }
    if (button_s1.load("/mnt/Data/pe/icons/backpack/button/button_s1.png")) {
    } else {
        cout << endl << " **backpack** Button_s1.png load error ! " << endl;
    }
    if (button_s3.load("/mnt/Data/pe/icons/backpack/button/button_s3.png")) {
    } else {
        cout << endl << " **backpack** Button_s3.png load error ! " << endl;
    }
}

Back_Variety::~Back_Variety()
{
    cout << endl << " **backpack** Back_Variety::~Back_Variety" << endl;
    delete button_area;
    delete depo_area;
    delete buffer;
}

void Back_ButtonArea::list_butt_show(int n)
{
    if (list_show != n)
        list_show = n;
    else
        list_show = 0;
    update();
}

void Back_ButtonArea::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (back_box_show == 0 && deco == NULL) {
        press_x = x;
        press_y = y;
    }
}

int Back_DepositArea::getMoney()
{
    return money;
}

int Back_DepositArea::getResClass()
{
    return res_class;
}

void Back_DepositArea::class_DataNull()
{
    int i;
    for (i = 0; i < 9; i++) {
        consume_data[i] = consume_null;
        decorate_data[i] = decorate_null;
        equip_data[i] = equip_null;
        primp_data[i] = primp_null;
        miss_data[i] = miss_null;
    }
}

void Back_DepositArea::Init_DepoData()
{
    money = pet->money;
}

void backMessageBox::delete_all_win()
{
    delete this;
}

void Back_DepositArea::Init_depo_list()
{
    std::list<void *>::iterator it;
    int count = 0;
    int rows = 0;

    for (it = depo_list->begin(); it != depo_list->end(); it++)
        count++;
    if (count % 3) {
        rows = count / 3;
        rows++;
    } else {
        if (count == 0)
            rows = 0;
        rows = count / 3;
    }
    depo_count = count;
    depo_rows = rows;
    if (depo_rows >= 3) {
        depo_row[2] = 3;
        depo_row[1] = 2;
        depo_row[0] = 1;
    } else if (depo_rows == 2) {
        depo_row[2] = 0;
        depo_row[1] = 2;
        depo_row[0] = 1;
    } else if (depo_rows == 1) {
        depo_row[2] = 0;
        depo_row[1] = 0;
        depo_row[0] = 1;
    } else if (depo_rows == 0) {
        depo_row[2] = 0;
        depo_row[1] = 0;
        depo_row[0] = 0;
    }
}

void Back_Variety::close_varDemo()
{
    cout << endl << " **backpack** Back_Variety::close_varDemo" << endl;
    close();
    pet->money = depo_area->getMoney();
    delete this;
}

void Back_ButtonArea::Init_affix_button()
{
    QPainter p(&backdrop);
    p.drawPixmap(0xb1, 0x22, consume_heng_up);
    p.drawPixmap(0xd7, 0x22, decorate_heng_up);
    p.drawPixmap(0xfd, 0x22, equip_heng_up);
}

void Back_ButtonArea::list_buttShow(int n)
{
    if (list_show != n)
        list_show = n;
    else
        list_show = 0;
    /* Vendor quirk: both branches clear the state. */
    if (consume_down == 1)
        consume_down = 0;
    else
        consume_down = 0;
    if (decorate_down == 1)
        decorate_down = 0;
    else
        decorate_down = 0;
    if (equip_down == 1)
        equip_down = 0;
    else
        equip_down = 0;
    update();
}

void Back_DepositArea::mousePressEvent(QMouseEvent *e)
{
    cout << endl << " **backpack** Back_DepositArea::mousePressEvent " << endl;
    int x = e->pos().x();
    int y = e->pos().y();
    if (back_box_show == 0 && butt_down == 0) {
        if (x >= 1 && x <= 0x29 && y >= 3 && y <= 0x2b) {
            cout << endl << " **backpack** BACK_RES_NUM_ONE " << endl;
            depo_cell = 1;
        } else if (x >= 0x2b && x <= 0x53 && y >= 3 && y <= 0x2b) {
            cout << endl << " **backpack** BACK_RES_NUM_TWO " << endl;
            depo_cell = 2;
        } else if (x >= 0x55 && x <= 0x7d && y >= 3 && y <= 0x2b) {
            cout << endl << " **backpack** BACK_RES_NUM_THREE " << endl;
            depo_cell = 3;
        } else if (x >= 1 && x <= 0x29 && y >= 0x2d && y <= 0x55) {
            cout << endl << " **backpack** BACK_RES_NUM_FOUR " << endl;
            depo_cell = 4;
        } else if (x >= 0x2b && x <= 0x53 && y >= 0x2d && y <= 0x55) {
            cout << endl << " **backpack** BACK_RES_NUM_FIVE " << endl;
            depo_cell = 5;
        } else if (x >= 0x55 && x <= 0x7d && y >= 0x2d && y <= 0x55) {
            cout << endl << " **backpack** BACK_RES_NUM_SIX " << endl;
            depo_cell = 6;
        } else if (x >= 1 && x <= 0x29 && y >= 0x57 && y <= 0x7f) {
            cout << endl << " **backpack** BACK_RES_NUM_SEVEN " << endl;
            depo_cell = 7;
        } else if (x >= 0x2b && x <= 0x53 && y >= 0x57 && y <= 0x7f) {
            cout << endl << " **backpack** BACK_RES_NUM_EIGHT " << endl;
            depo_cell = 8;
        } else if (x >= 0x55 && x <= 0x7d && y >= 0x57 && y <= 0x7f) {
            cout << endl << " **backpack** BACK_RES_NUM_NINE " << endl;
            depo_cell = 9;
        }
        if (x >= 0x53 && x <= 0x65 && y >= 0x80 && y <= 0x92) {
            if (left_down_pix.isNull()) {
                if (left_down_pix.load("/mnt/Data/pe/icons/backpack/button/left_down.png")) {
                } else {
                    cout << endl << " **backpack** Left_down.png load error !" << endl;
                }
            }
            left_down = 1;
            right_down = 0;
        } else if (x > 0x6d && x < 0x81 && y > 0x7f && y < 0x93) {
            if (right_down_pix.isNull()) {
                if (right_down_pix.load("/mnt/Data/pe/icons/backpack/button/right_down.png")) {
                } else {
                    cout << endl << " **backpack** Right_down.png load error !" << endl;
                }
            }
            left_down = 0;
            right_down = 1;
        }
        update();
    }
    if (back_box_show == 0 && butt_down == 1) {
        if (res_class >= 10 && res_class <= 13) {
            if (x >= 4 && x <= 0x29 && y > -1 && y <= 0x10) {
                if (food_down_pix.isNull()) {
                    if (food_down_pix.load("/mnt/Data/pe/icons/backpack/button/food_down.png")) {
                    } else {
                        cout << endl << " **backpack** Food_down.png load error ! " << endl;
                    }
                }
                food_down = 1;
            } else if (x >= 4 && x <= 0x29 && y >= 0x12 && y <= 0x22) {
                if (cleanliness_down_pix.isNull()) {
                    if (cleanliness_down_pix.load("/mnt/Data/pe/icons/backpack/button/cleanliness_down.png")) {
                    } else {
                        cout << endl << " **backpack** Cleanliness_down.png load error ! " << endl;
                    }
                }
                cleanliness_down = 1;
            } else if (x >= 4 && x <= 0x29 && y >= 0x24 && y <= 0x34) {
                if (teshu_down_pix.isNull()) {
                    if (teshu_down_pix.load("/mnt/Data/pe/icons/backpack/button/teshu_down.png")) {
                    } else {
                        cout << endl << " **backpack** teshu_down.png load error ! " << endl;
                    }
                }
                teshu_down = 1;
            }
        } else if (res_class >= 20 && res_class <= 24) {
            if (x >= 0x2a && x <= 0x4f && y > -1 && y <= 0x10) {
                if (headdress_down_pix.isNull()) {
                    if (headdress_down_pix.load("/mnt/Data/pe/icons/backpack/button/headdress_down.png")) {
                    } else {
                        cout << endl << " **backpack** Headdress_down.png load error ! " << endl;
                    }
                }
                headdress_down = 1;
            } else if (x >= 0x2a && x <= 0x4f && y >= 0x12 && y <= 0x22) {
                if (amusement_down_pix.isNull()) {
                    if (amusement_down_pix.load("/mnt/Data/pe/icons/backpack/button/amusement_down.png")) {
                    } else {
                        cout << endl << " **backpack** Amusement_down.png load error ! " << endl;
                    }
                }
                amusement_down = 1;
            } else if (x >= 0x2a && x <= 0x4f && y >= 0x24 && y <= 0x34) {
                if (furniture_down_pix.isNull()) {
                    if (furniture_down_pix.load("/mnt/Data/pe/icons/backpack/button/furniture_down.png")) {
                    } else {
                        cout << endl << " **backpack** Furniture_down.png load error ! " << endl;
                    }
                }
                furniture_down = 1;
            } else if (x >= 0x2a && x <= 0x4f && y >= 0x36 && y <= 0x46) {
                if (fitment_down_pix.isNull()) {
                    if (fitment_down_pix.load("/mnt/Data/pe/icons/backpack/button/fitment_down.png")) {
                    } else {
                        cout << endl << " **backpack** Fitment_down.png load error ! " << endl;
                    }
                }
                fitment_down = 1;
            }
        } else if (res_class >= 30 && res_class <= 33) {
            if (x >= 0x50 && x <= 0x75 && y > -1 && y <= 0x10) {
                if (arms_down_pix.isNull()) {
                    if (arms_down_pix.load("/mnt/Data/pe/icons/backpack/button/arms_down.png")) {
                    } else {
                        cout << endl << " **backpack** Arms_down.png load error ! " << endl;
                    }
                }
                arms_down = 1;
            } else if (x >= 0x50 && x <= 0x75 && y >= 0x12 && y <= 0x22) {
                if (nurse_down_pix.isNull()) {
                    if (nurse_down_pix.load("/mnt/Data/pe/icons/backpack/button/nurse_down.png")) {
                    } else {
                        cout << endl << " **backpack** Nurse_down.png load error ! " << endl;
                    }
                }
                nurse_down = 1;
            } else if (x >= 0x50 && x <= 0x75 && y >= 0x24 && y <= 0x34) {
                if (trump_down_pix.isNull()) {
                    if (trump_down_pix.load("/mnt/Data/pe/icons/backpack/button/trump_down.png")) {
                    } else {
                        cout << endl << " **backpack** Trump_down.png load error ! " << endl;
                    }
                }
                trump_down = 1;
            }
        }
        update();
    }
    press_x = x;
    press_y = y;
}

void Back_DepositArea::Init_depo_button()
{
    QPainter p(&backdrop);
    p.drawPixmap(0x100, 0xb5, left_up);
    p.drawPixmap(0x11b, 0xb5, right_up);
}

Back_ButtonArea::Back_ButtonArea(DecorateObject *deco, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, 0)
{
    setBackgroundMode(NoBackground);
    setGeometry(0xad, 0x1d, 0x78, 0x18);
    this->deco = deco;
    buffer = new QPixmap(0x140, 0xf0);
    buffer->fill(white);
    consume_down = 0;
    decorate_down = 0;
    equip_down = 0;
    list_show = 0;
    press_x = 0;
    press_y = 0;
    Init_button_picture();
    connect(this, SIGNAL(clack_button(int)), this, SLOT(list_butt_show(int)));
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

void Back_DepositArea::depo_buttShow(int n)
{
    if (butt_show != n) {
        butt_show = n;
        butt_down = 1;
    } else {
        butt_show = 0;
        butt_down = 0;
    }
    update();
}

void Back_Variety::Init_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/backpack/backdrop.png")) {
    } else {
        cout << endl << " **backpack** backdrop.png load error ! " << endl;
    }
    if (close_up.load("/mnt/Data/pe/icons/backpack/button/close_up.png")) {
    } else {
        cout << endl << " **backpack** close_up.png load error ! " << endl;
    }
    if (hellp_up.load("/mnt/Data/pe/icons/backpack/button/hellp_up.png")) {
    } else {
        cout << endl << " **backpack** hellp_up.png load error ! " << endl;
    }
    if (deco == NULL) {
        if (fettle_up.load("/mnt/Data/pe/icons/backpack/button/fettle_up.png")) {
        } else {
            cout << endl << " **backpack** fettle_up.png load error ! " << endl;
        }
        if (configuration_up.load("/mnt/Data/pe/icons/backpack/button/configuration_up.png")) {
        } else {
            cout << endl << " **backpack** configuration_up.png load error ! " << endl;
        }
    } else {
        if (fettle_up.load("/mnt/Data/pe/icons/backpack/button/fettle_wu.png")) {
        } else {
            cout << endl << " **backpack** fettle_wu.png load error ! " << endl;
        }
        if (configuration_up.load("/mnt/Data/pe/icons/backpack/button/configuration_wu.png")) {
        } else {
            cout << endl << " **backpack** configuration_wu.png load error ! " << endl;
        }
    }
}

void Back_Variety::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (x >= 0x108 && x <= 0x11a && y >= 6 && y <= 0x18) {
        if (hellp_down.isNull()) {
            if (hellp_down.load("/mnt/Data/pe/icons/backpack/button/hellp_down.png")) {
            } else {
                cout << endl << " **backpack** hellp_down.png load error ! " << endl;
            }
        }
        close_down = 0;
        help_down = 1;
        fettle_down = 0;
        configuration_down = 0;
    } else if (x > 0x11d && x < 0x131 && y > 5 && y < 0x19) {
        if (close_down_pix.isNull()) {
            if (close_down_pix.load("/mnt/Data/pe/icons/backpack/button/close_down.png")) {
            } else {
                cout << endl << " **backpack** close_down.png load error ! " << endl;
            }
        }
        close_down = 1;
        help_down = 0;
        fettle_down = 0;
        configuration_down = 0;
    }
    if (back_box_show == 0 && deco == NULL) {
        if (x >= 0xa7 && x <= 0xe3 && y >= 0xd2 && y <= 0xea) {
            if (fettle_down_pix.isNull()) {
                if (fettle_down_pix.load("/mnt/Data/pe/icons/backpack/button/fettle_down.png")) {
                } else {
                    cout << endl << " **backpack** fettle_down.png load error ! " << endl;
                }
            }
            close_down = 0;
            help_down = 0;
            fettle_down = 1;
            configuration_down = 0;
        } else if (x > 0xef && x < 0x12d && y > 0xd1 && y < 0xeb) {
            if (configuration_down_pix.isNull()) {
                if (configuration_down_pix.load("/mnt/Data/pe/icons/backpack/button/configuration_down.png")) {
                } else {
                    cout << endl << " **backpack** configuration_down.png load error ! " << endl;
                }
            }
            close_down = 0;
            help_down = 0;
            fettle_down = 0;
            configuration_down = 1;
        }
    }
    press_x = x;
    press_y = y;
    update();
}

void Back_ButtonArea::mouseReleaseEvent(QMouseEvent *e)
{
    if (back_box_show == 0 && deco == NULL) {
        /* Vendor quirk: the third test of each tab checks press_x again
           instead of press_y. */
        if (press_x >= 5 && press_x <= 0x28 && press_x >= 6 && press_y <= 0x15) {
            if (consume_heng_down.isNull()) {
                if (consume_heng_down.load("/mnt/Data/pe/icons/backpack/button/consume_heng_down.png")) {
                } else {
                    cout << endl << " **backpack** Consume_heng_down.png load error !" << endl;
                }
            }
            if (consume_down == 0)
                consume_down = 1;
            else
                consume_down = 0;
            decorate_down = 0;
            equip_down = 0;
            emit clack_button(10);
            update();
        } else if (press_x >= 0x2b && press_x <= 0x4e && press_x >= 6 && press_y <= 0x15) {
            if (decorate_heng_down.isNull()) {
                if (decorate_heng_down.load("/mnt/Data/pe/icons/backpack/button/decorate_heng_down.png")) {
                } else {
                    cout << endl << " **backpack** Decorate_heng_down.png load error !" << endl;
                }
            }
            consume_down = 0;
            if (decorate_down == 0)
                decorate_down = 1;
            else
                decorate_down = 0;
            equip_down = 0;
            emit clack_button(20);
            update();
        } else if (press_x > 0x50 && press_x < 0x75 && press_x > 5 && press_y < 0x16) {
            if (equip_heng_down.isNull()) {
                if (equip_heng_down.load("/mnt/Data/pe/icons/backpack/button/equip_heng_down.png")) {
                } else {
                    cout << endl << " **backpack** Equip_heng_down.png load error !" << endl;
                }
            }
            consume_down = 0;
            decorate_down = 0;
            if (equip_down == 0)
                equip_down = 1;
            else
                equip_down = 0;
            emit clack_button(30);
            update();
        }
    }
}

Back_DepositArea::Back_DepositArea(T_room *room, DecorateObject *deco, int res_class,
                                   QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, 0)
{
    setBackgroundMode(NoBackground);
    setGeometry(0xad, 0x35, 0x8d, 0x99);
    buffer = new QPixmap(0x140, 0xf0);
    buffer->fill(white);
    box_buffer = new QPixmap(0x140, 0xf0);
    /* Vendor quirk: fills buffer again instead of box_buffer. */
    buffer->fill(white);
    consume_null = new ConsumeObject;
    decorate_null = new DecorateObject;
    equip_null = new EquipmentObject;
    primp_null = new PetPrimp;
    miss_null = new MissionRes;
    this->room = room;
    this->deco = deco;
    depo_cell = 1;
    if (res_class == 10)
        this->res_class = shop_ress_class;
    else
        this->res_class = res_class;
    press_x = 0;
    press_y = 0;
    depo_count = 0;
    depo_rows = 0;
    money = 0;
    ress_id = 0;
    butt_show = 0;
    butt_down = 0;
    left_down = 0;
    right_down = 0;
    food_down = 0;
    cleanliness_down = 0;
    teshu_down = 0;
    amusement_down = 0;
    headdress_down = 0;
    fitment_down = 0;
    furniture_down = 0;
    arms_down = 0;
    nurse_down = 0;
    trump_down = 0;
    page_list = new std::list<void *>;
    filter_list = new std::list<void *>;
    if (deco == NULL) {
        if (this->res_class >= 10 && this->res_class <= 13) {
            depo_list = (std::list<void *> *)reSave->getConsumeSave();
            if (this->res_class != 10)
                depo_list = depoFiltrate_list(this->res_class, depo_list);
        } else if (this->res_class >= 20 && this->res_class <= 24 && this->res_class != 23) {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            if (this->res_class != 20)
                depo_list = depoFiltrate_list(this->res_class, depo_list);
        } else if (this->res_class == 23) {
            depo_list = (std::list<void *> *)reSave->getPrimpSave();
        } else if (this->res_class >= 30 && this->res_class <= 33) {
            depo_list = (std::list<void *> *)reSave->getEquipmentSave();
            if (this->res_class != 30)
                depo_list = depoFiltrate_list(this->res_class, depo_list);
        } else if (this->res_class == 40) {
            depo_list = (std::list<void *> *)reSave->getMissSave();
        }
    } else {
        depo_list = (std::list<void *> *)reSave->getDecorateSave();
        depo_list = depoDecorate_list(deco, depo_list);
    }
    Init_depo_list();
    to_depoList();
    Init_DepoData();
    Init_depo_picture();
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
    connect(this, SIGNAL(ress_depUse()), this, SLOT(depo_ress_use()));
    connect(this, SIGNAL(list_useShow(int)), this, SLOT(list_depoShow(int)));
    connect(this, SIGNAL(clack_dbutton(int)), this, SLOT(list_depoShow(int)));
    if (this->room != NULL)
        connect(this, SIGNAL(ress_add_decorat(Back_DepositArea *,DecorateObject *)),
                this->room, SLOT(decoration_add(Back_DepositArea *,DecorateObject *)));
}

void Back_DepositArea::to_depoList()
{
    int count = 0;
    std::list<void *>::iterator it;

    for (it = depo_list->begin(); it != depo_list->end(); it++) {
        if (count >= 9)
            break;
        page_list->push_back(*it);
        count++;
    }
}

void Back_DepositArea::clack_depo_up()
{
    int added = 0;
    int pos = 0;
    int found_pos = 1;
    int found = 0;
    std::list<void *> *tmp = new std::list<void *>;
    std::list<void *>::iterator it;

    if (depo_cell == 1) {
        page_list->clear();
        for (it = depo_list->begin(); it != depo_list->end(); it++) {
            switch (res_class) {
            case 10:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 11:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 12:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 13:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 20:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 21:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 22:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 23:
                if (((ResBase *)*it)->getID() == primp_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 24:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 30:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 31:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 32:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 33:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 40:
                if (((ResBase *)*it)->getID() == miss_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            default:
                cout << endl << " **backpack** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :" << res_class << " error" << endl;
                break;
            }
            if (found == 1 && added < 6 && found_pos != 0) {
                page_list->push_back(*it);
                added++;
            } else if (added < 6 && found_pos != 0) {
            } else {
                break;
            }
            pos++;
        }
        if (found_pos == 0) {
            added = 0;
            for (it = depo_list->begin(); it != depo_list->end(); it++) {
                if (found_pos == 0 && added < 9) {
                    page_list->push_back(*it);
                } else if (added < 9 && found_pos == 0) {
                } else {
                    break;
                }
                added++;
            }
        } else if (found_pos != 0 && found_pos != 1) {
            added = 0;
            pos = 0;
            found = 0;
            for (it = depo_list->begin(); it != depo_list->end(); it++) {
                if (pos >= 3)
                    break;
                if (found_pos - 3 == added)
                    found = 1;
                if (found == 1) {
                    tmp->push_front(*it);
                    pos++;
                }
                added++;
            }
            for (it = tmp->begin(); it != tmp->end(); it++)
                page_list->push_front(*it);
            depo_cell = 3;
        }
        if (found_pos != 0 && found_pos != 1) {
            depo_row[0]--;
            depo_row[1]--;
            depo_row[2]--;
        }
    } else if (depo_cell > 1) {
        depo_cell--;
    }
    delete tmp;
}

void Back_DepositArea::keyReleaseEvent(int key)
{
    switch (key) {
    case 0:
        cout << endl << " **Res_Back** (KEY_UP) Back_DepositArea: " << endl;
        clack_depo_up();
        break;
    case 1:
        cout << endl << " **Res_Back** (KEY_DOWN) Back_DepositArea: " << endl;
        clack_depo_down();
        break;
    }
    update();
}

void Back_Variety::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Qt::Key_Up:
        depo_area->keyReleaseEvent(0);
        break;
    case Qt::Key_Down:
        depo_area->keyReleaseEvent(1);
        break;
    case Qt::Key_Left:
        cout << endl << " **Res_Back** VarietyShop::Key_Left" << endl;
        break;
    case Qt::Key_Right:
        cout << endl << " **Res_Back** VarietyShop::Key_Right" << endl;
        break;
    }
}

void Back_DepositArea::depo_ress_add(int id)
{
    if (reSave->ress_add(id, 1, 0) != 0)
        cout << endl << " **backpack** ress add OK" << endl;
    list_depoShow(res_class);
}

std::list<void *> *Back_DepositArea::depoFiltrate_list(int cls, std::list<void *> *list)
{
    int count = 0;
    std::list<void *>::iterator it;

    filter_list->clear();
    for (it = list->begin(); it != list->end(); it++) {
        switch (cls) {
        case 11:
            if (((ResBase *)*it)->getClass() == 0) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 12:
            if (((ResBase *)*it)->getClass() == 1) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 13:
            if (((ResBase *)*it)->getClass() == 2) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 21:
            if (((ResBase *)*it)->getClass() == 6) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 22:
            if (((ResBase *)*it)->getClass() == 4) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 24:
            if (((ResBase *)*it)->getClass() == 5) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 31:
            if (((ResBase *)*it)->getClass() == 7) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 32:
            if (((ResBase *)*it)->getClass() == 9) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        case 33:
            if (((ResBase *)*it)->getClass() == 8) {
                filter_list->push_back(*it);
                count++;
            }
            break;
        default:
            /* Vendor quirk: octal escapes in the message ("11\\12..." meant
               "11/12/..."); prints the member res_class, not cls. */
            cout << endl << " **backpack** Error: 11\12\13\21\22\24\31\32\33 :" << res_class << " error" << endl;
            break;
        }
    }
    cout << endl << " **backpack** == 背包 == " << endl;
    cout << " **backpack** == 该类包中物品数量: " << count << endl;
    cout << " **backpack** == " << endl;
    return filter_list;
}

void Back_DepositArea::paintEvent(QPaintEvent *e)
{
    cout << endl << " **backpack** Back_DepositArea::paintEvent" << endl;
    QColor color(0xff, 0xff, 0xff);
    QTextCodec *codec = qApp->defaultCodec();
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QPainter p(&backdrop);
    QString str("");
    depo_Bale();
    switch (depo_cell) {
    case 1:
        p.drawPixmap(173, 55, box);
        break;
    case 2:
        p.drawPixmap(214, 55, box);
        break;
    case 3:
        p.drawPixmap(255, 55, box);
        break;
    case 4:
        p.drawPixmap(173, 96, box);
        break;
    case 5:
        p.drawPixmap(214, 96, box);
        break;
    case 6:
        p.drawPixmap(255, 96, box);
        break;
    case 7:
        p.drawPixmap(173, 137, box);
        break;
    case 8:
        p.drawPixmap(214, 137, box);
        break;
    case 9:
        p.drawPixmap(255, 137, box);
        break;
    }
    Init_depo_button();
    if (left_down == 1)
        p.drawPixmap(0x100, 0xb5, left_down_pix);
    else if (right_down == 1)
        p.drawPixmap(0x11b, 0xb5, right_down_pix);
    if (butt_show == 10)
        p.drawPixmap(0xb0, 0x33, button_s2);
    else if (butt_show == 20)
        p.drawPixmap(0xd6, 0x33, button_s1);
    else if (butt_show == 30)
        p.drawPixmap(0xfd, 0x33, button_s3);
    if (food_down == 1)
        p.drawPixmap(0xb0, 0x34, food_down_pix);
    else if (cleanliness_down == 1)
        p.drawPixmap(0xb0, 0x46, cleanliness_down_pix);
    else if (teshu_down == 1)
        p.drawPixmap(0xb0, 0x58, teshu_down_pix);
    else if (headdress_down == 1)
        p.drawPixmap(0xd6, 0x34, headdress_down_pix);
    else if (amusement_down == 1)
        p.drawPixmap(0xd6, 0x46, amusement_down_pix);
    else if (furniture_down == 1)
        p.drawPixmap(0xd6, 0x58, furniture_down_pix);
    else if (fitment_down == 1)
        p.drawPixmap(0xd6, 0x6a, fitment_down_pix);
    else if (arms_down == 1)
        p.drawPixmap(0xfd, 0x34, arms_down_pix);
    else if (nurse_down == 1)
        p.drawPixmap(0xfd, 0x46, nurse_down_pix);
    else if (trump_down == 1)
        p.drawPixmap(0xfd, 0x58, trump_down_pix);
    str.sprintf("%d", money);
    p.setPen(color);
    p.drawText(0xb5, 0xb9, 0x3d, 0x14, 2, str);
    bitBlt(this, 0, 0, &backdrop, 0xad, 0x35, backdrop.size().width(), backdrop.size().height());
}

void Back_ButtonArea::paintEvent(QPaintEvent *e)
{
    cout << endl << " **backpack** Back_ButtonArea::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QPainter p(&backdrop);
    Init_affix_button();
    if (consume_down == 1)
        p.drawPixmap(0xb1, 0x22, consume_heng_down);
    else if (decorate_down == 1)
        p.drawPixmap(0xd7, 0x22, decorate_heng_down);
    else if (equip_down == 1)
        p.drawPixmap(0xfd, 0x22, equip_heng_down);
    if (list_show == 10)
        p.drawPixmap(0xb0, 0x33, button_s2);
    else if (list_show == 20)
        p.drawPixmap(0xd6, 0x33, button_s1);
    else if (list_show == 30)
        p.drawPixmap(0xfd, 0x33, button_s3);
    bitBlt(this, 0, 0, &backdrop, 0xad, 0x1d, backdrop.size().width(), backdrop.size().height());
}

void Back_DepositArea::depo_error_show()
{
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    bitBlt(&box_pix, 0, 0, box_buffer, 0, 0, box_buffer->size().width(), box_buffer->size().height());
    QPainter p(&box_pix);
    p.drawPixmap(0, 0, error_pix);
    backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_pix, pix1, 0, 0, pix2, 0, 0, pix3,
        0xe5, 0x4f, 0x14, 0x14,
        "/mnt/Data/pe/icons/backpack/button/close_up.png",
        "/mnt/Data/pe/icons/backpack/button/close_down.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
    box->show();
}

void Back_DepositArea::depo_food_show()
{
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    bitBlt(&box_pix, 0, 0, box_buffer, 0, 0, box_buffer->size().width(), box_buffer->size().height());
    QPainter p(&box_pix);
    p.drawPixmap(0, 0, box_error);
    backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_pix, pix1, 0, 0, pix2, 0, 0, pix3,
        0xe5, 0x4f, 0x14, 0x14,
        "/mnt/Data/pe/icons/backpack/button/close_up.png",
        "/mnt/Data/pe/icons/backpack/button/close_down.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
    box->show();
}

void Back_DepositArea::depo_food_full()
{
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    if (food_full.isNull()) {
        if (food_full.load("/mnt/Data/pe/icons/backpack/food_full.png")) {
        } else {
            cout << endl << " **backpack** food_full.png load error ! " << endl;
        }
    }
    bitBlt(&box_pix, 0, 0, box_buffer, 0, 0, box_buffer->size().width(), box_buffer->size().height());
    QPainter p(&box_pix);
    p.drawPixmap(0, 0, food_full);
    backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_pix, pix1, 0, 0, pix2, 0, 0, pix3,
        0xe5, 0x4f, 0x14, 0x14,
        "/mnt/Data/pe/icons/backpack/button/close_up.png",
        "/mnt/Data/pe/icons/backpack/button/close_down.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
    box->show();
}

void Back_DepositArea::depo_food_veryfull()
{
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    if (food_veryfull.isNull()) {
        if (food_veryfull.load("/mnt/Data/pe/icons/backpack/food_veryfull.png")) {
        } else {
            cout << endl << " **backpack** food_veryfull.png load error ! " << endl;
        }
    }
    bitBlt(&box_pix, 0, 0, box_buffer, 0, 0, box_buffer->size().width(), box_buffer->size().height());
    QPainter p(&box_pix);
    p.drawPixmap(0, 0, food_veryfull);
    backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_pix, pix1, 0, 0, pix2, 0, 0, pix3,
        0xe5, 0x4f, 0x14, 0x14,
        "/mnt/Data/pe/icons/backpack/button/close_up.png",
        "/mnt/Data/pe/icons/backpack/button/close_down.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
    box->show();
}

void Back_DepositArea::go_home_error()
{
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    bitBlt(&box_pix, 0, 0, box_buffer, 0, 0, box_buffer->size().width(), box_buffer->size().height());
    QPainter p(&box_pix);
    p.drawPixmap(0, 0, box_error);
    backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_pix, pix1, 0, 0, pix2, 0, 0, pix3,
        0xe5, 0x4f, 0x14, 0x14,
        "/mnt/Data/pe/icons/backpack/button/close_up.png",
        "/mnt/Data/pe/icons/backpack/button/close_down.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
    box->show();
}

Back_ButtonArea::~Back_ButtonArea()
{
    cout << endl << " **backpack** Back_ButtonArea::~Back_ButtonArea " << endl;
    delete buffer;
}


Back_DepositArea::~Back_DepositArea()
{
    cout << endl << " **backpack** Back_DepositArea::~Back_DepositArea" << endl;
    delete consume_null;
    delete decorate_null;
    delete equip_null;
    delete primp_null;
    delete miss_null;
    delete page_list;
    delete filter_list;
    delete buffer;
    delete box_buffer;
}

void Back_DepositArea::mouseReleaseEvent(QMouseEvent *e)
{
    cout << endl << " **backpack** Back_DepositArea::mouseReleaseEvent " << endl;
    if (back_box_show == 0 && butt_down == 0) {
        if (press_x >= 0x53 && press_x <= 0x65 && press_y >= 0x80 && press_y <= 0x92) {
            clack_depo_up();
        } else if (press_x > 0x6d && press_x < 0x81 && press_y > 0x7f && press_y < 0x93) {
            clack_depo_down();
        }
        if (press_x > 9 && press_x < 0x83 && press_y > 6 && press_y < 0x80)
            emit ress_depUse();
        left_down = 0;
        right_down = 0;
        update();
    }
    if (back_box_show == 0 && butt_down == 1) {
        if (res_class >= 10 && res_class <= 13) {
            if (press_x >= 4 && press_x <= 0x29 && press_y >= 3 && press_y <= 0x13) {
                emit clack_dbutton(11);
            } else if (press_x >= 4 && press_x <= 0x29 && press_y >= 0x15 && press_y <= 0x25) {
                emit clack_dbutton(12);
            } else if (press_x > 3 && press_x < 0x2a && press_y > 0x26 && press_y < 0x38) {
                emit clack_dbutton(13);
            }
        } else if (res_class >= 20 && res_class <= 24) {
            if (press_x >= 0x2b && press_x <= 0x50 && press_y >= 3 && press_y <= 0x13) {
                emit clack_dbutton(23);
            } else if (press_x >= 0x2b && press_x <= 0x50 && press_y >= 0x15 && press_y <= 0x25) {
                emit clack_dbutton(21);
            } else if (press_x >= 0x2b && press_x <= 0x50 && press_y >= 0x27 && press_y <= 0x37) {
                emit clack_dbutton(24);
            } else if (press_x > 0x2a && press_x < 0x51 && press_y > 0x38 && press_y < 0x4a) {
                emit clack_dbutton(22);
            }
        } else if (res_class >= 30 && res_class <= 33) {
            if (press_x >= 0x50 && press_x <= 0x75 && press_y >= 3 && press_y <= 0x13) {
                emit clack_dbutton(31);
            } else if (press_x >= 0x50 && press_x <= 0x75 && press_y >= 0x15 && press_y <= 0x25) {
                emit clack_dbutton(32);
            } else if (press_x > 0x4f && press_x < 0x76 && press_y > 0x26 && press_y < 0x38) {
                emit clack_dbutton(33);
            }
        }
        emit menu_button_hide(0);
        butt_show = 0;
        butt_down = 0;
        food_down = 0;
        cleanliness_down = 0;
        teshu_down = 0;
        amusement_down = 0;
        headdress_down = 0;
        fitment_down = 0;
        furniture_down = 0;
        arms_down = 0;
        nurse_down = 0;
        trump_down = 0;
        update();
    }
}

void Back_DepositArea::depo_Bale()
{
    cout << endl << " **backpack** Back_DepositArea::pdepo_Bale" << endl;
    int n = 0;
    int col = 0;
    int row = 0;
    std::list<void *>::iterator it;
    QColor color(0xff, 0xff, 0xff);
    QPainter p(&backdrop);
    QString str("");
    class_DataNull();
    p.setPen(color);
    for (it = page_list->begin(); it != page_list->end(); it++) {
        if (n % 3 == 0 && n != 0) {
            col = 0;
            row++;
        }
        switch (res_class) {
        case 10:
            consume_data[n] = (ConsumeObject *)*it;
            if (consume_data[n]->getImage().isNull())
                res_pack->getResPixmap(consume_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, consume_data[n]->getImage());
            str.sprintf("%d", consume_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 11:
            consume_data[n] = (ConsumeObject *)*it;
            if (consume_data[n]->getImage().isNull())
                res_pack->getResPixmap(consume_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, consume_data[n]->getImage());
            str.sprintf("%d", consume_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 12:
            consume_data[n] = (ConsumeObject *)*it;
            if (consume_data[n]->getImage().isNull())
                res_pack->getResPixmap(consume_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, consume_data[n]->getImage());
            str.sprintf("%d", consume_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 13:
            consume_data[n] = (ConsumeObject *)*it;
            if (consume_data[n]->getImage().isNull())
                res_pack->getResPixmap(consume_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, consume_data[n]->getImage());
            str.sprintf("%d", consume_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 20:
            decorate_data[n] = (DecorateObject *)*it;
            if (decorate_data[n]->getImage().isNull())
                res_pack->getResPixmap(decorate_data[n]->getID());
            if (decorate_data[n]->getPicture().isNull()) {
                res_pack->getFurniturePixmap(decorate_data[n]->getID());
                decorate_data[n]->set_put_Length();
                decorate_data[n]->set_put_Width();
            }
            p.drawPixmap(col * 41 + 173, row * 41 + 55, decorate_data[n]->getImage());
            str.sprintf("%d", decorate_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 21:
            decorate_data[n] = (DecorateObject *)*it;
            if (decorate_data[n]->getImage().isNull())
                res_pack->getResPixmap(decorate_data[n]->getID());
            if (decorate_data[n]->getPicture().isNull()) {
                res_pack->getFurniturePixmap(decorate_data[n]->getID());
                decorate_data[n]->set_put_Length();
                decorate_data[n]->set_put_Width();
            }
            p.drawPixmap(col * 41 + 173, row * 41 + 55, decorate_data[n]->getImage());
            str.sprintf("%d", decorate_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 22:
            decorate_data[n] = (DecorateObject *)*it;
            if (decorate_data[n]->getImage().isNull())
                res_pack->getResPixmap(decorate_data[n]->getID());
            if (decorate_data[n]->getPicture().isNull()) {
                res_pack->getFurniturePixmap(decorate_data[n]->getID());
                decorate_data[n]->set_put_Length();
                decorate_data[n]->set_put_Width();
            }
            p.drawPixmap(col * 41 + 173, row * 41 + 55, decorate_data[n]->getImage());
            str.sprintf("%d", decorate_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 23:
            primp_data[n] = (PetPrimp *)*it;
            if (primp_data[n]->getImage().isNull())
                res_pack->getResPixmap(primp_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, primp_data[n]->getImage());
            str.sprintf("%d", primp_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 24:
            decorate_data[n] = (DecorateObject *)*it;
            if (decorate_data[n]->getImage().isNull())
                res_pack->getResPixmap(decorate_data[n]->getID());
            if (decorate_data[n]->getPicture().isNull()) {
                res_pack->getFurniturePixmap(decorate_data[n]->getID());
                decorate_data[n]->set_put_Length();
                decorate_data[n]->set_put_Width();
            }
            p.drawPixmap(col * 41 + 173, row * 41 + 55, decorate_data[n]->getImage());
            str.sprintf("%d", decorate_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 30:
            equip_data[n] = (EquipmentObject *)*it;
            if (equip_data[n]->getImage().isNull())
                res_pack->getResPixmap(equip_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, equip_data[n]->getImage());
            str.sprintf("%d", equip_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 31:
            equip_data[n] = (EquipmentObject *)*it;
            if (equip_data[n]->getImage().isNull())
                res_pack->getResPixmap(equip_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, equip_data[n]->getImage());
            str.sprintf("%d", equip_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 32:
            equip_data[n] = (EquipmentObject *)*it;
            /* Vendor quirk: case 32 skips the null-picture reload of the other cases;
               the reloads discard the getResPixmap()/getFurniturePixmap() result. */
            p.drawPixmap(col * 41 + 173, row * 41 + 55, equip_data[n]->getImage());
            str.sprintf("%d", equip_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 33:
            equip_data[n] = (EquipmentObject *)*it;
            if (equip_data[n]->getImage().isNull())
                res_pack->getResPixmap(equip_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, equip_data[n]->getImage());
            str.sprintf("%d", equip_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        case 40:
            miss_data[n] = (MissionRes *)*it;
            if (miss_data[n]->getImage().isNull())
                res_pack->getResPixmap(miss_data[n]->getID());
            p.drawPixmap(col * 41 + 173, row * 41 + 55, miss_data[n]->getImage());
            str.sprintf("%d", miss_data[n]->getNum());
            p.drawText(col * 42 + 192, row * 42 + 78, 20, 20, 2, str);
            break;
        default:
            cout << endl << " **backpack** Error: 10~50 :" << res_class << " error" << endl;
            break;
        }
        col++;
        n++;
    }
}

void Back_DepositArea::depo_resUse()
{
    QTextCodec *codec = qApp->defaultCodec();
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    QColor color(0xff, 0xff, 0x80);
    QString str("");
    int primp_ok = 0;
    int equip_ok = 0;
    int consume_ok = 1;
    int moved = 0;
    int state = 3;
    int deco_type = 0;
    int consume_type = 0;
    if (res_class >= 10 && res_class <= 13) {
        ress_id = consume_data[depo_cell - 1]->getID();
        if (ress_id != 0) {
            if (box_error.isNull()) {
                if (box_error.load("/mnt/Data/pe/icons/backpack/box_error.png")) {
                } else {
                    cout << endl << " **backpack** Box_error.png load error ! " << endl;
                }
                box_error_save = box_error;
            }
            box_error = box_error_save;
            QPainter p(&box_error);
            p.setPen(color);
            consume_type = ress_id & 0xff0000;
            if (consume_type != 0xd0000) {
                switch (consume_data[depo_cell - 1]->getAddwhat()) {
                case 1:
                    pet->money_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("金币 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 2:
                    pet->experience_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("经验 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 3:
                    pet->temper_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("心情 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 4:
                    pet->cleanness_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("清洁 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 5:
                    pet->energy_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("体力 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 6:
                    if (pet->hunger <= pet->hunger_max) {
                        consume_ok = 1;
                        pet->hunger_add(consume_data[depo_cell - 1]->getEfficacy());
                        str.sprintf("饥饿 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    } else {
                        consume_ok = 0;
                    }
                    if (pet->hunger < pet->hunger_max) {
                        p.drawText(0x4e, 0x6c, 0xa0, 0x31, 0x40c, codec->toUnicode(str));
                        depo_food_show();
                    } else if (consume_ok != 0 && pet->hunger >= pet->hunger_max) {
                        depo_food_full();
                    } else if (consume_ok == 0 && pet->hunger > pet->hunger_max) {
                        depo_food_veryfull();
                    }
                    break;
                case 7:
                    pet->friendly_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("亲密 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 8:
                    pet->intelligence_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("智力 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 9:
                    pet->charm_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("魅力 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                case 10:
                    pet->force_add(consume_data[depo_cell - 1]->getEfficacy());
                    str.sprintf("武力 +%d", consume_data[depo_cell - 1]->getEfficacy());
                    break;
                default:
                    cout << endl << " **backpack** Error: 0~8 :" << endl;
                    break;
                }
                if (consume_data[depo_cell - 1]->getAddwhat() != 6) {
                    p.drawText(0x4e, 0x6c, 0xa0, 0x31, 0x40c, codec->toUnicode(str));
                    depo_food_show();
                }
            } else if (room == 0) {
                if (ress_id == 0x10d0001) {
                    cout << "回家符使用" << endl;
                    consume_ok = 1;
                }
            } else {
                cout << "宠物已经在家中" << endl;
                consume_ok = 0;
                str.sprintf("宠物已经在家中！");
                p.drawText(0x4e, 0x6c, 0xa0, 0x31, 0x40c, codec->toUnicode(str));
                go_home_error();
            }
        }
    } else if (res_class >= 20 && res_class <= 24 && res_class != 23) {
        ress_id = decorate_data[depo_cell - 1]->getID();
        if (room != 0 && ress_id != 0) {
            DecorateObject *obj = new DecorateObject;
            new_deco = obj_dataCopy(obj, decorate_data[depo_cell - 1]);
            if (deco == 0) {
                moved = decorate_data[depo_cell - 1]->getMoved();
                if (moved != 0) {
                    emit ress_add_decorat(this, new_deco);
                    cout << endl << " **backpack** 摆放的宽: " << new_deco->get_putLength() << endl;
                    cout << endl << " **backpack** 摆放的高: " << new_deco->get_putWidth() << endl;
                } else {
                    deco_type = ress_id & 0xff0000;
                    if (deco_type != 0 && deco_type != 0x10000) {
                        cout << endl << " **backpack** 此物品不可使用: " << endl;
                    } else if (deco_type == 0 || deco_type == 0x10000) {
                        emit ress_add_decorat(this, new_deco);
                        cout << endl << " **backpack** D摆放的宽: " << new_deco->get_putLength() << endl;
                        cout << endl << " **backpack** D摆放的高: " << new_deco->get_putWidth() << endl;
                    }
                }
            } else if (deco != 0) {
                room->decoration_replace(this, new_deco);
            }
        }
    } else if (res_class == 23) {
        ress_id = primp_data[depo_cell - 1]->getID();
        if (ress_id != 0) {
            /* Vendor quirk: the else branch tests the grade again. */
            if (primp_data[depo_cell - 1]->getGrade() <= pet->grade) {
                if (primp_data[depo_cell - 1]->getPosition() == 1) {
                    if (res_pack->get_head_cosmetic_id() == 0) {
                        res_pack->set_head_cosmetic_id(ress_id);
                        res_pack->set_head_cosmetic_pixm(primp_data[depo_cell - 1]->getImage());
                        primp_ok = 1;
                    } else {
                        depo_ress_add(res_pack->get_head_cosmetic_id());
                        res_pack->set_head_cosmetic_id(ress_id);
                        res_pack->set_head_cosmetic_pixm(primp_data[depo_cell - 1]->getImage());
                        primp_ok = 1;
                    }
                } else {
                    if (primp_data[depo_cell - 1]->getPosition() == 2) {
                        if (res_pack->get_back_cosmetic_id() == 0) {
                            res_pack->set_back_cosmetic_id(ress_id);
                            res_pack->set_back_cosmetic_pixm(primp_data[depo_cell - 1]->getImage());
                            primp_ok = 1;
                        } else {
                            depo_ress_add(res_pack->get_back_cosmetic_id());
                            res_pack->set_back_cosmetic_id(ress_id);
                            res_pack->set_back_cosmetic_pixm(primp_data[depo_cell - 1]->getImage());
                            primp_ok = 1;
                        }
                    }
                }
                    emit arms_show();
                    state = 1;
            } else if (primp_data[depo_cell - 1]->getGrade() > pet->grade) {
                state = 0;
            }
        }
    } else if (res_class >= 30 && res_class <= 33) {
        ress_id = equip_data[depo_cell - 1]->getID();
        if (ress_id != 0) {
            if (equip_data[depo_cell - 1]->getGrade() <= pet->grade) {
                if (equip_data[depo_cell - 1]->getClass() == 7) {
                    if (res_pack->get_weapon_id() == 0) {
                        res_pack->set_weapon_id(ress_id);
                        res_pack->set_weapon_pixm(equip_data[depo_cell - 1]->getImage());
                        equip_ok = 1;
                    } else {
                        depo_ress_reduce(res_pack->get_weapon_id());
                        depo_ress_add(res_pack->get_weapon_id());
                        res_pack->set_weapon_id(ress_id);
                        res_pack->set_weapon_pixm(equip_data[depo_cell - 1]->getImage());
                        equip_ok = 1;
                    }
                } else {
                    if (equip_data[depo_cell - 1]->getClass() == 9) {
                        if (res_pack->get_protect_tool_id() == 0) {
                            res_pack->set_protect_tool_id(ress_id);
                            res_pack->set_protect_tool_pixm(equip_data[depo_cell - 1]->getImage());
                            equip_ok = 1;
                        } else {
                            depo_ress_reduce(res_pack->get_protect_tool_id());
                            depo_ress_add(res_pack->get_protect_tool_id());
                            res_pack->set_protect_tool_id(ress_id);
                            res_pack->set_protect_tool_pixm(equip_data[depo_cell - 1]->getImage());
                            equip_ok = 1;
                        }
                    } else {
                        if (equip_data[depo_cell - 1]->getClass() == 8) {
                            if (res_pack->get_magic_tool_id() == 0) {
                                res_pack->set_magic_tool_id(ress_id);
                                res_pack->set_magic_tool_pixm(equip_data[depo_cell - 1]->getImage());
                                equip_ok = 1;
                            } else {
                                depo_ress_reduce(res_pack->get_magic_tool_id());
                                depo_ress_add(res_pack->get_magic_tool_id());
                                res_pack->set_magic_tool_id(ress_id);
                                res_pack->set_magic_tool_pixm(equip_data[depo_cell - 1]->getImage());
                                equip_ok = 1;
                            }
                        }
                    }
                }
                if (equip_data[depo_cell - 1]->getCharm() > 0)
                    pet->charm_add(equip_data[depo_cell - 1]->getCharm());
                if (equip_data[depo_cell - 1]->getStrong() > 0)
                    pet->force_add(equip_data[depo_cell - 1]->getStrong());
                if (equip_data[depo_cell - 1]->getBrains() > 0)
                    pet->intelligence_add(equip_data[depo_cell - 1]->getBrains());
                if (equip_data[depo_cell - 1]->getBloodMax() > 0)
                    pet->energy_add(equip_data[depo_cell - 1]->getBloodMax());
                if (equip_data[depo_cell - 1]->getDear() > 0)
                    pet->friendly_add(equip_data[depo_cell - 1]->getDear());
                    emit arms_show();
                    state = 1;
            } else if (equip_data[depo_cell - 1]->getGrade() > pet->grade) {
                state = 0;
            }
        }
    } else if (res_class == 40) {
        ress_id = miss_data[depo_cell - 1]->getID();
    }
    if (res_class >= 20 && res_class <= 24 && res_class != 23) {
        if (room != 0) {
            if (ress_id == 0)
                cout << endl << " **backpack** Ress is null !" << endl;
        } else {
            cout << endl << " **backpack** Pet not at home !" << endl;
        }
    } else {
        if ((res_class == 23 || (res_class >= 30 && res_class <= 33)) && state == 0) {
            if (error_pix.isNull()) {
                if (error_pix.load("/mnt/Data/pe/icons/backpack/bye_error.png")) {
                } else {
                    cout << endl << " **backpack** bye_error.png load error ! " << endl;
                }
            }
            QPainter p(&error_pix);
            depo_error_show();
        }
        if (ress_id != 0) {
            if (res_class >= 10 && res_class <= 13) {
                if (consume_ok) {
                    if (reSave->ress_lessen(ress_id)) {
                        if (ress_id == 0x10d0001)
                            emit depo_gohome();
                    }
                }
            } else if (res_class >= 20 && res_class <= 24 && res_class != 23) {
                /* Vendor quirk: unreachable (decorations were handled above). */
                reSave->ress_lessen(ress_id);
            } else if (res_class == 23) {
                if (primp_ok == 1)
                    reSave->ress_lessen(ress_id);
            } else if (res_class >= 30 && res_class <= 33) {
                if (equip_ok == 1)
                    reSave->ress_lessen(ress_id);
            } else if (res_class == 40) {
                reSave->ress_lessen(ress_id);
            }
        } else {
            cout << endl << " **backpack** Ress is null ! === " << endl;
        }
    }
    emit list_useShow(res_class);
}

void Back_DepositArea::list_depoShow(int n)
{
    res_class = n;
    switch (res_class) {
    case 10:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getConsumeSave();
        to_depoList();
        break;
    case 11:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getConsumeSave();
        depo_list = depoFiltrate_list(res_class, depo_list);
        to_depoList();
        break;
    case 12:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getConsumeSave();
        depo_list = depoFiltrate_list(res_class, depo_list);
        to_depoList();
        break;
    case 13:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getConsumeSave();
        depo_list = depoFiltrate_list(res_class, depo_list);
        to_depoList();
        break;
    case 20:
        page_list->clear();
        if (deco != 0) {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoDecorate_list(deco, depo_list);
        } else {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
        }
        to_depoList();
        break;
    case 21:
        page_list->clear();
        if (deco != 0) {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoDecorate_list(deco, depo_list);
        } else {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoFiltrate_list(res_class, depo_list);
        }
        to_depoList();
        break;
    case 22:
        page_list->clear();
        if (deco != 0) {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoDecorate_list(deco, depo_list);
        } else {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoFiltrate_list(res_class, depo_list);
        }
        to_depoList();
        break;
    case 23:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getPrimpSave();
        to_depoList();
        break;
    case 24:
        page_list->clear();
        if (deco != 0) {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoDecorate_list(deco, depo_list);
        } else {
            depo_list = (std::list<void *> *)reSave->getDecorateSave();
            depo_list = depoFiltrate_list(res_class, depo_list);
        }
        to_depoList();
        break;
    case 30:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getEquipmentSave();
        to_depoList();
        break;
    case 31:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getEquipmentSave();
        depo_list = depoFiltrate_list(res_class, depo_list);
        to_depoList();
        break;
    case 32:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getEquipmentSave();
        depo_list = depoFiltrate_list(res_class, depo_list);
        to_depoList();
        break;
    case 33:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getEquipmentSave();
        depo_list = depoFiltrate_list(res_class, depo_list);
        to_depoList();
        break;
    case 40:
        page_list->clear();
        depo_list = (std::list<void *> *)reSave->getMissSave();
        to_depoList();
        break;
    default:
        cout << endl << " **backpack** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :" << res_class << " error" << endl;
        break;
    }
    Init_depo_list();
    update();
}

DecorateObject *Back_DepositArea::obj_dataCopy(DecorateObject *dst, DecorateObject *src)
{
    dst->setClass(src->getClass());
    dst->setID(src->getID());
    dst->setInShop(src->getInShop());
    dst->setCanTrade(src->getCanTrade());
    dst->setVerdict(src->getVerdict());
    dst->setNum(src->getNum());
    dst->setMoney(src->getMoney());
    dst->setGrade(src->getGrade());
    dst->setMax(src->getMax());
    dst->setImage_ID(src->getImage_ID());
    dst->setrName(src->getName());
    dst->setName();
    dst->setrDepict(src->getDepict());
    dst->setDepict();
    dst->setImage(src->getImage());
    dst->setWidth();
    dst->setHeight();
    dst->setCoordinate(src->get_x_Coordinate(), src->get_y_Coordinate());
    dst->setPosition(src->getPosition());
    dst->setCallback(src->getCallback());
    dst->setMoved(src->getMoved());
    dst->setPenetration(src->getPenetration());
    dst->setCleanness(src->getCleanness());
    dst->setBloodPerSec(src->getBloodPerSec());
    dst->setMoodPerSec(src->getMoodPerSec());
    dst->setFunction(src->getFunction());
    dst->setFunctionaddmood(src->getFunctionaddmood());
    dst->setFunctionadddear(src->getFunctionadddear());
    dst->setPicture_ID(src->getPicture_ID());
    dst->setRoom(src->getRoom());
    dst->setPicture(src->getPicture());
    dst->set_put_Length();
    dst->set_put_Width();
    return dst;
}

std::list<void *> *Back_DepositArea::depoDecorate_list(DecorateObject *d, std::list<void *> *list)
{
    /* Vendor style: some locals are declared and zeroed far from their use. */
    int cur_id = 0;
    int id = d->getID();
    int moved = d->getMoved();
    int position = d->getPosition();
    int cur_type = 0;
    int type = id & 0xff0000;
    std::list<void *>::iterator it;

    switch (type) {
    case 0x000000:
        res_class = 22;
        break;
    case 0x010000:
        res_class = 22;
        break;
    case 0x020000:
        res_class = 24;
        break;
    case 0x030000:
        res_class = 24;
        break;
    case 0x040000:
        res_class = 22;
        break;
    case 0x050000:
        res_class = 21;
        break;
    case 0x060000:
        res_class = 22;
        break;
    case 0x0F0000:
        res_class = 24;
        break;
    default:
        cout << endl << " **backpack** ID Error: 0x00000000 ~ 0x000F0000 :" << endl;
        break;
    }
    filter_list->clear();
    for (it = list->begin(); it != list->end(); it++) {
        if (((DecorateObject *)*it)->getMoved() == moved) {
            if (moved == 0) {
                cur_id = ((DecorateObject *)*it)->getID();
                cur_type = cur_id & 0xff0000;
                if (cur_type == type)
                    filter_list->push_back(*it);
            } else {
                if (((DecorateObject *)*it)->getPosition() == position)
                    filter_list->push_back(*it);
            }
        }
    }
    return filter_list;
}

/* Not identical (one branch target): in the vendor the false edge of the last
 * "if (found == 1)" goes to the "b" that ends the outer then-block; ours goes
 * straight to the epilogue (the RTL jump pass forwards the edge). Same kind
 * of difference as BasketGameWindow::mouseReleaseEvent. No plain C++ form
 * tried (return, empty else, goto/label, do/while(0), while/break, extra
 * block, int return type, -g) keeps the jump. */
void Back_DepositArea::clack_depo_down()
{
    int added = 0;
    int count = 0;
    int pos = 0;
    int found_pos = 0;
    int found = 0;
    std::list<void *>::iterator it;

    if (depo_cell == 9) {
        for (it = page_list->begin(); it != page_list->end(); it++)
            count++;
        if (depo_row[2] != 0 && depo_row[2] < depo_rows) {
            depo_cell = 7;
            page_list->clear();
        }
        for (it = depo_list->begin(); it != depo_list->end(); it++) {
            if (count < 9)
                break;
            if (count == 9 && depo_row[2] >= depo_rows)
                break;
            if (found == 1 && added < 9 && depo_row[2] != 0 && depo_row[2] < depo_rows && pos - found_pos >= 3) {
                page_list->push_back(*it);
                added++;
            } else if (added >= 9) {
                break;
            }
            switch (res_class) {
            case 10:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 11:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 12:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 13:
                if (((ResBase *)*it)->getID() == consume_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 20:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 21:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 22:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 23:
                if (((ResBase *)*it)->getID() == primp_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 24:
                if (((ResBase *)*it)->getID() == decorate_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 30:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 31:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 32:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 33:
                if (((ResBase *)*it)->getID() == equip_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            case 40:
                if (((ResBase *)*it)->getID() == miss_data[0]->getID()) {
                    found = 1;
                    found_pos = pos;
                }
                break;
            default:
                cout << endl << " **backpack** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :" << res_class << " error" << endl;
                break;
            }
            pos++;
        }
        if (found == 1) {
            depo_row[0]++;
            depo_row[1]++;
            depo_row[2]++;
        }
    } else if (depo_cell < 9) {
        depo_cell++;
    }
}

void Back_DepositArea::ress_use_error(int ok, int keep, DecorateObject *floor)
{
    if (ok != 0) {
        ress_id = new_deco->getID();
        if (keep == 0) {
            if (res_pack->get_delete_decorate(deco) == 0) {
                if (reSave->ress_add(deco->getID(), 1, 0) == 1) {
                } else {
                    cout << endl << " **backpack** Exchange error(2) !" << endl;
                }
            } else {
                cout << endl << " **backpack** Exchange error(1) !" << endl;
            }
            deco = new_deco;
        }
        if (floor != 0) {
            if (res_pack->get_delete_decorate(floor) == 0) {
            } else {
                cout << endl << " **backpack** Delete floor error !" << endl;
            }
        }
        new_deco->setVerdict(1);
        if (res_pack->get_add_decorate(new_deco) == 0) {
        } else {
            cout << endl << " **backpack** Add ress error!" << endl;
        }
        if (reSave->ress_lessen(ress_id) != 0) {
        } else {
            cout << endl << " **backpack** ress lessen error  ressID: " << ress_id << endl;
        }
    }
}

void Back_DepositArea::depo_ress_reduce(int id)
{
    int kind;
    int type = id & 0xff0000;

    switch (type) {
    case 0x000000:
        kind = 1;
        break;
    case 0x010000:
        kind = 1;
        break;
    case 0x020000:
        kind = 1;
        break;
    case 0x030000:
        kind = 1;
        break;
    case 0x040000:
        kind = 1;
        break;
    case 0x050000:
        kind = 1;
        break;
    case 0x060000:
        kind = 1;
        break;
    case 0x070000:
        kind = 3;
        break;
    case 0x080000:
        kind = 2;
        break;
    case 0x090000:
        kind = 2;
        break;
    case 0x0A0000:
        kind = 2;
        break;
    case 0x0B0000:
        kind = 0;
        break;
    case 0x0C0000:
        kind = 0;
        break;
    case 0x0D0000:
        kind = 0;
        break;
    case 0x0E0000:
        kind = 4;
        break;
    case 0x0F0000:
        kind = 1;
        break;
    default:
        cout << endl << " **backpack** ID Error: 0x00000000 ~ 0x000F0000 :" << endl;
        break;
    }
    if (kind == 2) {
        if (id != 0) {
            EquipmentObject *eq = res_pack->get_equipment_object(id);
            if (eq->getCharm() > 0)
                pet->charm_add(-eq->getCharm());
            if (eq->getStrong() > 0)
                pet->force_add(-eq->getStrong());
            if (eq->getBrains() > 0)
                pet->intelligence_add(-eq->getBrains());
            if (eq->getBloodMax() > 0)
                pet->energy_add(-eq->getBloodMax());
            if (eq->getDear() > 0)
                pet->friendly_add(-eq->getDear());
            emit arms_show();
        }
    } else if (kind == 3 && id != 0) {
        PetPrimp *pp = res_pack->get_primp_object(id);
        /* Vendor quirk: the cosmetic branch only queries the position. */
        if (pp->getPosition() == 1) {
        } else if (pp->getPosition() == 2) {
        }
        emit arms_show();
    }
}

void Back_DepositArea::depo_ress_use()
{
    QTextCodec *codec = qApp->defaultCodec();
    QPixmap pix1;
    QPixmap pix2;
    QPixmap pix3;
    QColor color(0xe1, 0xe1, 0x80);
    int moved = 0;
    int type = 0;
    cout << endl << " **backpack** ressClass: " << res_class << endl;
    if (res_class >= 10 && res_class <= 13) {
        ress_id = consume_data[depo_cell - 1]->getID();
        if (ress_id != 0)
            use_box_show();
    } else if (res_class >= 20 && res_class <= 24 && res_class != 23) {
        ress_id = decorate_data[depo_cell - 1]->getID();
        moved = decorate_data[depo_cell - 1]->getMoved();
        if (room != 0) {
            if (ress_id != 0) {
                if (deco != 0) {
                    decorate_box_show();
                } else if (moved != 0) {
                    decorate_box_show();
                } else {
                    type = ress_id & 0xff0000;
                    if (type != 0 && type != 0x10000) {
                        cout << endl << " **backpack** Ress not use ! " << endl;
                        if (box_error.isNull()) {
                            if (box_error.load("/mnt/Data/pe/icons/backpack/box_error.png")) {
                            } else {
                                cout << endl << " **backpack** Box_error.png load error ! " << endl;
                            }
                            box_error_save = box_error;
                        }
                        box_error = box_error_save;
                        QPainter p(&box_error);
                        p.setPen(color);
                        p.drawText(0x4e, 0x6c, 0xa0, 0x31, 0x409, codec->toUnicode("该物品只能在替换模式下使用！"));
                        backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_error, pix1, 0, 0, pix2, 0, 0, pix3,
                            0xe5, 0x4f, 0x14, 0x14,
                            "/mnt/Data/pe/icons/backpack/button/close_up.png",
                            "/mnt/Data/pe/icons/backpack/button/close_down.png",
                            0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
                        box->show();
                    } else if (type == 0 || type == 0x10000) {
                        /* Vendor quirk: redundant second test. */
                        decorate_box_show();
                    }
                }
            }
        } else if (ress_id != 0) {
            if (box_error.isNull()) {
                if (box_error.load("/mnt/Data/pe/icons/backpack/box_error.png")) {
                } else {
                    cout << endl << " **backpack** Box_error.png load error ! " << endl;
                }
                box_error_save = box_error;
            }
            box_error = box_error_save;
            QPainter p(&box_error);
            p.setPen(color);
            p.drawText(0x4e, 0x6c, 0xa0, 0x31, 0x40c, codec->toUnicode("请回到家中装饰！"));
            backMessageBox *box = new backMessageBox(false, 0, 0, 0x140, 0xf0, box_error, pix1, 0, 0, pix2, 0, 0, pix3,
                0xe5, 0x4f, 0x14, 0x14,
                "/mnt/Data/pe/icons/backpack/button/close_up.png",
                "/mnt/Data/pe/icons/backpack/button/close_down.png",
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
            box->show();
        }
    } else if (res_class == 23) {
        ress_id = primp_data[depo_cell - 1]->getID();
        if (ress_id != 0)
            use_box_show();
    } else if (res_class >= 30 && res_class <= 33) {
        ress_id = equip_data[depo_cell - 1]->getID();
        if (ress_id != 0)
            use_box_show();
    } else if (res_class == 40) {
        ress_id = miss_data[depo_cell - 1]->getID();
        if (ress_id != 0)
            use_box_show();
    }
}

void Back_DepositArea::use_box_show()
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor color(0xff, 0xff, 0);
    QString str("");
    int line = 0;
    QPixmap pet_pix;
    QPixmap ress_pix;
    QPixmap walk_pix;
    char path[260];
    strcpy(path, "/mnt/Data/pe/icons");
    strcat(path, "/walk_animation/");
    strcat(path, pet->walk_pic[0][0]);
    if (pix_248.isNull()) {
        if (pix_248.load("/mnt/Data/pe/icons/backpack/ress_use.png")) {
        } else {
            cout << endl << " **backpack** ress_use.png load error ! " << endl;
        }
        pix_258 = pix_248;
    }
    if (walk_pix.load(path)) {
    } else {
        cout << endl << " **backpack** pet pixmap load error ! " << endl;
    }
    pix_248 = pix_258;
    QPainter p(&pix_248);
    p.setFont(QFont("noah", 12, 75, false));
    if (res_class > 9 && res_class < 14) {
        ress_pix = consume_data[depo_cell - 1]->getImage();
        p.setPen(color);
        p.drawText(0xd8, 0x2d, 0x50, 0x14, 0x409, consume_data[depo_cell - 1]->getName());
        if (consume_data[depo_cell - 1]->getEfficacy() != 0) {
            switch (consume_data[depo_cell - 1]->getAddwhat()) {
            case 1:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("金币:"));
                str.sprintf("%d", pet->money);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("金币:"));
                break;
            case 2:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("经验:"));
                str.sprintf("%d", pet->experience);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("经验:"));
                break;
            case 3:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("心情:"));
                str.sprintf("%d", pet->temper);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("心情:"));
                break;
            case 4:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("清洁:"));
                str.sprintf("%d", pet->cleanness);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("清洁:"));
                break;
            case 5:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("体力:"));
                str.sprintf("%d", pet->energy);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("体力:"));
                break;
            case 6:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("饥饿:"));
                str.sprintf("%d", pet->hunger);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("饥饿:"));
                break;
            case 7:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("亲密:"));
                str.sprintf("%d", pet->friendly);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("亲密:"));
                break;
            case 8:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("智力:"));
                str.sprintf("%d", pet->intelligence);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("智力:"));
                break;
            case 9:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("魅力:"));
                str.sprintf("%d", pet->charm);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("魅力:"));
                break;
            case 10:
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("武力:"));
                str.sprintf("%d", pet->force);
                p.drawText(0x4c, line + 0x54, 0x50, 0x14, 0x409, str);
                str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("武力:"));
                break;
            default:
                cout << endl << " **backpack** Error: 0~8 :" << endl;
                break;
            }
            str.sprintf("+%d", consume_data[depo_cell - 1]->getEfficacy());
            p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
            line += 0x14;
        }
        /* Vendor quirk: the first three texts of this row sit 2 px lower (+0x56). */
        if (consume_data[depo_cell - 1]->getMoods() != 0) {
            p.drawText(0x25, line + 0x56, 0x28, 0x14, 0x409, codec->toUnicode("心情:"));
            str.sprintf("%d", pet->temper);
            p.drawText(0x4c, line + 0x56, 0x1e, 0x14, 0x409, str);
            str.sprintf("+%d", consume_data[depo_cell - 1]->getMoods());
            p.drawText(0x68, line + 0x56, 0x1e, 0x14, 0x409, str);
            p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("心情:"));
            str.sprintf("+%d", consume_data[depo_cell - 1]->getMoods());
            p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
            line += 0x14;
        }
        /* Vendor quirk: the first two texts of this row sit 4 px lower (+0x58). */
        if (consume_data[depo_cell - 1]->getGrade() != 0) {
            p.drawText(0x25, line + 0x58, 0x28, 0x14, 0x409, codec->toUnicode("等级:"));
            str.sprintf("%d", pet->grade);
            p.drawText(0x4c, line + 0x58, 0x1e, 0x14, 0x409, str);
            p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("等级:"));
            str.sprintf("%d", consume_data[depo_cell - 1]->getGrade());
            p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
        }
    } else if (res_class == 0x17) {
        ress_pix = primp_data[depo_cell - 1]->getImage();
        p.setPen(color);
        p.drawText(0xd8, 0x2d, 0x50, 0x14, 0x409, primp_data[depo_cell - 1]->getName());
        if (primp_data[depo_cell - 1]->getGrade() != 0) {
            p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("等级:"));
            str.sprintf("%d", pet->grade);
            p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
            p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("等级:"));
            str.sprintf("%d", primp_data[depo_cell - 1]->getGrade());
            p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
        }
    } else if (res_class >= 0x1e && res_class <= 0x21) {
        int worn_id = 0;
        int now = 0;
        int old = 0;
        switch (equip_data[depo_cell - 1]->getClass()) {
        case 7:
            worn_id = res_pack->get_weapon_id();
            break;
        case 9:
            worn_id = res_pack->get_protect_tool_id();
            break;
        case 8:
            worn_id = res_pack->get_magic_tool_id();
            break;
        default:
            cout << endl << " **backpack** Error: 0~8 :" << endl;
            break;
        }
        EquipmentObject *worn = 0;
        if (worn_id != 0)
            worn = res_pack->get_equipment_object(worn_id);
        else
            cout << endl << " **backpack** Not equipment !" << endl;
        ress_pix = equip_data[depo_cell - 1]->getImage();
        p.setPen(color);
        p.drawText(0xd8, 0x2d, 0x50, 0x14, 0x409, equip_data[depo_cell - 1]->getName());
        if (worn != 0) {
            if (equip_data[depo_cell - 1]->getStrong() != 0 || worn->getStrong() != 0) {
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("武力:"));
                str.sprintf("%d", pet->force);
                p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
                if (worn->getStrong() > equip_data[depo_cell - 1]->getStrong()) {
                    now = equip_data[depo_cell - 1]->getStrong();
                    old = worn->getStrong();
                    old = old - now;
                    str.sprintf("-%d", old);
                    p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                } else if (worn->getStrong() <= equip_data[depo_cell - 1]->getStrong()) {
                    now = equip_data[depo_cell - 1]->getStrong();
                    old = worn->getStrong();
                    now = now - old;
                    str.sprintf("+%d", now);
                    p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                }
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("武力:"));
                str.sprintf("+%d", equip_data[depo_cell - 1]->getStrong());
                p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
                line += 0x14;
            }
            if (equip_data[depo_cell - 1]->getBrains() != 0 || worn->getBrains() != 0) {
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("智力:"));
                str.sprintf("%d", pet->intelligence);
                p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
                if (worn->getBrains() > equip_data[depo_cell - 1]->getBrains()) {
                    now = equip_data[depo_cell - 1]->getBrains();
                    old = worn->getBrains();
                    old = old - now;
                    str.sprintf("-%d", old);
                    p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                } else if (worn->getBrains() <= equip_data[depo_cell - 1]->getBrains()) {
                    now = equip_data[depo_cell - 1]->getBrains();
                    old = worn->getBrains();
                    now = now - old;
                    str.sprintf("+%d", now);
                    p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                }
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("智力:"));
                str.sprintf("+%d", equip_data[depo_cell - 1]->getBrains());
                p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
                line += 0x14;
            }
            if (equip_data[depo_cell - 1]->getCharm() != 0 || worn->getCharm() != 0) {
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("魅力:"));
                str.sprintf("%d", pet->charm);
                p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
                if (worn->getCharm() > equip_data[depo_cell - 1]->getCharm()) {
                    now = equip_data[depo_cell - 1]->getCharm();
                    old = worn->getCharm();
                    old = old - now;
                    str.sprintf("-%d", old);
                    p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                } else if (worn->getCharm() <= equip_data[depo_cell - 1]->getCharm()) {
                    now = equip_data[depo_cell - 1]->getCharm();
                    old = worn->getCharm();
                    now = now - old;
                    str.sprintf("+%d", now);
                    p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                }
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("魅力:"));
                str.sprintf("+%d", equip_data[depo_cell - 1]->getCharm());
                p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
                line += 0x14;
            }
        } else {
            if (equip_data[depo_cell - 1]->getStrong() != 0) {
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("武力:"));
                str.sprintf("%d", pet->force);
                p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
                str.sprintf("+%d", equip_data[depo_cell - 1]->getStrong());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("武力:"));
                str.sprintf("+%d", equip_data[depo_cell - 1]->getStrong());
                p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
                line += 0x14;
            }
            if (equip_data[depo_cell - 1]->getBrains() != 0) {
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("智力:"));
                str.sprintf("%d", pet->intelligence);
                p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
                str.sprintf("+%d", equip_data[depo_cell - 1]->getBrains());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("智力:"));
                str.sprintf("+%d", equip_data[depo_cell - 1]->getBrains());
                p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
                line += 0x14;
            }
            if (equip_data[depo_cell - 1]->getCharm() != 0) {
                p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("魅力:"));
                str.sprintf("%d", pet->charm);
                p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
                str.sprintf("+%d", equip_data[depo_cell - 1]->getCharm());
                p.drawText(0x68, line + 0x54, 0x1e, 0x14, 0x409, str);
                p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("魅力:"));
                str.sprintf("+%d", equip_data[depo_cell - 1]->getCharm());
                p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
                line += 0x14;
            }
        }
        if (equip_data[depo_cell - 1]->getGrade() != 0) {
            p.drawText(0x25, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("等级:"));
            str.sprintf("%d", pet->grade);
            p.drawText(0x4c, line + 0x54, 0x1e, 0x14, 0x409, str);
            p.drawText(0xa7, line + 0x54, 0x28, 0x14, 0x409, codec->toUnicode("等级:"));
            str.sprintf("%d", equip_data[depo_cell - 1]->getGrade());
            p.drawText(0xcc, line + 0x54, 0x1e, 0x14, 0x409, str);
        }
    } else if (res_class == 0x28) {
        ress_pix = consume_data[depo_cell - 1]->getImage();
        p.setPen(color);
        p.drawText(0xd8, 0x2d, 0x50, 0x14, 0x409, consume_data[depo_cell - 1]->getName());
    }
    QWidget *win = qApp->activeWindow();
    box_pix = QPixmap::grabWindow(win->winId(), 0, 0, 0x140, 0xf0);
    bitBlt(box_buffer, 0, 0, &box_pix, 0, 0, box_pix.size().width(), box_pix.size().height());
    QPainter p2(&box_pix);
    p2.drawPixmap(0, 0, pix_248);
    backMessageBox *box = new backMessageBox(true, 0, 0, 0x140, 0xf0, box_pix, pet_pix, 0xa6, 0x1e,
        ress_pix, 0x39, 0x1e, walk_pix,
        0xd3, 0xca, 0x2a, 0x14,
        "/mnt/Data/pe/icons/backpack/button/use_yes_up.png",
        "/mnt/Data/pe/icons/backpack/button/use_yes_down.png",
        0xfe, 0xca, 0x2a, 0x14,
        "/mnt/Data/pe/icons/backpack/button/use_no_up.png",
        "/mnt/Data/pe/icons/backpack/button/use_no_down.png",
        0, 0, 0, 0, 0, 0, true);
    box->show();
    connect(box, SIGNAL(button_0_clicked()), this, SLOT(depo_resUse()));
}

void Back_DepositArea::decorate_box_show()
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor color(0xff, 0xff, 0);
    QString str("");
    int unused = 0;                 /* never used */
    QWidget *win;
    QPixmap pet_pix;
    QPixmap ress_pix;
    QPixmap room_pix;
    if (backdrop_zx.isNull()) {
        if (backdrop_zx.load("/mnt/Data/pe/icons/backpack/backdrop_zx.png")) {
        } else {
            cout << endl << " **backpack** backdrop_zx.png load error ! " << endl;
        }
        backdrop_zx_save = backdrop_zx;
    }
    backdrop_zx = backdrop_zx_save;
    QPainter p(&backdrop_zx);
    ress_pix = decorate_data[depo_cell - 1]->getImage();
    p.setFont(QFont("noah", 12, 75, false));
    p.setPen(color);
    p.drawText(0xd8, 0x2d, 0x50, 0x14, 0x409, decorate_data[depo_cell - 1]->getName());
    if (room != 0) {
        if (deco != 0)
            pet_pix = room->get_screenshot(0x78, 0xa1, decorate_data[depo_cell - 1], deco);
        else
            pet_pix = room->get_screenshot(0x78, 0xa1, decorate_data[depo_cell - 1], 0);
    }
    win = qApp->activeWindow();
    box_pix = QPixmap::grabWindow(win->winId(), 0, 0, 0x140, 0xf0);
    bitBlt(box_buffer, 0, 0, &box_pix, 0, 0, box_pix.size().width(), box_pix.size().height());
    QPainter p2(&box_pix);
    p2.drawPixmap(0, 0, backdrop_zx);
    backMessageBox *box = new backMessageBox(true, 0, 0, 0x140, 0xf0, box_pix, pet_pix, 0xa6, 0x1e,
        ress_pix, 0, 0, room_pix,
        0xd3, 0xca, 0x2a, 0x14,
        "/mnt/Data/pe/icons/backpack/button/use_yes_up.png",
        "/mnt/Data/pe/icons/backpack/button/use_yes_down.png",
        0xfe, 0xca, 0x2a, 0x14,
        "/mnt/Data/pe/icons/backpack/button/use_no_up.png",
        "/mnt/Data/pe/icons/backpack/button/use_no_down.png",
        0, 0, 0, 0, 0, 0, true);
    box->show();
    connect(box, SIGNAL(button_0_clicked()), this, SLOT(depo_resUse()));
}

void Back_Variety::mouseReleaseEvent(QMouseEvent *e)
{
    if (press_x >= 0x108 && press_x <= 0x11a && press_y >= 6 && press_y <= 0x18) {
        help_show("[宠物背包]");
        press_x = 0;
        press_y = 0;
    } else if (press_x > 0x11d && press_x < 0x131 && press_y > 5 && press_y < 0x19) {
        emit close_demo();
        shop_ress_class = depo_area->getResClass();
        press_x = 0;
        press_y = 0;
    }
    if (back_box_show == 0 && deco == NULL) {
        if (press_x >= 0xa7 && press_x <= 0xe3 && press_y >= 0xd2 && press_y <= 0xea) {
            shop_ress_class = depo_area->getResClass();
            T_pet_status *st = new T_pet_status(screen);
            st->show();
            press_x = 0;
            press_y = 0;
            close();
            /* Vendor quirk: the members are still used after delete this. */
            delete this;
#ifdef NOAH_HOST_PORT
            return;
#endif
        } else if (press_x > 0xef && press_x < 0x12d && press_y > 0xd1 && press_y < 0xeb) {
            shop_ress_class = depo_area->getResClass();
            T_pet_status_shape *sh = new T_pet_status_shape();
            sh->show();
            press_x = 0;
            press_y = 0;
        }
        if (press_x >= 10 && press_x <= 0x30 && press_y >= 8 && press_y <= 0x2e) {
            emit arms_show(res_pack->get_weapon_id());
            press_x = 0;
            press_y = 0;
        } else if (press_x >= 0x3a && press_x <= 0x60 && press_y >= 8 && press_y <= 0x2e) {
            emit arms_show(res_pack->get_protect_tool_id());
            press_x = 0;
            press_y = 0;
        } else if (press_x >= 0x6a && press_x <= 0x90 && press_y >= 8 && press_y <= 0x2e) {
            emit arms_show(res_pack->get_magic_tool_id());
            press_x = 0;
            press_y = 0;
        } else if (press_x >= 10 && press_x <= 0x30 && press_y >= 0xc0 && press_y <= 0xe6) {
            emit arms_show(res_pack->get_head_cosmetic_id());
            press_x = 0;
            press_y = 0;
        } else if (press_x > 0x69 && press_x < 0x91 && press_y > 0xbf && press_y < 0xe7) {
            emit arms_show(res_pack->get_back_cosmetic_id());
            press_x = 0;
            press_y = 0;
        }
    }
    close_down = 0;
    help_down = 0;
    fettle_down = 0;
    configuration_down = 0;
    update();
}

void Back_Variety::paintEvent(QPaintEvent *e)
{
    cout << endl << " **backpack** Back_Variety::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    QColor color(0xff, 0xff, 0xff);
    QString str("");
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QPainter p(&backdrop);
    affix_button();
    if (close_down == 1)
        p.drawPixmap(0x11d, 5, close_down_pix);
    else if (help_down == 1)
        p.drawPixmap(0x107, 5, hellp_down);
    else if (fettle_down == 1)
        p.drawPixmap(0xa6, 0xd1, fettle_down_pix);
    else if (configuration_down == 1)
        p.drawPixmap(0xef, 0xd1, configuration_down_pix);
    if (res_pack->get_weapon_id() != 0)
        p.drawPixmap(9, 7, res_pack->get_weapon_pix());
    if (res_pack->get_protect_tool_id() != 0)
        p.drawPixmap(0x39, 7, res_pack->get_protect_tool_pix());
    if (res_pack->get_magic_tool_id() != 0)
        p.drawPixmap(0x69, 7, res_pack->get_magic_tool_pix());
    if (res_pack->get_head_cosmetic_id() != 0)
        p.drawPixmap(9, 0xbf, res_pack->get_head_cosmetic_pix());
    if (res_pack->get_back_cosmetic_id() != 0)
        p.drawPixmap(0x69, 0xbf, res_pack->get_back_cosmetic_pix());
    str.sprintf("%d", pet->potential);
    p.setPen(color);
    p.drawText(0xbc, 7, 0x35, 0x14, 2, str);
    bitBlt(this, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

Back_Variety::Back_Variety(T_room *room, DecorateObject *deco, int res_class, QScreenWindows *screen,
                           QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f)
{
    setBackgroundMode(NoBackground);
    setGeometry(0, 0, 0x140, 0xf0);
    this->room = room;
    this->deco = deco;
    this->screen = screen;
    var_e8 = 0;
    str_108 = "";
    press_x = 0;
    press_y = 0;
    arms_id = 0;
    close_down = 0;
    help_down = 0;
    fettle_down = 0;
    configuration_down = 0;
    buffer = new QPixmap(0x140, 0xf0);
    buffer->fill(white);
    Init_picture();
    button_area = new Back_ButtonArea(deco, this);
    depo_area = new Back_DepositArea(room, deco, res_class, this);
    connect(this, SIGNAL(arms_show(int)), this, SLOT(arms_box_show(int)));
    connect(this, SIGNAL(close_demo()), this, SLOT(close_varDemo()));
    connect(this, SIGNAL(pack_ress_add(int)), depo_area, SLOT(depo_ress_add(int)));
    connect(this, SIGNAL(pack_ress_add(int)), depo_area, SLOT(depo_ress_reduce(int)));
    connect(button_area, SIGNAL(clack_button(int)), depo_area, SLOT(list_depoShow(int)));
    connect(button_area, SIGNAL(clack_button(int)), depo_area, SLOT(depo_buttShow(int)));
    connect(depo_area, SIGNAL(arms_show()), this, SLOT(arms_varShow()));
    connect(depo_area, SIGNAL(menu_button_hide(int)), button_area, SLOT(list_buttShow(int)));
    connect(depo_area, SIGNAL(depo_gohome()), this, SLOT(variety_go_home()));
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

void Back_Variety::affix_button()
{
    int unused_x = 0;               /* never used */
    int unused_y = 0;
    QPixmap portrait;
    QPainter p(&backdrop);
    p.drawPixmap(0x107, 5, hellp_up);
    p.drawPixmap(0x11d, 5, close_up);
    p.drawPixmap(0xa6, 0xd1, fettle_up);
    p.drawPixmap(0xef, 0xd1, configuration_up);
    status = new T_pet_status(0);
    portrait = status->getPetPortrail();
    delete status;
    p.drawPixmap(0, 0, portrait);
}

void Back_Variety::arms_varShow()
{
    update();
}

void exe_ResBackpack(T_room *room, DecorateObject *deco, int res_class, QScreenWindows *screen)
{
    Back_Variety *v = new Back_Variety(room, deco, res_class, screen, 0, 0, 0x11);
    v->showMaximized();
}

void Back_Variety::back_ress_add()
{
    int kind;
    int type = arms_id & 0xff0000;

    switch (type) {
    case 0x000000:
        kind = 1;
        break;
    case 0x010000:
        kind = 1;
        break;
    case 0x020000:
        kind = 1;
        break;
    case 0x030000:
        kind = 1;
        break;
    case 0x040000:
        kind = 1;
        break;
    case 0x050000:
        kind = 1;
        break;
    case 0x060000:
        kind = 1;
        break;
    case 0x070000:
        kind = 3;
        break;
    case 0x080000:
        kind = 2;
        break;
    case 0x090000:
        kind = 2;
        break;
    case 0x0A0000:
        kind = 2;
        break;
    case 0x0B0000:
        kind = 0;
        break;
    case 0x0C0000:
        kind = 0;
        break;
    case 0x0D0000:
        kind = 0;
        break;
    case 0x0E0000:
        kind = 4;
        break;
    case 0x0F0000:
        kind = 1;
        break;
    default:
        cout << endl << " **backpack** ID Error: 0x00000000 ~ 0x000F0000 :" << endl;
        break;
    }
    if (kind == 2) {
        switch (equip->getClass()) {
        case 7:
            res_pack->set_weapon_id(0);
            break;
        case 9:
            res_pack->set_protect_tool_id(0);
            break;
        case 8:
            res_pack->set_magic_tool_id(0);
            break;
        default:
            cout << endl << " **backpack** error" << endl;
            break;
        }
    } else if (kind == 3) {
        switch (primp->getPosition()) {
        case 1:
            res_pack->set_head_cosmetic_id(0);
            break;
        case 2:
            res_pack->set_back_cosmetic_id(0);
            break;
        default:
            cout << endl << " **backpack** error" << endl;
            break;
        }
    }
    emit pack_ress_add(arms_id);
    update();
}

void Back_Variety::arms_box_show(int id)
{
    int type = 0;
    int kind;
    QString str("");
    QTextCodec *codec = qApp->defaultCodec();
    QColor color(0xff, 0xff, 0);
    QPixmap pet_pix;
    QPixmap ress_pix;
    QPixmap room_pix;

    if (id != 0) {
        arms_id = id;
        if (infor.isNull()) {
            if (infor.load("/mnt/Data/pe/icons/backpack/button/infor.png")) {
            } else {
                cout << endl << " **backpack** infor.png load error ! " << endl;
            }
            infor_save = infor;
        }
        infor = infor_save;
        QPainter p(&infor);
        p.setPen(color);
        type = arms_id & 0xff0000;
        switch (type) {
        case 0x000000:
            kind = 1;
            break;
        case 0x010000:
            kind = 1;
            break;
        case 0x020000:
            kind = 1;
            break;
        case 0x030000:
            kind = 1;
            break;
        case 0x040000:
            kind = 1;
            break;
        case 0x050000:
            kind = 1;
            break;
        case 0x060000:
            kind = 1;
            break;
        case 0x070000:
            kind = 3;
            break;
        case 0x080000:
            kind = 2;
            break;
        case 0x090000:
            kind = 2;
            break;
        case 0x0A0000:
            kind = 2;
            break;
        case 0x0B0000:
            kind = 0;
            break;
        case 0x0C0000:
            kind = 0;
            break;
        case 0x0D0000:
            kind = 0;
            break;
        case 0x0E0000:
            kind = 4;
            break;
        case 0x0F0000:
            kind = 1;
            break;
        default:
            cout << endl << " **backpack** ID Error: 0x00000000 ~ 0x000F0000 :" << endl;
            break;
        }
        if (kind == 2) {
            equip = res_pack->get_equipment_object(arms_id);
            if (equip->getImage().isNull()) {
                cout << endl << " **backpack** Load img error" << endl;
                ress_pix = res_pack->getResPixmap(arms_id);
            } else {
                ress_pix = equip->getImage();
            }
            if (equip->getStrong() != 0) {
                str.sprintf("%d", equip->getStrong());
                p.drawText(99, 100, 0x50, 0x14, 0x409, str);
            }
            if (equip->getBrains() != 0) {
                str.sprintf("%d", equip->getBrains());
                p.drawText(99, 0x78, 0x50, 0x14, 0x409, str);
            }
            str.sprintf("%d", equip->getGrade());
            p.drawText(99, 0xb5, 0x14, 0x14, 0x409, str);
            p.drawText(0xa7, 0x3f, 0x6c, 0x5e, 0x409, equip->getDepict());
        } else if (kind == 3) {
            primp = res_pack->get_primp_object(arms_id);
            if (primp->getImage().isNull()) {
                cout << endl << " **backpack** Load img error" << endl;
                ress_pix = res_pack->getResPixmap(arms_id);
            } else {
                ress_pix = primp->getImage();
            }
            str.sprintf("%d", primp->getGrade());
            p.drawText(99, 0xb5, 0x14, 0x14, 0x409, str);
            p.drawText(0xa7, 0x3f, 0x6c, 0x5e, 0x409, primp->getDepict());
        }
        backMessageBox *box = new backMessageBox(true, 0, 0, 0x140, 0xf0, infor, pet_pix, 0x3e, 0x35,
            ress_pix, 0, 0, room_pix,
            0xb0, 0xb4, 0x2a, 0x14,
            "/mnt/Data/pe/icons/backpack/button/infor_debus_up.png",
            "/mnt/Data/pe/icons/backpack/button/infor_debus_down.png",
            0xdb, 0xb4, 0x2a, 0x14,
            "/mnt/Data/pe/icons/backpack/button/infor_close_up.png",
            "/mnt/Data/pe/icons/backpack/button/infor_close_down.png",
            0, 0, 0, 0, 0, 0, true);
        box->show();
        connect(box, SIGNAL(button_0_clicked()), this, SLOT(back_ress_add()));
    }
}

void Back_Variety::variety_go_home()
{
    if (screen != NULL)
        screen->GoHome();
    else
        cout << " **Waring** this->screen is null !" << endl;
    QTimer::singleShot(5, this, SLOT(close_varDemo()));
}

backMessageBox::backMessageBox(bool modal, int x, int y, int w, int h, QPixmap backdrop,
                               QPixmap pix1, int pix2_x, int pix2_y, QPixmap pix2,
                               int pix3_x, int pix3_y, QPixmap pix3,
                               int b0_x, int b0_y, int b0_w, int b0_h, const char *b0_up, const char *b0_down,
                               int b1_x, int b1_y, int b1_w, int b1_h, const char *b1_up, const char *b1_down,
                               int b2_x, int b2_y, int b2_w, int b2_h, const char *b2_up, const char *b2_down,
                               bool popup)
    : NMQWidget(0, 0, popup ? 0x12 : 0x10)
{
    setGeometry(x, y, w, h);
    setBackgroundPixmap(backdrop);
    this->pix1 = pix1;
    this->pix2 = pix2;
    this->pix3 = pix3;
    this->modal = modal;
    this->pix2_x = pix2_x;
    this->pix2_y = pix2_y;
    this->pix3_x = pix3_x;
    this->pix3_y = pix3_y;
    has_button0 = 0;
    has_button1 = 0;
    has_button2 = 0;
    if (b0_up != NULL) {
        button0 = new myButton(this, 0, b0_x, b0_y, b0_w, b0_h, b0_up, b0_down, 0, 0x40, 0, true);
        connect(button0, SIGNAL(clicked()), this, SLOT(button_0_click_emit()));
        has_button0 = 1;
    }
    if (b1_up != NULL) {
        button1 = new myButton(this, 0, b1_x, b1_y, b1_w, b1_h, b1_up, b1_down, 0, 0x40, 0, true);
        connect(button1, SIGNAL(clicked()), this, SLOT(button_1_click_emit()));
        has_button1 = 1;
    }
    if (b2_up != NULL) {
        button2 = new myButton(this, 0, b2_x, b2_y, b2_w, b2_h, b2_up, b2_down, 0, 0x40, 0, true);
        connect(button2, SIGNAL(clicked()), this, SLOT(button_2_click_emit()));
        has_button2 = 1;
    }
}

backMessageBox::~backMessageBox()
{
    if (has_button0)
        delete button0;
    if (has_button1)
        delete button1;
    if (has_button2)
        delete button2;
}

void backMessageBox::paintEvent(QPaintEvent *e)
{
    cout << endl << " **backpack** backMessageBox::paintEvent" << endl;
    QPainter p(this);
    if (pix3.isNull())
        cout << endl << " **backpack** pet_pixmap is Null " << endl;
    else
        p.drawPixmap(pix3_x, pix3_y, pix3);
    if (pix2.isNull())
        cout << endl << " **backpack** ress_pix is Null " << endl;
    else
        p.drawPixmap(pix2_x, pix2_y, pix2);
    if (pix1.isNull())
        cout << endl << " **backpack** room_pack is Null " << endl;
    else
        p.drawPixmap(0x1c, 0x1e, pix1);
}

void backMessageBox::button_0_click_emit()
{
    emit button_0_clicked();
    QTimer::singleShot(5, this, SLOT(delete_all_win()));
}

void backMessageBox::button_1_click_emit()
{
    emit button_1_clicked();
    QTimer::singleShot(5, this, SLOT(delete_all_win()));
}

void backMessageBox::button_2_click_emit()
{
    emit button_2_clicked();
    QTimer::singleShot(5, this, SLOT(delete_all_win()));
}
