/*
 * shop.cpp: the shop (vendor TU 0x4a7430..0x4ef368; see shop.h). Function
 * order follows the vendor's addresses.
 */
#include <qapplication.h>
#include <qtextcodec.h>
#include <qpainter.h>
#include <qfontmetrics.h>
#include <qtimer.h>
#include <iostream>
#include <stdio.h>
#include <string.h>

#include "shop.h"
#include "respack.h"
#include "consumeobj.h"
#include "decorateobj.h"
#include "equipobj.h"
#include "graph.h"
#include "mybutton.h"
#include "startwin.h"
#include "randtrigger.h"
#include "petrole.h"
#include "ressave.h"
#include "room.h"

using namespace std;

/* .bss 0x73a894..0x73a8bf (reverse definition order). */
static int s_shop_rows[3];          /* 0x73a8b4 ShoppingArea: row -> list index */
static int s_depo_rows[3];          /* 0x73a8a8 DepositArea: row -> list index */
static int s_info_shown;            /* 0x73a8a4 the information panel is up */
static int s_box_shown;             /* 0x73a8a0 a shopMessageBox is open */
static int s_key_focus;             /* 0x73a89c arrow keys go to: 0 shop list, 1 backpack */
static int s_ren_count;             /* 0x73a898 MainShop: times "mission" was chosen */
static int s_shop_state;            /* 0x73a894 MainShop: 0 first visit, 1, 2 leaving */

void ButtonArea::Init_button_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/shop/backdrop.png")) {
    } else {
        cout << endl << " **Res_shop** backdrop.png load error ! " << endl;
    }
    if (consume_up.load("/mnt/Data/pe/icons/shop/button/consume_up.png")) {
    } else {
        cout << endl << " **Res_shop** consume_up.png load error ! " << endl;
    }
    if (adorn_up.load("/mnt/Data/pe/icons/shop/button/adorn_up.png")) {
    } else {
        cout << endl << " **Res_shop** adorn_up.png load error ! " << endl;
    }
    if (equip_up.load("/mnt/Data/pe/icons/shop/button/equip_up.png")) {
    } else {
        cout << endl << " **Res_shop** equip_up.png load error ! " << endl;
    }
    if (information.load("/mnt/Data/pe/icons/shop/information.png")) {
    } else {
        cout << endl << " **Res_shop** information.png load error ! " << endl;
    }
}

/* Vendor quirk: the second row's test starts at y 25 instead of 67, so it
 * overlaps the first row (which is tested first). */
void ShoppingArea::mousePressEvent(QMouseEvent *e)
{
    s_key_focus = 0;
    int x = e->pos().x();
    int y = e->pos().y();
    QString text("");
    emit shop_menu_hide();
    if (s_box_shown == 0) {
        if (x >= 8 && x <= 132 && y >= 25 && y <= 65) {
            cout << endl << " **Res_shop** SHOP: RES_LINE_ONE " << endl;
            f_104 = 0;
            f_110 = 1;
            f_120 = f_124;
            f_100 = f_120;
            scroll_bar->setValue(f_120);
        } else if (x >= 8 && x <= 132 && y >= 25 && y <= 107) {
            cout << endl << " **Res_shop** SHOP: RES_LINE_TWO " << endl;
            f_104 = 1;
            f_110 = 1;
            f_120 = f_124 + 1;
            f_100 = f_120;
            scroll_bar->setValue(f_120);
        } else if (x > 7 && x < 133 && y > 24 && y < 150) {
            cout << endl << " **Res_shop** SHOP: RES_LINE_THREE " << endl;
            f_104 = 2;
            f_110 = 1;
            f_120 = f_124 + 2;
            f_100 = f_120;
            scroll_bar->setValue(f_120);
        }
        if (f_110 == 1) {
            emit shop_information_stop();
            show_timer->start(0, true);
            hide_timer->start(2000, true);
        }
        press_x = x;
        press_y = y;
        update();
    }
}

void ButtonArea::button_show(int a, int b, int c, QString name, ConsumeObject *consume,
                             DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                             MissionRes *miss)
{
    info_a = a;
    info_b = b;
    info_c = c;
    info_name = name;
    this->consume = consume;
    this->decorate = decorate;
    this->primp = primp;
    this->equip = equip;
    this->miss = miss;
    update();
}

void ShoppingArea::Init_shop_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/shop/backdrop.png")) {
    } else {
        cout << endl << " **Res_shop** backdrop.png load error !" << endl;
    }
    if (choice.load("/mnt/Data/pe/icons/shop/choice_shop.png")) {
    } else {
        cout << endl << " **Res_shop** choice_shop.png load error ! " << endl;
    }
    if (information.load("/mnt/Data/pe/icons/shop/information.png")) {
    } else {
        cout << endl << " **Res_shop** information.png load error ! " << endl;
    }
}

void DepositArea::Init_depo_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/shop/backdrop.png")) {
    } else {
        cout << endl << " **Res_shop** backdrop.png error ! " << endl;
    }
    if (choice.load("/mnt/Data/pe/icons/shop/choice_save.png")) {
    } else {
        cout << endl << " **Res_shop** choice_save.png load error ! " << endl;
    }
    if (information.load("/mnt/Data/pe/icons/shop/information.png")) {
    } else {
        cout << endl << " **Res_shop** information.png load error ! " << endl;
    }
}

void VarietyShop::Init_picture()
{
    if (backdrop.load("/mnt/Data/pe/icons/shop/backdrop.png")) {
    } else {
        cout << endl << " **Res_shop** backdrop.png load error ! " << endl;
    }
    if (close_up.load("/mnt/Data/pe/icons/shop/button/_close_up.png")) {
    } else {
        cout << endl << " **Res_shop** _close_up.png load error ! " << endl;
    }
    if (help_up.load("/mnt/Data/pe/icons/shop/button/help_up.png")) {
    } else {
        cout << endl << " **Res_shop** help_up.png load error ! " << endl;
    }
    if (buy_up.load("/mnt/Data/pe/icons/shop/button/buy_up.png")) {
    } else {
        cout << endl << " **Res_shop** buy_up.png load error ! " << endl;
    }
    if (placing_up.load("/mnt/Data/pe/icons/shop/button/placing_up.png")) {
    } else {
        cout << endl << " **Res_shop** placing_up.png load error ! " << endl;
    }
    if (information.load("/mnt/Data/pe/icons/shop/information.png")) {
    } else {
        cout << endl << " **Res_shop** information.png load error ! " << endl;
    }
}

void VarietyShop::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (s_box_shown == 0) {
        if (x >= 264 && x <= 282 && y >= 6 && y <= 24 && s_info_shown == 0) {
            cout << endl << " **Res_shop** == HELP ==" << endl;
            if (help_down.isNull()) {
                if (help_down.load("/mnt/Data/pe/icons/shop/button/help_down.png")) {
                } else {
                    cout << endl << " **Res_shop** help_down.png load error ! " << endl;
                }
            }
            close_pressed = 0;
            help_pressed = 1;
            buy_pressed = 0;
            placing_pressed = 0;
        } else if (x >= 286 && x <= 304 && y >= 6 && y <= 24 && s_info_shown == 0) {
            cout << endl << " **Res_shop** == CLOSE ==" << endl;
            if (close_down.isNull()) {
                if (close_down.load("/mnt/Data/pe/icons/shop/button/_close_down.png")) {
                } else {
                    cout << endl << " **Res_shop** _close_down.png load error ! " << endl;
                }
            }
            close_pressed = 1;
            help_pressed = 0;
            buy_pressed = 0;
            placing_pressed = 0;
        } else if (x >= 22 && x <= 82 && y >= 209 && y <= 233) {
            cout << endl << " **Res_shop** == BYE ==" << endl;
            if (buy_down.isNull()) {
                if (buy_down.load("/mnt/Data/pe/icons/shop/button/buy_down.png")) {
                } else {
                    cout << endl << " **Res_shop** buy_down.png load error ! " << endl;
                }
            }
            close_pressed = 0;
            help_pressed = 0;
            buy_pressed = 1;
            placing_pressed = 0;
        } else if (x > 238 && x < 300 && y > 208 && y < 234) {
            cout << endl << " **Res_shop** == PLACING ==" << endl;
            if (placing_down.isNull()) {
                if (placing_down.load("/mnt/Data/pe/icons/shop/button/placing_down.png")) {
                } else {
                    cout << endl << " **Res_shop** placing_down.png load error ! " << endl;
                }
            }
            close_pressed = 0;
            help_pressed = 0;
            buy_pressed = 0;
            placing_pressed = 1;
        }
        press_x = x;
        press_y = y;
        update();
    }
}

void DepositArea::paintEvent(QPaintEvent *e)
{
    cout << endl << " **Res_shop** DepositArea::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    QString text("");
    if (f_1a4 == 1) {
        depo_list_show();
        f_1a4 = 0;
    }
    depo_Bale();
    if (info_a == 1) {
        p.drawPixmap(0, 0, information);
        p.setPen(yellow);
        p.drawText(12, 28, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("描述:"));
        p.drawText(56, 28, 224, 40, AlignLeft | AlignTop | WordBreak, info_name);
    }
    switch (f_190) {
    case 1:
        p.drawPixmap(165, 76, choice);
        break;
    case 2:
        p.drawPixmap(206, 76, choice);
        break;
    case 3:
        p.drawPixmap(247, 76, choice);
        break;
    case 4:
        p.drawPixmap(165, 117, choice);
        break;
    case 5:
        p.drawPixmap(206, 117, choice);
        break;
    case 6:
        p.drawPixmap(247, 117, choice);
        break;
    case 7:
        p.drawPixmap(165, 158, choice);
        break;
    case 8:
        p.drawPixmap(206, 158, choice);
        break;
    case 9:
        p.drawPixmap(247, 158, choice);
        break;
    }
    bitBlt(this, 0, 0, &backdrop, 164, 52, backdrop.size().width(), backdrop.size().height());
}

void ButtonArea::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (s_box_shown == 0) {
        press_x = x;
        press_y = y;
    }
}

void ButtonArea::button_menu_hide()
{
    if (menu0_shown == 1) {
        if (menu0 != NULL)
            delete menu0;
        menu0_shown = 0;
        if (consume_pressed == 1)
            consume_pressed = 0;
        else
            consume_pressed = 0;
    }
    if (menu1_shown == 1) {
        if (menu1 != NULL)
            delete menu1;
        menu1_shown = 0;
        if (adorn_pressed == 1)
            adorn_pressed = 0;
        else
            adorn_pressed = 0;
    }
    if (menu2_shown == 1) {
        if (menu2 != NULL)
            delete menu2;
        menu2_shown = 0;
        if (equip_pressed == 1)
            equip_pressed = 0;
        else
            equip_pressed = 0;
    }
}

void ShoppingArea::Information_show()
{
    cout << endl << " **Res_shop** ShoppingArea::Information_show " << endl;
    switch (res_class) {
    case 10:
        f_138 = consume[f_104]->getID();
        info_name = consume[f_104]->getDepict();
        break;
    case 11:
        f_138 = consume[f_104]->getID();
        info_name = consume[f_104]->getDepict();
        break;
    case 12:
        f_138 = consume[f_104]->getID();
        info_name = consume[f_104]->getDepict();
        break;
    case 13:
        f_138 = consume[f_104]->getID();
        info_name = consume[f_104]->getDepict();
        break;
    case 20:
        f_138 = decorate[f_104]->getID();
        info_name = decorate[f_104]->getDepict();
        break;
    case 21:
        f_138 = decorate[f_104]->getID();
        info_name = decorate[f_104]->getDepict();
        break;
    case 22:
        f_138 = decorate[f_104]->getID();
        info_name = decorate[f_104]->getDepict();
        break;
    case 23:
        f_138 = primp[f_104]->getID();
        info_name = primp[f_104]->getDepict();
        break;
    case 24:
        f_138 = decorate[f_104]->getID();
        info_name = decorate[f_104]->getDepict();
        break;
    case 30:
        f_138 = equip[f_104]->getID();
        info_name = equip[f_104]->getDepict();
        break;
    case 31:
        f_138 = equip[f_104]->getID();
        info_name = equip[f_104]->getDepict();
        break;
    case 32:
        f_138 = equip[f_104]->getID();
        info_name = equip[f_104]->getDepict();
        break;
    case 33:
        f_138 = equip[f_104]->getID();
        info_name = equip[f_104]->getDepict();
        break;
    case 40:
        f_138 = miss[f_104]->getID();
        info_name = miss[f_104]->getDepict();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
    if (f_138 != 0) {
        s_info_shown = 1;
        emit InforShop_show(1, 1, res_class, info_name, consume[f_104], decorate[f_104],
                            primp[f_104], equip[f_104], miss[f_104]);
        info_a = 1;
        update();
    } else {
        s_info_shown = 0;
        emit InforShop_show(0, 1, res_class, info_name, consume[f_104], decorate[f_104],
                            primp[f_104], equip[f_104], miss[f_104]);
        info_a = 0;
        update();
    }
}

void ShoppingArea::Init_shop_list()
{
    for (int i = 0; i < 3; i++)
        s_shop_rows[i] = i;
}

void ShoppingArea::classData_Null(int n)
{
    for (int i = 0; i < 3; i++) {
        consume[i] = null_consume;
        decorate[i] = null_decorate;
        equip[i] = null_equip;
        primp[i] = null_primp;
        miss[i] = null_miss;
    }
}

void ShoppingArea::shop_show(int a, int b, int c, QString name, ConsumeObject *consume,
                             DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                             MissionRes *miss)
{
    info_a = a;
    info_b = b;
    res_class = c;
    info_name = name;
    update();
}

/* 0x4a791c: unexported (never called); name is ours. */
void DepositArea::set_f_1a4(int v)
{
    f_1a4 = v;
}

/* Vendor quirk: the WFlags argument is ignored (0 is passed on); the same
 * holds for the DepositArea and ShoppingArea constructors. */
ButtonArea::ButtonArea(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, 0)
{
    setBackgroundMode(NoBackground);
    setGeometry(0, 0, 202, 47);
    buffer = new QPixmap(320, 240);
    buffer->fill(white);
    info_b = 0;
    menu0_shown = 0;
    menu1_shown = 0;
    menu2_shown = 0;
    consume_pressed = 0;
    adorn_pressed = 0;
    equip_pressed = 0;
    cat_consume = 0;
    cat_food = 1;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    info_a = 0;
    press_x = 0;
    press_y = 0;
    info_c = 0;
    info_name = "";
    Init_button_picture();
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

void DepositArea::class_DataNull()
{
    for (int i = 0; i < 9; i++) {
        consume[i] = null_consume;
        decorate[i] = null_decorate;
        equip[i] = null_equip;
        primp[i] = null_primp;
        miss[i] = null_miss;
    }
}

void VarietyShop::Init_ShopData()
{
    money = pet->money;
}

void VarietyShop::button_bye_show()
{
    can_buy = true;
}

void MainShop::mousePressEvent(QMouseEvent *e)
{
    int x = e->pos().x();
    int y = e->pos().y();
    if (menu_shown == 1 || greeted == 0) {
        press_x = x;
        press_y = y;
    }
}

void shopMessageBox::delete_all_win()
{
    delete this;
}

void DepositArea::Init_depo_list()
{
    std::list<void *>::iterator it;
    int n = 0;
    int pages = 0;
    for (it = ress_list->begin(); it != ress_list->end(); it++)
        n++;
    if (n % 3 != 0) {
        pages = n / 3;
        pages++;
    } else {
        if (n == 0)
            pages = 0;
        pages = n / 3;
    }
    item_count = n;
    page_count = pages;
    if (page_count >= 3) {
        s_depo_rows[2] = 3;
        s_depo_rows[1] = 2;
        s_depo_rows[0] = 1;
    } else if (page_count == 2) {
        s_depo_rows[2] = 0;
        s_depo_rows[1] = 2;
        s_depo_rows[0] = 1;
    } else if (page_count == 1) {
        s_depo_rows[2] = 0;
        s_depo_rows[1] = 0;
        s_depo_rows[0] = 1;
    } else if (page_count == 0) {
        s_depo_rows[2] = 0;
        s_depo_rows[1] = 0;
        s_depo_rows[0] = 0;
    }
}

void ButtonArea::Init_affix_button()
{
    QPainter p(&backdrop);
    p.drawPixmap(15, 5, consume_up);
    p.drawPixmap(58, 5, adorn_up);
    p.drawPixmap(101, 5, equip_up);
}

void VarietyShop::affix_button()
{
    QPainter p(&backdrop);
    p.drawPixmap(263, 5, help_up);
    p.drawPixmap(285, 5, close_up);
    p.drawPixmap(21, 208, buy_up);
    p.drawPixmap(238, 208, placing_up);
}

/* Vendor quirk: in the second loop the "else if (pos != 0) break;" branch
 * can never run (pos is 0 there). */
void ShoppingArea::clack_shop_up()
{
    int count = 0;
    int idx = 0;
    int pos = 1;
    int found = 0;
    std::list<void *>::iterator it;
    if (f_104 == 0) {
        list_f8->clear();
        for (it = ress_list->begin(); it != ress_list->end(); it++) {
            switch (res_class) {
            case 10:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 11:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 12:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 13:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 20:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 21:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 22:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 23:
                if (((PetPrimp *)*it)->getID() == primp[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 24:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 30:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 31:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 32:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 33:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 40:
                if (((MissionRes *)*it)->getID() == miss[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            default:
                cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
                     << res_class << " error" << endl;
            }
            if (found == 1 && count < 2 && pos != 0) {
                cout << endl << " **Res_shop** Ress: 2,3 " << endl;
                list_f8->push_back(*it);
                count++;
            } else if (count >= 2) {
                cout << endl << " **Res_shop** Error: > 2 " << endl;
                break;
            } else if (pos == 0) {
                cout << endl << " **Res_shop** UP: error ! " << endl;
                break;
            }
            idx++;
        }
        if (pos == 0) {
            count = 0;
            for (it = ress_list->begin(); it != ress_list->end(); it++) {
                if (count < 3) {
                    cout << endl << " **Res_shop** Ress: 1,2,3 " << endl;
                    list_f8->push_back(*it);
                } else if (count >= 3) {
                    break;
                } else if (pos != 0) {
                    break;
                }
                count++;
            }
        } else if (pos != 0) {
            count = 0;
            for (it = ress_list->begin(); it != ress_list->end(); it++) {
                if (pos - 1 == count) {
                    cout << endl << " **Res_shop** Ress: 1 " << endl;
                    list_f8->push_front(*it);
                    break;
                }
                count++;
            }
            f_124--;
            cout << endl << " **Res_shop** 实际向上滚动: " << f_124 << endl;
        }
    } else if (f_104 > 0) {
        f_104--;
    }
    hide_timer->start(1, true);
}

VarietyShop::~VarietyShop()
{
    cout << endl << " **Res_shop** VarietyShop::~VarietyShop" << endl;
    delete button_area;
    delete shopping_area;
    delete deposit_area;
    delete buffer;
}

void MainShop::shop_npcShow()
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor white(255, 255, 255);
    QPainter p(&back);
    p.drawPixmap(0, 0, dialog);
    p.setPen(white);
    p.drawText(25, 150, codec->toUnicode("布鲁诺"));
    setBackgroundPixmap(back);
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode("亲爱的顾客，欢迎光临本小店。本店物品齐全，请您随意挑选。我将热忱为您服务。请问你现在需要点什么?"),
                               12, 162, 299, 68, false, QFont(QString("noah"), 12, 75, false),
                               QColor(255, 255, 0));
    text_view->show();
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
}

void VarietyShop::bye_varError()
{
    if (error_pix.isNull()) {
        if (error_pix.load("/mnt/Data/pe/icons/shop/money_error.png")) {
        } else {
            cout << endl << " **Res_shop** error.png load error ! " << endl;
        }
        error_pix2 = error_pix;
    }
    error_pix = error_pix2;
    QTimer::singleShot(100, this, SLOT(variety_error_show()));
}

void ShoppingArea::mouseReleaseEvent(QMouseEvent *e)
{
    if (s_box_shown == 0) {
        if (f_110 == 1)
            f_110 = 0;
        update();
    }
}

void DepositArea::mouseReleaseEvent(QMouseEvent *e)
{
    if (s_box_shown == 0) {
        if (f_198 == 1)
            f_198 = 0;
        update();
    }
}

ShoppingArea::ShoppingArea(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, 0)
{
    setBackgroundMode(NoBackground);
    setGeometry(5, 52, 159, 155);
    buffer = new QPixmap(320, 240);
    buffer->fill(white);
    show_timer = new QTimer(this);
    hide_timer = new QTimer(this);
    null_consume = new ConsumeObject;
    null_decorate = new DecorateObject;
    null_equip = new EquipmentObject;
    null_primp = new PetPrimp;
    null_miss = new MissionRes;
    f_104 = 0;
    f_110 = 0;
    info_name = "";
    res_class = 11;
    shop_ress_class = res_class;
    press_x = 0;
    press_y = 0;
    f_130 = 0;
    f_134 = 0;
    f_11c = 0;
    f_120 = 0;
    f_124 = 0;
    f_138 = 0;
    f_100 = 0;
    info_b = 0;
    f_128 = 1;
    f_13c = 0;
    f_140 = 0;
    s_box_shown = 0;
    memset(s_shop_rows, 0, sizeof(s_shop_rows));
    classData_Null(0);
    list_f8 = new std::list<void *>;
    list_fc = new std::list<void *>;
    ress_list = (std::list<void *> *)res_pack->getConsumeList();
    ress_list = filtrate_list(res_class, ress_list);
    Init_shop_list();
    to_ShopList();
    Init_shop_picture();
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
    connect(show_timer, SIGNAL(timeout()), this, SLOT(Information_show()));
    connect(hide_timer, SIGNAL(timeout()), this, SLOT(Information_hide()));
    scroll_bar = new GraphScrollBar(this);
    scroll_bar->setArrowPixmap("/mnt/Data/pe/icons/shop/button/up_up.png", 0);
    scroll_bar->setSliderPixmap("/mnt/Data/pe/icons/shop/button/to_bar.png");
    scroll_bar->setTrackPixmap("/mnt/Data/pe/icons/shop/button/to_bar_line.png", 0, 0, 0, 0, 0);
    scroll_bar->setGeometry(133, 25, 16, 120);
    scroll_bar->setMinValue(0);
    scroll_bar->setMaxValue(f_11c - 1);
    scroll_bar->setLineStep(1);
    scroll_bar->setPageStep(3);
    scroll_bar->setOrientation(1);
    scroll_bar->setValue(0);
    connect(scroll_bar, SIGNAL(valueChanged(int)), this, SLOT(scroll_bar_value_changed(int)));
}

void VarietyShop::update_varMoney(int m)
{
    money = m;
    update();
}

void MainShop::dialog_scroll_end()
{
    text_view->hide();
    menu_shown = 1;
    update();
}

void MainShop::dialog_scroll_ren()
{
    delete text_view_ren;
    menu_shown = 1;
    update();
}

void ShopBox::button_click_show(int n)
{
    count = n;
    total = price * count;
    cout << "money = " << price << endl;
    update();
}

/* Vendor quirks: decorations never get here (shop_ress_bye sends them to
 * bye_decorate_box), so classes 20..22 and 24 draw nothing; the shot pixmap
 * is never filled; for pet accessories the price label is drawn at y+83 but
 * the price box at y+84; for consumables the price row skips a line
 * (y_r + 104 after the grade row has already added 20). */
/* The purchase dialog: shows the pet's stats before and after buying. */
void ShoppingArea::bye_box_show(int n)
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QString text("");
    QPixmap shot;
    QPixmap image;
    QPixmap pet_pix[4];
    int y_r = 0;
    int y_l = 0;
    int i = 0;
    int price_x = 0;
    int price_y = 0;
    int price = 0;
    char path[4][256];
    f_130 = n;
    for (; i < 4; i++) {
        strcpy(path[i], "/mnt/Data/pe/icons");
        strcat(path[i], "/walk_animation/");
        strcat(path[i], pet->walk_pic[i][0]);
    }
    if (pix_16c.isNull()) {
        if (pix_16c.load("/mnt/Data/pe/icons/shop/backdrop_bye.png")) {
        } else {
            cout << endl << " **Res_shop** backdrop_bye.png load error!" << endl;
        }
        pix_17c = pix_16c;
    }
    if (pix_1ac.isNull()) {
        if (pix_1ac.load("/mnt/Data/pe/icons/shop/button/value_up.png")) {
        } else {
            cout << endl << " **Res_shop** value_up.png load error!" << endl;
        }
    }
    if (pix_1bc.isNull()) {
        if (pix_1bc.load("/mnt/Data/pe/icons/shop/button/value_down.png")) {
        } else {
            cout << endl << " **Res_shop** value_down.png load error!" << endl;
        }
    }
    for (i = 0; i < 4; i++) {
        if (pet_pix[i].load(path[i])) {
        } else {
            cout << endl << " **Res_shop** pet pixmap load error ! " << endl;
        }
    }
    pix_16c = pix_17c;
    QPainter p(&pix_16c);
    p.setFont(QFont("noah", 12, QFont::Bold));
    if (res_class >= 10 && res_class < 14) {
        image = consume[f_104]->getImage();
        p.setPen(yellow);
        p.drawText(216, 45, 80, 20, AlignLeft | AlignTop | WordBreak, consume[f_104]->getName());
        if (consume[f_104]->getEfficacy() != 0) {
            switch (consume[f_104]->getAddwhat()) {
            case 1:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("金币:"));
                text.sprintf("%d", pet->money + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("金币:"));
                break;
            case 2:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("经验:"));
                text.sprintf("%d", pet->experience + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("经验:"));
                break;
            case 3:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("%d", pet->temper + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                break;
            case 4:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("清洁:"));
                text.sprintf("%d", pet->cleanness + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("清洁:"));
                break;
            case 5:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("%d", pet->energy + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                break;
            case 6:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("饥饿:"));
                text.sprintf("%d", pet->hunger + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("饥饿:"));
                break;
            case 7:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                text.sprintf("%d", pet->friendly + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                break;
            case 8:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                text.sprintf("%d", pet->intelligence + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                break;
            case 9:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                text.sprintf("%d", pet->charm + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                break;
            case 10:
                p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                text.sprintf("%d", pet->force + consume[f_104]->getEfficacy());
                p.drawText(76, y_r + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_r + 84, pix_1ac);
                text.sprintf("%d", consume[f_104]->getEfficacy());
                p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                break;
            default:
                cout << endl << " **Res_shop** Error: 0~8 :" << endl;
            }
            text.sprintf("+%d", consume[f_104]->getEfficacy());
            p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            y_r += 20;
        }
        if (consume[f_104]->getMoods() != 0) {
            p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
            text.sprintf("%d", pet->temper + consume[f_104]->getMoods());
            p.drawText(76, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            p.drawPixmap(112, y_r + 84, pix_1ac);
            text.sprintf("%d", consume[f_104]->getMoods());
            p.drawText(120, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
            text.sprintf("+%d", consume[f_104]->getMoods());
            p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            y_r += 20;
        }
        p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
        text.sprintf("%d", pet->grade);
        p.drawText(76, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
        p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
        text.sprintf("%d", consume[f_104]->getGrade());
        p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
        y_r += 20;
        if (consume[f_104]->getMoney() != 0) {
            p.drawText(167, y_r + 104, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("价格:"));
            price = consume[f_104]->getMoney();
            price_x = 204;
            price_y = y_r + 104;
        }
    } else if (res_class == 23) {
        image = primp[f_104]->getImage();
        p.setPen(yellow);
        p.drawText(216, 45, 80, 20, AlignLeft | AlignTop | WordBreak, primp[f_104]->getName());
        if (primp[f_104]->getGrade() != 0) {
            p.drawText(37, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
            text.sprintf("%d", pet->grade);
            p.drawText(76, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
            text.sprintf("%d", primp[f_104]->getGrade());
            p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            y_r += 20;
        }
        if (primp[f_104]->getMoney() != 0) {
            p.drawText(167, y_r + 83, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("价格:"));
            price = primp[f_104]->getMoney();
            price_x = 204;
            price_y = y_r + 84;
        }
    } else if (res_class >= 30 && res_class < 34) {
        int id = 0;
        int a = 0;
        int b = 0;
        switch (equip[f_104]->getClass()) {
        case 7:
            id = res_pack->get_weapon_id();
            break;
        case 9:
            id = res_pack->get_protect_tool_id();
            break;
        case 8:
            id = res_pack->get_magic_tool_id();
            break;
        default:
            cout << endl << " **Res_shop** Error: 0~8 :" << endl;
        }
        EquipmentObject *cur = 0;
        if (id != 0) {
            cur = res_pack->get_equipment_object(id);
        } else {
            cout << endl << " **Res_shop** Not equipment !" << endl;
        }
        image = equip[f_104]->getImage();
        p.setPen(yellow);
        p.drawText(216, 45, 80, 20, AlignLeft | AlignTop | WordBreak, equip[f_104]->getName());
        if (cur != 0) {
            if (equip[f_104]->getStrong() != 0 || cur->getStrong() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                text.sprintf("%d", pet->force - cur->getStrong() + equip[f_104]->getStrong());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getStrong() > equip[f_104]->getStrong()) {
                    a = equip[f_104]->getStrong();
                    b = cur->getStrong();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d", b);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getStrong() <= equip[f_104]->getStrong()) {
                    a = equip[f_104]->getStrong();
                    b = cur->getStrong();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d", a);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getStrong() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                    text.sprintf("+%d", equip[f_104]->getStrong());
                    p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
            if (equip[f_104]->getBrains() != 0 || cur->getBrains() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                text.sprintf("%d", pet->intelligence - cur->getBrains() + equip[f_104]->getBrains());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getBrains() > equip[f_104]->getBrains()) {
                    a = equip[f_104]->getBrains();
                    b = cur->getBrains();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d", b);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getBrains() <= equip[f_104]->getBrains()) {
                    a = equip[f_104]->getBrains();
                    b = cur->getBrains();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d", a);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getBrains() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                    text.sprintf("+%d", equip[f_104]->getBrains());
                    p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
            if (equip[f_104]->getCharm() != 0 || cur->getCharm() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                text.sprintf("%d", pet->charm - cur->getCharm() + equip[f_104]->getCharm());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getCharm() > equip[f_104]->getCharm()) {
                    a = equip[f_104]->getCharm();
                    b = cur->getCharm();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d", b);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getCharm() <= equip[f_104]->getCharm()) {
                    a = equip[f_104]->getCharm();
                    b = cur->getCharm();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d", a);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getCharm() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                    text.sprintf("+%d", equip[f_104]->getCharm());
                    p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
            if (equip[f_104]->getBloodMax() != 0 || cur->getBloodMax() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("%d", pet->energy - cur->getBloodMax() + equip[f_104]->getBloodMax());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getBloodMax() > equip[f_104]->getBloodMax()) {
                    a = equip[f_104]->getBloodMax();
                    b = cur->getBloodMax();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d", b);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getBloodMax() <= equip[f_104]->getBloodMax()) {
                    a = equip[f_104]->getBloodMax();
                    b = cur->getBloodMax();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d", a);
                    p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getBloodMax() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                    text.sprintf("+%d", equip[f_104]->getBloodMax());
                    p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
            if (equip[f_104]->getDear() != 0 || cur->getDear() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                text.sprintf("%d", pet->friendly - cur->getDear() + equip[f_104]->getDear());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getDear() > equip[f_104]->getDear()) {
                    a = equip[f_104]->getDear();
                    b = cur->getDear();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d/10S", b);
                    p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getDear() <= equip[f_104]->getDear()) {
                    a = equip[f_104]->getDear();
                    b = cur->getDear();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d/10S", a);
                    p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getDear() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                    text.sprintf("%d/10S", equip[f_104]->getDear());
                    p.drawText(204, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
            if (equip[f_104]->getMoodPerSec() != 0 || cur->getMoodPerSec() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("%d", pet->temper - cur->getMoodPerSec() + equip[f_104]->getMoodPerSec());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getMoodPerSec() > equip[f_104]->getMoodPerSec()) {
                    a = equip[f_104]->getMoodPerSec();
                    b = cur->getMoodPerSec();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d/10S", b);
                    p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getMoodPerSec() <= equip[f_104]->getMoodPerSec()) {
                    a = equip[f_104]->getMoodPerSec();
                    b = cur->getMoodPerSec();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d/10S", a);
                    p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getMoodPerSec() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                    text.sprintf("+%d/10S", equip[f_104]->getMoodPerSec());
                    p.drawText(204, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
            if (equip[f_104]->getBloodPerSec() != 0 || cur->getBloodPerSec() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("%d", pet->energy - cur->getBloodPerSec() + equip[f_104]->getBloodPerSec());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                if (cur->getBloodPerSec() > equip[f_104]->getBloodPerSec()) {
                    a = equip[f_104]->getBloodPerSec();
                    b = cur->getBloodPerSec();
                    b = b - a;
                    p.drawPixmap(112, y_l + 84, pix_1bc);
                    text.sprintf("%d/10S", b);
                    p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                } else if (cur->getBloodPerSec() <= equip[f_104]->getBloodPerSec()) {
                    a = equip[f_104]->getBloodPerSec();
                    b = cur->getBloodPerSec();
                    a = a - b;
                    p.drawPixmap(112, y_l + 84, pix_1ac);
                    text.sprintf("%d/10S", a);
                    p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                }
                y_l += 20;
                if (equip[f_104]->getBloodPerSec() != 0) {
                    p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                    text.sprintf("%d/10S", equip[f_104]->getBloodPerSec());
                    p.drawText(204, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                    y_r += 20;
                }
            }
        } else {
            if (equip[f_104]->getStrong() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                text.sprintf("%d", pet->force + equip[f_104]->getStrong());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d", equip[f_104]->getStrong());
                p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                text.sprintf("+%d", equip[f_104]->getStrong());
                p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
            if (equip[f_104]->getBrains() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                text.sprintf("%d", pet->intelligence + equip[f_104]->getBrains());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d", equip[f_104]->getBrains());
                p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                text.sprintf("+%d", equip[f_104]->getBrains());
                p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
            if (equip[f_104]->getCharm() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                text.sprintf("%d", pet->charm + equip[f_104]->getCharm());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d", equip[f_104]->getCharm());
                p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                text.sprintf("+%d", equip[f_104]->getCharm());
                p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
            if (equip[f_104]->getBloodMax() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("%d", pet->energy + equip[f_104]->getBloodMax());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d", equip[f_104]->getBloodMax());
                p.drawText(120, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("+%d", equip[f_104]->getBloodMax());
                p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
            if (equip[f_104]->getDear() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                text.sprintf("%d", pet->friendly + equip[f_104]->getDear());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d/10S", equip[f_104]->getDear());
                p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                text.sprintf("%d/10S", equip[f_104]->getDear());
                p.drawText(204, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
            if (equip[f_104]->getMoodPerSec() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("%d", pet->temper + equip[f_104]->getMoodPerSec());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d/10S", equip[f_104]->getMoodPerSec());
                p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("%d/10S", equip[f_104]->getMoodPerSec());
                p.drawText(204, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
            if (equip[f_104]->getBloodPerSec() != 0) {
                p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("%d", pet->energy + equip[f_104]->getBloodPerSec());
                p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawPixmap(112, y_l + 84, pix_1ac);
                text.sprintf("%d/10S", equip[f_104]->getBloodPerSec());
                p.drawText(120, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("%d/10S", equip[f_104]->getBloodPerSec());
                p.drawText(204, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
                y_l += 20;
                y_r += 20;
            }
        }
        if (equip[f_104]->getGrade() != 0) {
            p.drawText(37, y_l + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
            text.sprintf("%d", pet->grade);
            p.drawText(76, y_l + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
            text.sprintf("%d", equip[f_104]->getGrade());
            p.drawText(204, y_r + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            y_l += 20;
            y_r += 20;
        }
        if (equip[f_104]->getMoney() != 0) {
            p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("价格:"));
            price = equip[f_104]->getMoney();
            price_x = 204;
            price_y = y_r + 84;
        }
    } else if (res_class == 40) {
        image = miss[f_104]->getImage();
        p.setPen(yellow);
        p.drawText(216, 45, 80, 20, AlignLeft | AlignTop | WordBreak, miss[f_104]->getName());
        if (miss[f_104]->getMoney() != 0) {
            p.drawText(167, y_r + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("价格:"));
            price = miss[f_104]->getMoney();
            price_x = 204;
            price_y = y_r + 84;
        }
    }
    shopMessageBox *box = new shopMessageBox(false, true, 0, 0, 320, 240, pix_16c, shot, 166, 30,
        image, 57, 30, pet_pix[0], pet_pix[1], pet_pix[2], pet_pix[3], price_x, price_y, price,
        211, 202, 42, 20, "/mnt/Data/pe/icons/shop/button/bye_yes_up.png",
        "/mnt/Data/pe/icons/shop/button/bye_yes_down.png",
        254, 202, 42, 20, "/mnt/Data/pe/icons/shop/button/bye_no_up.png",
        "/mnt/Data/pe/icons/shop/button/bye_no_down.png",
        146, 202, 20, 20, "/mnt/Data/pe/icons/shop/button/bye_up-.png",
        "/mnt/Data/pe/icons/shop/button/bye_down-.png",
        190, 202, 20, 20, "/mnt/Data/pe/icons/shop/button/bye_up+.png",
        "/mnt/Data/pe/icons/shop/button/bye_down+.png",
        17, 33, 17, 33, "/mnt/Data/pe/icons/shop/button/left_up.png",
        "/mnt/Data/pe/icons/shop/button/left_down.png",
        122, 33, 17, 33, "/mnt/Data/pe/icons/shop/button/right_up.png",
        "/mnt/Data/pe/icons/shop/button/right_down.png", false);
    box->show();
    connect(box, SIGNAL(button_0_clicked(int)), this, SLOT(shop_ressBye(int)));
}

/* The purchase dialog for decorations: shows what the item would change. */
void ShoppingArea::bye_decorate_box(int n)
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QString text("");
    int y = 0;
    int price_x = 0;
    int price_y = 0;
    int price = 0;
    QPixmap shot;
    QPixmap image;
    QPixmap none;
    f_130 = n;
    if (pix_18c.isNull()) {
        if (pix_18c.load("/mnt/Data/pe/icons/shop/backdrop_zx.png")) {
        } else {
            cout << endl << " **Res_shop** backdrop_zx.png load error ! " << endl;
        }
        pix_19c = pix_18c;
    }
    if (pix_1ac.isNull()) {
        if (pix_1ac.load("/mnt/Data/pe/icons/shop/button/value_up.png")) {
        } else {
            cout << endl << " **Res_shop** value_up.png load error!" << endl;
        }
    }
    if (pix_1bc.isNull()) {
        if (pix_1bc.load("/mnt/Data/pe/icons/shop/button/value_down.png")) {
        } else {
            cout << endl << " **Res_shop** value_down.png load error!" << endl;
        }
    }
    pix_18c = pix_19c;
    QPainter p(&pix_18c);
    image = decorate[f_104]->getImage();
    p.setFont(QFont("noah", 12, QFont::Bold));
    p.setPen(yellow);
    p.drawText(216, 45, 80, 20, AlignLeft | AlignTop | WordBreak, decorate[f_104]->getName());
    if (decorate[f_104]->getCleanness() != 0) {
        p.drawText(167, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("功效:"));
        text.sprintf("%d", decorate[f_104]->getCleanness());
        p.drawText(204, y + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
        p.drawPixmap(240, y + 84, pix_1ac);
        text.sprintf("%d", decorate[f_104]->getCleanness());
        p.drawText(248, y + 84, 30, 20, AlignLeft | AlignTop | WordBreak, text);
        y += 20;
    }
    if (decorate[f_104]->getBloodPerSec() != 0) {
        p.drawText(167, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
        text.sprintf("%d", pet->energy + decorate[f_104]->getBloodPerSec());
        p.drawText(204, y + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
        p.drawPixmap(240, y + 84, pix_1ac);
        text.sprintf("%d/10s", decorate[f_104]->getBloodPerSec());
        p.drawText(248, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
        y += 20;
    }
    if (decorate[f_104]->getMoodPerSec() != 0) {
        p.drawText(167, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
        text.sprintf("%d", pet->temper + decorate[f_104]->getMoodPerSec());
        p.drawText(204, y + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
        p.drawPixmap(240, y + 84, pix_1ac);
        text.sprintf("%d/10s", decorate[f_104]->getMoodPerSec());
        p.drawText(248, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
        y += 20;
    }
    if (decorate[f_104]->getFunctionaddmood() != 0) {
        p.drawText(167, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
        text.sprintf("%d", pet->temper + decorate[f_104]->getFunctionaddmood());
        p.drawText(204, y + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
        p.drawPixmap(240, y + 84, pix_1ac);
        text.sprintf("%d", decorate[f_104]->getFunctionaddmood());
        p.drawText(248, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
        y += 20;
    }
    if (decorate[f_104]->getFunctionadddear() != 0) {
        p.drawText(167, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
        text.sprintf("%d", pet->friendly + decorate[f_104]->getFunctionadddear());
        p.drawText(204, y + 84, 80, 20, AlignLeft | AlignTop | WordBreak, text);
        p.drawPixmap(240, y + 84, pix_1ac);
        text.sprintf("%d", decorate[f_104]->getFunctionadddear());
        p.drawText(248, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, text);
        y += 20;
    }
    if (decorate[f_104]->getMoney() != 0) {
        p.drawText(167, y + 84, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("价格:"));
        price = decorate[f_104]->getMoney();
        price_x = 204;
        price_y = y + 84;
    }
    shot = T_room::get_screenshot_extra(120, 161, decorate[f_104]);
    shopMessageBox *box = new shopMessageBox(false, true, 0, 0, 320, 240, pix_18c, shot, 166, 30,
        image, 0, 0, none, none, none, none, price_x, price_y, price,
        211, 202, 42, 20, "/mnt/Data/pe/icons/shop/button/bye_yes_up.png",
        "/mnt/Data/pe/icons/shop/button/bye_yes_down.png",
        254, 202, 42, 20, "/mnt/Data/pe/icons/shop/button/bye_no_up.png",
        "/mnt/Data/pe/icons/shop/button/bye_no_down.png",
        146, 202, 20, 20, "/mnt/Data/pe/icons/shop/button/bye_up-.png",
        "/mnt/Data/pe/icons/shop/button/bye_down-.png",
        190, 202, 20, 20, "/mnt/Data/pe/icons/shop/button/bye_up+.png",
        "/mnt/Data/pe/icons/shop/button/bye_down+.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
    box->show();
    connect(box, SIGNAL(button_0_clicked(int)), this, SLOT(shop_ressBye(int)));
}

ButtonArea::~ButtonArea()
{
    cout << endl << " **Res_shop** ButtonArea::~ButtonArea" << endl;
    if (menu0_shown == 1) {
        delete menu0;
        menu0_shown = 0;
    }
    if (menu1_shown == 1) {
        delete menu1;
        menu1_shown = 0;
    }
    if (menu2_shown == 1) {
        delete menu2;
        menu2_shown = 0;
    }
    delete buffer;
}

ShoppingArea::~ShoppingArea()
{
    cout << endl << " **Res_shop** ShoppingArea::~ShoppingArea" << endl;
    delete list_f8;
    delete list_fc;
    delete scroll_bar;
    delete null_consume;
    delete null_decorate;
    delete null_equip;
    delete null_primp;
    delete null_miss;
    delete buffer;
    delete show_timer;
    delete hide_timer;
}

DepositArea::~DepositArea()
{
    cout << endl << " **Res_shop** DepositArea::~DepositArea" << endl;
    delete list_184;
    delete list_188;
    delete scroll_bar;
    delete null_consume;
    delete null_decorate;
    delete null_equip;
    delete null_primp;
    delete null_miss;
    delete buffer;
    delete show_timer;
    delete hide_timer;
}

void ShoppingArea::list_show(int n)
{
    res_class = n;
    cout << endl << " **Res_shop** ressClass = " << res_class << endl;
    memset(s_shop_rows, 0, sizeof(s_shop_rows));
    switch (res_class) {
    case 10:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getConsumeList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 11:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getConsumeList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 12:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getConsumeList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 13:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getConsumeList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 20:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getDecorateList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 21:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getDecorateList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 22:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getDecorateList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 23:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getPrimpList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 24:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getDecorateList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 30:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getEquipmentList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 31:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getEquipmentList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 32:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getEquipmentList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 33:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getEquipmentList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    case 40:
        list_f8->clear();
        ress_list = (std::list<void *> *)res_pack->getMissList();
        ress_list = filtrate_list(res_class, ress_list);
        f_104 = 0;
        f_120 = 0;
        f_124 = 0;
        scroll_bar->setValue(f_120);
        scroll_bar->setMaxValue(f_11c - 1);
        to_ShopList();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
    f_100 = f_120;
    Init_shop_list();
    update();
}

void VarietyShop::variety_error_show()
{
    QPixmap a;
    QPixmap b;
    QPixmap c;
    shopMessageBox *box = new shopMessageBox(false, false, 0, 0, 320, 240, error_pix, a, 0, 0,
        b, 0, 0, c, c, c, c, 0, 0, 0,
        229, 79, 20, 20, "/mnt/Data/pe/icons/shop/button/_close_up.png",
        "/mnt/Data/pe/icons/shop/button/_close_down.png",
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
    box->show();
}

void MainShop::main_shopClose()
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor white(255, 255, 255);
    bitBlt(&back, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QPainter p(&back);
    p.drawPixmap(0, 0, dialog);
    p.setPen(white);
    p.drawText(25, 150, codec->toUnicode("布鲁诺"));
    setBackgroundPixmap(back);
    menu_shown = 0;
    update();
    text_view_close = new myTextView(this, QPixmap(), true,
                                     qApp->defaultCodec()->toUnicode("谢谢惠顾，欢迎下次再来!"),
                                     12, 162, 299, 68, false, QFont(QString("noah"), 12, 75, false),
                                     QColor(255, 255, 0));
    text_view_close->show();
    connect(text_view_close, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_close()));
}

MainShop::MainShop(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, false)
{
    setBackgroundMode(NoBackground);
    setGeometry(0, 0, 320, 240);
    QTextCodec *codec = qApp->defaultCodec();
    font = new QFont(QString("noah"), 12, 75, false);
    color = new QColor(255, 255, 0);
    buffer = new QPixmap(320, 240);
    buffer->fill(white);
    menu_shown = 0;
    greeted = 0;
    Init_picture();
    QPainter p(&back);
    p.drawPixmap(158, 0, npc);
    if (s_shop_state != 0) {
        QColor white(255, 255, 255);
        QPainter p2(&back);
        p2.drawPixmap(0, 0, dialog);
        p2.setPen(white);
        p2.drawText(25, 150, codec->toUnicode("布鲁诺"));
        menu_shown = 1;
    } else {
        shop_npcShow();
        greeted = 1;
    }
    bitBlt(buffer, 0, 0, &back, 0, 0, back.size().width(), back.size().height());
}

void exe_MainShop()
{
    MainShop *w = new MainShop(0, 0, Qt::WType_TopLevel | Qt::WStyle_Customize);
    w->showMaximized();
}

void ShoppingArea::to_ShopList()
{
    int n = 0;
    std::list<void *>::iterator it;
    for (it = ress_list->begin(); it != ress_list->end(); it++) {
        if (n >= 3)
            break;
        list_f8->push_back(*it);
        n++;
    }
}

void DepositArea::Depo_show(int a, int b, int c, QString name, ConsumeObject *consume,
                            DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                            MissionRes *miss)
{
    info_a = a;
    info_b = b;
    res_class = c;
    info_name = name;
    update();
}

void ShoppingArea::Information_hide()
{
    QString empty("");
    if (f_138 != 0) {
        s_info_shown = 0;
        emit InforShop_show(0, 1, res_class, empty, consume[f_104], decorate[f_104], primp[f_104],
                            equip[f_104], miss[f_104]);
        info_a = 0;
        update();
    }
}

void VarietyShop::paintEvent(QPaintEvent *e)
{
    cout << endl << " **Res_shop** VarietyShop::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    QString text("");
    affix_button();
    if (close_pressed == 1)
        p.drawPixmap(285, 5, close_down);
    else if (help_pressed == 1)
        p.drawPixmap(263, 5, help_down);
    else if (buy_pressed == 1)
        p.drawPixmap(21, 208, buy_down);
    else if (placing_pressed == 1)
        p.drawPixmap(238, 208, placing_down);
    if (info_a == 1) {
        p.drawPixmap(0, 0, information);
        if (info_b == 1)
            drew_varText();
        else if (info_b == 2)
            drew_varietyText();
        p.setPen(yellow);
        p.drawText(12, 28, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("描述:"));
        p.drawText(56, 28, 224, 40, AlignLeft | AlignTop | WordBreak, info_name);
    }
    p.setPen(yellow);
    text.sprintf("%d", money);
    p.drawText(140, 212, 61, 20, AlignRight | AlignTop | WordBreak, text);
    bitBlt(this, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

void ShoppingArea::shop_ressBye(int n)
{
    switch (res_class) {
    case 10:
        f_134 = consume[f_104]->getMoney();
        f_138 = consume[f_104]->getID();
        break;
    case 11:
        f_134 = consume[f_104]->getMoney();
        f_138 = consume[f_104]->getID();
        break;
    case 12:
        f_134 = consume[f_104]->getMoney();
        f_138 = consume[f_104]->getID();
        break;
    case 13:
        f_134 = consume[f_104]->getMoney();
        f_138 = consume[f_104]->getID();
        break;
    case 20:
        f_134 = decorate[f_104]->getMoney();
        f_138 = decorate[f_104]->getID();
        break;
    case 21:
        f_134 = decorate[f_104]->getMoney();
        f_138 = decorate[f_104]->getID();
        break;
    case 22:
        f_134 = decorate[f_104]->getMoney();
        f_138 = decorate[f_104]->getID();
        break;
    case 23:
        f_134 = primp[f_104]->getMoney();
        f_138 = primp[f_104]->getID();
        break;
    case 24:
        f_134 = decorate[f_104]->getMoney();
        f_138 = decorate[f_104]->getID();
        break;
    case 30:
        f_134 = equip[f_104]->getMoney();
        f_138 = equip[f_104]->getID();
        break;
    case 31:
        f_134 = equip[f_104]->getMoney();
        f_138 = equip[f_104]->getID();
        break;
    case 32:
        f_134 = equip[f_104]->getMoney();
        f_138 = equip[f_104]->getID();
        break;
    case 33:
        f_134 = equip[f_104]->getMoney();
        f_138 = equip[f_104]->getID();
        break;
    case 40:
        f_134 = miss[f_104]->getMoney();
        f_138 = miss[f_104]->getID();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
    if (f_138 != 0) {
        f_134 = f_134 * n;
        if (f_130 < f_134) {
            cout << endl << " **Res_shop** Bye error ! ress money > " << f_130 << endl;
            emit shop_byeDefeat();
        } else {
            cout << endl << " **Res_shop** Bye OK !" << endl;
            f_130 = f_130 - f_134;
            emit shop_byeOK(f_138, n);
            emit update_Money(f_130);
        }
    } else {
        cout << endl << " **Res_shop** Ress null !" << endl;
    }
}

void ButtonArea::paintEvent(QPaintEvent *e)
{
    cout << endl << " **Res_shop** ButtonArea::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QColor yellow(255, 255, 0);
    QColor light(255, 255, 200);
    QPainter p(&backdrop);
    QString text("");
    Init_affix_button();
    if (consume_pressed == 1)
        p.drawPixmap(15, 5, consume_down);
    else if (adorn_pressed == 1)
        p.drawPixmap(58, 5, adorn_down);
    else if (equip_pressed == 1)
        p.drawPixmap(101, 5, equip_down);
    p.setPen(light);
    if (cat_consume == 1)
        p.drawText(11, 44, codec->toUnicode(">> 消耗"));
    else if (cat_food == 1)
        p.drawText(11, 44, codec->toUnicode(">> 消耗 - 饮食"));
    else if (cat_clean == 1)
        p.drawText(11, 44, codec->toUnicode(">> 消耗 - 清洁"));
    else if (cat_special == 1)
        p.drawText(11, 44, codec->toUnicode(">> 消耗 - 特殊"));
    else if (cat_decorate == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装饰"));
    else if (cat_ornament == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装饰 - 饰品"));
    else if (cat_disport == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装饰 - 娱乐"));
    else if (cat_furniture == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装饰 - 家具"));
    else if (cat_fitment == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装饰 - 装修"));
    else if (cat_equip == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装备"));
    else if (cat_arms == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装备 - 武器"));
    else if (cat_protect == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装备 - 护具"));
    else if (cat_talisman == 1)
        p.drawText(11, 44, codec->toUnicode(">> 装备 - 法宝"));
    if (info_a == 1) {
        p.drawPixmap(0, 0, information);
        if (info_b == 1)
            drew_ressText();
        else if (info_b == 2)
            drew_buttonText();
        p.setPen(yellow);
        p.drawText(12, 28, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("描述:"));
        p.drawText(56, 28, 224, 40, AlignLeft | AlignTop | WordBreak, info_name);
    }
    bitBlt(this, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

/* Vendor quirk: s_shop_rows is cleared on every step up, not once. */
void ShoppingArea::scroll_bar_value_changed(int value)
{
    int i = 0;
    int n = 0;
    cout << endl << " **Res_shop** value = " << value << endl;
    cout << endl << " **Res_shop** resCount = " << f_120 << endl;
    if (f_128 == 1) {
        if (value > f_120) {
            n = value - f_120;
            for (; i < n; i++) {
                clack_shop_down();
                shop_Bale();
            }
            f_120 = value;
            f_100 = f_120;
        } else if (value < f_120) {
            cout << endl << " **Res_shop** UP: value = " << value << endl;
            n = f_120 - value;
            for (; i < n; i++) {
                memset(s_shop_rows, 0, sizeof(s_shop_rows));
                clack_shop_up();
                shop_Bale();
            }
            f_120 = value;
            f_100 = f_120;
        }
    }
    update();
}

void ShoppingArea::clack_shop_down()
{
    int pushed = 0;
    int n = 0;
    int m = 0;
    int idx = 0;
    int found = 0;
    std::list<void *>::iterator it;
    if (f_104 == 2) {
        for (it = ress_list->begin(); it != ress_list->end(); it++)
            n++;
        for (it = list_f8->begin(); it != list_f8->end(); it++)
            m++;
        if (s_shop_rows[2] < n - 1 && n != 3)
            list_f8->clear();
        for (it = ress_list->begin(); it != ress_list->end(); it++) {
            if (n == 3) {
                cout << endl << " **Res_shop** DOWN: error !  " << endl;
                break;
            }
            if (m < 3) {
                cout << endl << " **Res_shop** DOWN: error !  " << endl;
                break;
            }
            if (s_shop_rows[2] >= n - 1) {
                cout << endl << " **Res_shop** DOWN: error ! " << endl;
                break;
            }
            if (found == 1 && pushed < 3 && s_shop_rows[2] < n - 1 && n != 3) {
                s_shop_rows[pushed] = idx;
                list_f8->push_back(*it);
                pushed++;
            }
            if (pushed >= 3) {
                f_124++;
                cout << endl << " **Res_shop** 实际向下滚动: " << f_124 << endl;
                break;
            }
            switch (res_class) {
            case 10:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID())
                    found = 1;
                break;
            case 11:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID())
                    found = 1;
                break;
            case 12:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID())
                    found = 1;
                break;
            case 13:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID())
                    found = 1;
                break;
            case 20:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID())
                    found = 1;
                break;
            case 21:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID())
                    found = 1;
                break;
            case 22:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID())
                    found = 1;
                break;
            case 23:
                if (((PetPrimp *)*it)->getID() == primp[0]->getID())
                    found = 1;
                break;
            case 24:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID())
                    found = 1;
                break;
            case 30:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID())
                    found = 1;
                break;
            case 31:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID())
                    found = 1;
                break;
            case 32:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID())
                    found = 1;
                break;
            case 33:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID())
                    found = 1;
                break;
            case 40:
                if (((MissionRes *)*it)->getID() == miss[0]->getID())
                    found = 1;
                break;
            default:
                cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
                     << res_class << " error" << endl;
            }
            idx++;
        }
        if (n == 0 && m == 0)
            cout << endl << " **Res_shop** Shop null !" << endl;
    } else if (f_104 < 2) {
        f_104++;
    }
    hide_timer->start(1, true);
}

void DepositArea::clack_depo_up()
{
    int count = 0;
    int idx = 0;
    int pos = 1;
    int found = 0;
    std::list<void *> *tmp = new std::list<void *>;
    std::list<void *>::iterator it;
    if (f_190 == 1) {
        list_184->clear();
        for (it = ress_list->begin(); it != ress_list->end(); it++) {
            switch (res_class) {
            case 10:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 11:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 12:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 13:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 20:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 21:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 22:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 23:
                if (((PetPrimp *)*it)->getID() == primp[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 24:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 30:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 31:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 32:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 33:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            case 40:
                if (((MissionRes *)*it)->getID() == miss[0]->getID()) {
                    found = 1;
                    pos = idx;
                }
                break;
            default:
                cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
                     << res_class << " error" << endl;
            }
            if (found == 1 && count < 6 && pos != 0) {
                cout << endl << " **Res_shop** Ress: 4,5,6,7,8,9 " << endl;
                list_184->push_back(*it);
                count++;
            } else if (count >= 6) {
                cout << endl << " **Res_shop** Ress: > 6 " << endl;
                break;
            } else if (pos == 0) {
                cout << endl << " **Res_shop** UP: error ! " << endl;
                break;
            }
            idx++;
        }
        if (pos == 0) {
            count = 0;
            for (it = ress_list->begin(); it != ress_list->end(); it++) {
                if (pos == 0 && count < 9) {
                    cout << endl << " **Res_shop** Ress: 1,2,3,4,5,6,7,8,9 " << endl;
                    list_184->push_back(*it);
                } else if (count >= 9) {
                    break;
                } else if (pos != 0) {
                    break;
                }
                count++;
            }
        } else if (pos != 0 && pos != 1) {
            count = 0;
            idx = 0;
            found = 0;
            for (it = ress_list->begin(); it != ress_list->end(); it++) {
                if (idx >= 3)
                    break;
                if (pos - 3 == count)
                    found = 1;
                if (found == 1) {
                    cout << endl << " **Res_shop** Ress: 1,2,3 " << endl;
                    tmp->push_front(*it);
                    idx++;
                }
                count++;
            }
            for (it = tmp->begin(); it != tmp->end(); it++)
                list_184->push_front(*it);
            f_190 = 3;
            f_1b8--;
            cout << endl << " **Res_shop** 物品: " << f_1b8 << endl;
        }
        if (pos != 0 && pos != 1) {
            s_depo_rows[0]--;
            s_depo_rows[1]--;
            s_depo_rows[2]--;
        }
    } else if (f_190 >= 2) {
        f_190--;
    }
    hide_timer->start(1, true);
    delete tmp;
}

void DepositArea::Information_depohide()
{
    QString empty("");
    if (f_1cc != 0) {
        s_info_shown = 0;
        emit InforDepo_show(0, 2, res_class, empty, consume[f_190 - 1], decorate[f_190 - 1],
                            primp[f_190 - 1], equip[f_190 - 1], miss[f_190 - 1]);
        info_a = 0;
        update();
    }
}

void VarietyShop::Infor_show(int a, int b, int c, QString name, ConsumeObject *consume,
                             DecorateObject *decorate, PetPrimp *primp, EquipmentObject *equip,
                             MissionRes *miss)
{
    cout << endl << " **Res_shop** VarietyShop::Infor_show " << endl;
    info_a = a;
    info_b = b;
    info_c = c;
    info_name = name;
    this->consume = consume;
    this->decorate = decorate;
    this->equip = equip;
    this->primp = primp;
    this->miss = miss;
    update();
}

/* Vendor quirk: the error message prints the member res_class, not the
 * class that was passed in (same in ShoppingArea::filtrate_list). */
/* Copies the items of one class into list_188 and rounds the count up to a
 * whole number of three-row pages (at least nine). */
std::list<void *> *DepositArea::depoFiltrate_list(int cls, std::list<void *> *l)
{
    int n = 0;
    std::list<void *>::iterator it;
    list_188->clear();
    for (it = l->begin(); it != l->end(); it++) {
        switch (cls) {
        case 10:
            list_188->push_back(*it);
            n++;
            break;
        case 11:
            if (((ResBase *)*it)->getClass() == 0) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 12:
            if (((ResBase *)*it)->getClass() == 1) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 13:
            if (((ResBase *)*it)->getClass() == 2) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 20:
            list_188->push_back(*it);
            n++;
            break;
        case 21:
            if (((ResBase *)*it)->getClass() == 6) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 22:
            if (((ResBase *)*it)->getClass() == 4) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 23:
            list_188->push_back(*it);
            n++;
            break;
        case 24:
            if (((ResBase *)*it)->getClass() == 5) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 30:
            list_188->push_back(*it);
            n++;
            break;
        case 31:
            if (((ResBase *)*it)->getClass() == 7) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 32:
            if (((ResBase *)*it)->getClass() == 9) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 33:
            if (((ResBase *)*it)->getClass() == 8) {
                list_188->push_back(*it);
                n++;
            }
            break;
        case 40:
            list_188->push_back(*it);
            n++;
            break;
        default:
            cout << "Error: 11\12\13\21\22\24\31\32\33 :" << res_class << " error" << endl;
        }
    }
    cout << endl << " **Res_shop** == 背包 == " << endl;
    cout << " **Res_shop** == 该类包中物品数量: " << n << endl;
    cout << " **Res_shop** == " << endl;
    f_1b0 = n;
    if (n < 10) {
        n = 9;
    } else if (n % 3 != 0) {
        switch (n % 3) {
        case 1:
            n += 2;
            break;
        case 2:
            n += 1;
            break;
        default:
            cout << endl << " **Res_shop** Error: 1\2 " << endl;
        }
    }
    f_1ac = n;
    return list_188;
}

void DepositArea::to_depoList()
{
    int n = 0;
    std::list<void *>::iterator it;
    for (it = ress_list->begin(); it != ress_list->end(); it++) {
        if (n >= 9)
            break;
        list_184->push_back(*it);
        n++;
    }
}

void DepositArea::mousePressEvent(QMouseEvent *e)
{
    s_key_focus = 1;
    int x = e->pos().x();
    int y = e->pos().y();
    QString text("");
    emit depo_menu_hide();
    if (s_box_shown == 0) {
        if (x >= 2 && x <= 42 && y >= 25 && y <= 65) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_ONE " << endl;
            f_190 = 1;
            f_198 = 1;
            f_1b4 = f_1b8 * 3;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 44 && x <= 84 && y >= 25 && y <= 65) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_TWO " << endl;
            f_190 = 2;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 1;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 86 && x <= 126 && y >= 25 && y <= 65) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_THREE " << endl;
            f_190 = 3;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 2;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 2 && x <= 42 && y >= 67 && y <= 107) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_FOUR " << endl;
            f_190 = 4;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 3;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 44 && x <= 84 && y >= 67 && y <= 107) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_FIVE " << endl;
            f_190 = 5;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 4;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 86 && x <= 126 && y >= 67 && y <= 107) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_SIX " << endl;
            f_190 = 6;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 5;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 2 && x <= 42 && y >= 109 && y <= 149) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_SEVEN " << endl;
            f_190 = 7;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 6;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x >= 44 && x <= 84 && y >= 109 && y <= 149) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_EIGHT " << endl;
            f_190 = 8;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 7;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        } else if (x > 85 && x < 127 && y > 108 && y < 150) {
            cout << endl << " **Res_shop** DEPOSIT: RES_NUM_NINE " << endl;
            f_190 = 9;
            f_198 = 1;
            f_1b4 = f_1b8 * 3 + 8;
            f_18c = f_1b4;
            scroll_bar->setValue(f_1b4);
        }
        if (f_198 == 1) {
            emit depo_infor_stop();
            show_timer->start(0, true);
            hide_timer->start(2000, true);
        }
        update();
    }
    press_x = x;
    press_y = y;
}

void DepositArea::list_depoShow(int n)
{
    shop_ress_class = n;
    res_class = n;
    switch (res_class) {
    case 10:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 11:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 12:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 13:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 20:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 21:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 22:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 23:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getPrimpSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 24:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 30:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 31:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 32:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 33:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    case 40:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getMissSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        f_190 = 1;
        f_1b4 = 0;
        f_1b8 = 0;
        scroll_bar->setValue(0);
        scroll_bar->setMaxValue(f_1ac - 1);
        to_depoList();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
    f_18c = f_1b4;
    Init_depo_list();
    update();
}

/* Sells the selected item for 40% of its price. */
void DepositArea::depo_ressPlacing(int n)
{
    f_1c4 = n;
    switch (res_class) {
    case 10:
        f_1c8 = consume[f_190 - 1]->getMoney();
        f_1cc = consume[f_190 - 1]->getID();
        break;
    case 11:
        f_1c8 = consume[f_190 - 1]->getMoney();
        f_1cc = consume[f_190 - 1]->getID();
        break;
    case 12:
        f_1c8 = consume[f_190 - 1]->getMoney();
        f_1cc = consume[f_190 - 1]->getID();
        break;
    case 13:
        f_1c8 = consume[f_190 - 1]->getMoney();
        f_1cc = consume[f_190 - 1]->getID();
        break;
    case 20:
        f_1c8 = decorate[f_190 - 1]->getMoney();
        f_1cc = decorate[f_190 - 1]->getID();
        break;
    case 21:
        f_1c8 = decorate[f_190 - 1]->getMoney();
        f_1cc = decorate[f_190 - 1]->getID();
        break;
    case 22:
        f_1c8 = decorate[f_190 - 1]->getMoney();
        f_1cc = decorate[f_190 - 1]->getID();
        break;
    case 23:
        f_1c8 = primp[f_190 - 1]->getMoney();
        f_1cc = primp[f_190 - 1]->getID();
        break;
    case 24:
        f_1c8 = decorate[f_190 - 1]->getMoney();
        f_1cc = decorate[f_190 - 1]->getID();
        break;
    case 30:
        f_1c8 = equip[f_190 - 1]->getMoney();
        f_1cc = equip[f_190 - 1]->getID();
        break;
    case 31:
        f_1c8 = equip[f_190 - 1]->getMoney();
        f_1cc = equip[f_190 - 1]->getID();
        break;
    case 32:
        f_1c8 = equip[f_190 - 1]->getMoney();
        f_1cc = equip[f_190 - 1]->getID();
        break;
    case 33:
        f_1c8 = equip[f_190 - 1]->getMoney();
        f_1cc = equip[f_190 - 1]->getID();
        break;
    case 40:
        f_1c8 = miss[f_190 - 1]->getMoney();
        f_1cc = miss[f_190 - 1]->getID();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
    if (f_1cc != 0) {
        f_1c8 = f_1c8 * 0.4;
        f_1c4 = f_1c4 + f_1c8;
        emit update_Money(f_1c4);
        if (reSave->ress_lessen(f_1cc))
            cout << endl << " **Res_shop** ress lessen OK" << endl;
        list_depoShow(res_class);
    } else {
        cout << endl << " **Res_shop** Deposit is null ! " << endl;
    }
}

void ShoppingArea::keyReleaseEvent(int key)
{
    switch (key) {
    case 0:
        if (f_100 > scroll_bar->minValue()) {
            f_100--;
            cout << endl << " **Res_shop** (KEY_UP) ShoppingArea: " << f_100 << endl;
            scroll_bar->setValue(f_100);
        }
        break;
    case 1:
        if (f_100 < scroll_bar->maxValue()) {
            f_100++;
            cout << endl << " **Res_shop** (KEY_DOWN) ShoppingArea: " << f_100 << endl;
            scroll_bar->setValue(f_100);
        }
        break;
    }
}

/* Draws the three visible rows of goods into the backdrop. */
void ShoppingArea::shop_Bale()
{
    int n = 0;
    std::list<void *>::iterator it;
    QString text("");
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    classData_Null(1);
    p.setPen(yellow);
    p.setFont(QFont("noah", 12, QFont::Bold));
    for (it = list_f8->begin(); it != list_f8->end(); it++) {
        switch (res_class) {
        case 10:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, consume[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, consume[n]->getName());
            text.sprintf("%d", consume[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 11:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                cout << endl << " **Res_shop** icon ID: " << consume[n]->getID() << endl;
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, consume[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, consume[n]->getName());
            text.sprintf("%d", consume[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 12:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, consume[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, consume[n]->getName());
            text.sprintf("%d", consume[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 13:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, consume[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, consume[n]->getName());
            text.sprintf("%d", consume[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 20:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, decorate[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, decorate[n]->getName());
            text.sprintf("%d", decorate[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 21:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, decorate[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, decorate[n]->getName());
            text.sprintf("%d", decorate[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 22:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, decorate[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, decorate[n]->getName());
            text.sprintf("%d", decorate[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 23:
            primp[n] = (PetPrimp *)*it;
            if (primp[n]->getImage().isNull()) {
                res_pack->getResPixmap(primp[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, primp[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, primp[n]->getName());
            text.sprintf("%d", primp[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 24:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, decorate[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, decorate[n]->getName());
            text.sprintf("%d", decorate[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 30:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, equip[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, equip[n]->getName());
            text.sprintf("%d", equip[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 31:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, equip[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, equip[n]->getName());
            text.sprintf("%d", equip[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 32:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                cout << "equip id: " << equip[n]->getID() << endl;
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, equip[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, equip[n]->getName());
            text.sprintf("%d", equip[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 33:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, equip[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, equip[n]->getName());
            text.sprintf("%d", equip[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        case 40:
            miss[n] = (MissionRes *)*it;
            if (miss[n]->getImage().isNull()) {
                res_pack->getResPixmap(miss[n]->getID());
            }
            p.drawPixmap(12, 76 + n * 41, miss[n]->getImage());
            p.drawText(57, 80 + n * 41, 64, 20, AlignLeft, miss[n]->getName());
            text.sprintf("%d", miss[n]->getMoney());
            p.drawText(57, 98 + n * 41, 40, 20, AlignLeft, codec->toUnicode("价格:"));
            p.drawText(101, 98 + n * 41, 40, 20, AlignLeft, text);
            break;
        default:
            cout << endl << " **Res_shop** Error: 10~50 :" << res_class << " error" << endl;
        }
        n++;
    }
}

void ShoppingArea::paintEvent(QPaintEvent *e)
{
    cout << endl << " **Res_shop** ShoppingArea::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    QString text("");
    bitBlt(&backdrop, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    if (info_a == 1) {
        p.drawPixmap(0, 0, information);
        p.setPen(yellow);
        p.drawText(12, 28, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("描述:"));
        p.drawText(56, 28, 224, 40, AlignLeft | AlignTop | WordBreak, info_name);
    }
    shop_Bale();
    switch (f_104) {
    case 0:
        p.drawPixmap(12, 76, choice);
        break;
    case 1:
        p.drawPixmap(12, 117, choice);
        break;
    case 2:
        p.drawPixmap(12, 158, choice);
        break;
    }
    bitBlt(this, 0, 0, &backdrop, 5, 52, backdrop.size().width(), backdrop.size().height());
}

void DepositArea::scrollBar_value_changed(int value)
{
    int i = 0;
    int n = 0;
    cout << endl << " **Res_shop** value = " << value << endl;
    cout << endl << " **Res_shop** depoCount = " << f_1b4 << endl;
    if (value > f_1b4) {
        n = value - f_1b4;
        for (; i < n; i++) {
            clack_depo_down();
            depo_Bale();
        }
        f_1b4 = value;
        f_18c = f_1b4;
    } else if (value < f_1b4) {
        cout << endl << " **Res_shop** UP: value = " << value << endl;
        n = f_1b4 - value;
        for (; i < n; i++) {
            clack_depo_up();
            depo_Bale();
        }
        f_1b4 = value;
        f_18c = f_1b4;
    }
    update();
}

void DepositArea::keyReleaseEvent(int key)
{
    switch (key) {
    case 0:
        if (f_18c > scroll_bar->minValue()) {
            f_18c--;
            cout << endl << " **Res_shop** (KEY_UP) DepositArea: " << f_18c << endl;
            scroll_bar->setValue(f_18c);
        }
        break;
    case 1:
        if (f_18c < scroll_bar->maxValue()) {
            f_18c++;
            cout << endl << " **Res_shop** (KEY_DOWN) DepositArea: " << f_18c << endl;
            scroll_bar->setValue(f_18c);
        }
        break;
    }
}

void VarietyShop::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
        if (s_key_focus == 0)
            shopping_area->keyReleaseEvent(0);
        else if (s_key_focus == 1)
            deposit_area->keyReleaseEvent(0);
        break;
    case Key_Down:
        if (s_key_focus == 0)
            shopping_area->keyReleaseEvent(1);
        else if (s_key_focus == 1)
            deposit_area->keyReleaseEvent(1);
        break;
    case Key_Left:
        cout << endl << " **Res_shop** VarietyShop::Key_Left" << endl;
        s_key_focus = 0;
        break;
    case Key_Right:
        cout << endl << " **Res_shop** VarietyShop::Key_Right" << endl;
        s_key_focus = 1;
        break;
    }
}

/* Draws the backpack items as a 3x3 grid of icons with their counts. */
void DepositArea::depo_Bale()
{
    int n = 0;
    int col = 0;
    int row = 0;
    std::list<void *>::iterator it;
    QColor yellow(255, 255, 0);
    QColor light(255, 255, 200);
    QPainter p(&backdrop);
    QPainter p2(&backdrop);
    QString text("");
    class_DataNull();
    p2.setPen(light);
    for (it = list_184->begin(); it != list_184->end(); it++) {
        if (n % 3 == 0 && n != 0) {
            col = 0;
            row++;
        }
        switch (res_class) {
        case 10:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, consume[n]->getImage());
            text.sprintf("%d", consume[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 11:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, consume[n]->getImage());
            text.sprintf("%d", consume[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 12:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, consume[n]->getImage());
            text.sprintf("%d", consume[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 13:
            consume[n] = (ConsumeObject *)*it;
            if (consume[n]->getImage().isNull()) {
                res_pack->getResPixmap(consume[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, consume[n]->getImage());
            text.sprintf("%d", consume[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 20:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, decorate[n]->getImage());
            text.sprintf("%d", decorate[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 21:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, decorate[n]->getImage());
            text.sprintf("%d", decorate[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 22:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, decorate[n]->getImage());
            text.sprintf("%d", decorate[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 23:
            primp[n] = (PetPrimp *)*it;
            if (primp[n]->getImage().isNull()) {
                res_pack->getResPixmap(primp[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, primp[n]->getImage());
            text.sprintf("%d", primp[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 24:
            decorate[n] = (DecorateObject *)*it;
            if (decorate[n]->getImage().isNull()) {
                res_pack->getResPixmap(decorate[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, decorate[n]->getImage());
            text.sprintf("%d", decorate[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 30:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, equip[n]->getImage());
            text.sprintf("%d", equip[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 31:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, equip[n]->getImage());
            text.sprintf("%d", equip[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 32:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, equip[n]->getImage());
            text.sprintf("%d", equip[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 33:
            equip[n] = (EquipmentObject *)*it;
            if (equip[n]->getImage().isNull()) {
                res_pack->getResPixmap(equip[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, equip[n]->getImage());
            text.sprintf("%d", equip[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        case 40:
            miss[n] = (MissionRes *)*it;
            if (miss[n]->getImage().isNull()) {
                res_pack->getResPixmap(miss[n]->getID());
            }
            p.drawPixmap(165 + col * 41, 76 + row * 41, miss[n]->getImage());
            text.sprintf("%d", miss[n]->getNum());
            p2.drawText(184 + col * 42, 100 + row * 42, 20, 20, AlignRight, text);
            break;
        default:
            cout << endl << " **Res_shop** Error: 10~50 :" << res_class << " error" << endl;
        }
        col++;
        n++;
    }
}

void DepositArea::depo_list_show()
{
    switch (res_class) {
    case 10:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        to_depoList();
        break;
    case 11:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 12:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 13:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getConsumeSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 20:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        to_depoList();
        break;
    case 21:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 22:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 23:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getPrimpSave();
        to_depoList();
        break;
    case 24:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getDecorateSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 30:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        to_depoList();
        break;
    case 31:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 32:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 33:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getEquipmentSave();
        ress_list = depoFiltrate_list(res_class, ress_list);
        to_depoList();
        break;
    case 40:
        list_184->clear();
        ress_list = (std::list<void *> *)reSave->getMissSave();
        to_depoList();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
}

/* Copies the goods of one class that are on sale into list_fc. */
std::list<void *> *ShoppingArea::filtrate_list(int cls, std::list<void *> *l)
{
    int shown = 0;
    int sub = 0;
    int total = 0;
    std::list<void *>::iterator it;
    list_fc->clear();
    for (it = l->begin(); it != l->end(); it++) {
        switch (cls) {
        case 10:
            if (((ResBase *)*it)->getInShop() == 1) {
                list_fc->push_back(*it);
                shown++;
            }
            break;
        case 11:
            if (((ResBase *)*it)->getClass() == 0) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 12:
            if (((ResBase *)*it)->getClass() == 1) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 13:
            if (((ResBase *)*it)->getClass() == 2) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 20:
            if (((ResBase *)*it)->getInShop() == 1) {
                list_fc->push_back(*it);
                shown++;
            }
            break;
        case 21:
            if (((ResBase *)*it)->getClass() == 6) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 22:
            if (((ResBase *)*it)->getClass() == 4) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 23:
            if (((ResBase *)*it)->getInShop() == 1) {
                list_fc->push_back(*it);
                shown++;
            }
            break;
        case 24:
            if (((ResBase *)*it)->getClass() == 5) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 30:
            if (((ResBase *)*it)->getInShop() == 1) {
                list_fc->push_back(*it);
                shown++;
            }
            break;
        case 31:
            if (((ResBase *)*it)->getClass() == 7) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 32:
            if (((ResBase *)*it)->getClass() == 9) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 33:
            if (((ResBase *)*it)->getClass() == 8) {
                if (((ResBase *)*it)->getInShop() == 1) {
                    list_fc->push_back(*it);
                    shown++;
                }
                sub++;
            }
            break;
        case 40:
            if (((ResBase *)*it)->getInShop() == 1) {
                list_fc->push_back(*it);
                shown++;
            }
            break;
        default:
            cout << endl << " **Res_shop** Error: 11\12\13\21\22\24\31\32\33 :" << res_class << " error" << endl;
        }
        total++;
    }
    cout << endl << " **Res_shop** == 购物区 == " << endl;
    if (cls % 10 == 0) {
        cout << " **Res_shop** == 主类物品总和: " << total << endl;
        cout << " **Res_shop** == 主类隐藏物品总和: " << total - shown << endl;
        cout << " **Res_shop** == 主类显示物品总和: " << shown << endl;
    } else if (cls == 23) {
        cout << " **Res_shop** == 子类物品总和: " << total << endl;
        cout << " **Res_shop** == 子类隐藏物品总和: " << total - shown << endl;
        cout << " **Res_shop** == 子类显示物品总和: " << shown << endl;
    } else {
        cout << " **Res_shop** == 子类物品总和: " << sub << endl;
        cout << " **Res_shop** == 子类隐藏物品总和: " << sub - shown << endl;
        cout << " **Res_shop** == 子类显示物品总和: " << shown << endl;
    }
    cout << " **Res_shop** == " << endl;
    if (shown < 4)
        shown = 3;
    f_11c = shown;
    return list_fc;
}

void DepositArea::Information_depoShow()
{
    cout << endl << " **Res_shop** DepositArea::Information_show " << endl;
    switch (res_class) {
    case 10:
        f_1cc = consume[f_190 - 1]->getID();
        info_name = consume[f_190 - 1]->getDepict();
        break;
    case 11:
        f_1cc = consume[f_190 - 1]->getID();
        info_name = consume[f_190 - 1]->getDepict();
        break;
    case 12:
        f_1cc = consume[f_190 - 1]->getID();
        info_name = consume[f_190 - 1]->getDepict();
        break;
    case 13:
        f_1cc = consume[f_190 - 1]->getID();
        info_name = consume[f_190 - 1]->getDepict();
        break;
    case 20:
        f_1cc = decorate[f_190 - 1]->getID();
        info_name = decorate[f_190 - 1]->getDepict();
        break;
    case 21:
        f_1cc = decorate[f_190 - 1]->getID();
        info_name = decorate[f_190 - 1]->getDepict();
        break;
    case 22:
        f_1cc = decorate[f_190 - 1]->getID();
        info_name = decorate[f_190 - 1]->getDepict();
        break;
    case 23:
        f_1cc = primp[f_190 - 1]->getID();
        info_name = primp[f_190 - 1]->getDepict();
        break;
    case 24:
        f_1cc = decorate[f_190 - 1]->getID();
        info_name = decorate[f_190 - 1]->getDepict();
        break;
    case 30:
        f_1cc = equip[f_190 - 1]->getID();
        info_name = equip[f_190 - 1]->getDepict();
        break;
    case 31:
        f_1cc = equip[f_190 - 1]->getID();
        info_name = equip[f_190 - 1]->getDepict();
        break;
    case 32:
        f_1cc = equip[f_190 - 1]->getID();
        info_name = equip[f_190 - 1]->getDepict();
        break;
    case 33:
        f_1cc = equip[f_190 - 1]->getID();
        info_name = equip[f_190 - 1]->getDepict();
        break;
    case 40:
        f_1cc = miss[f_190 - 1]->getID();
        info_name = miss[f_190 - 1]->getDepict();
        break;
    default:
        cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
             << res_class << " error" << endl;
    }
    if (f_1cc != 0) {
        s_info_shown = 1;
        emit InforDepo_show(1, 2, res_class, info_name, consume[f_190 - 1], decorate[f_190 - 1],
                            primp[f_190 - 1], equip[f_190 - 1], miss[f_190 - 1]);
        info_a = 1;
        update();
    } else {
        s_info_shown = 0;
        emit InforDepo_show(0, 2, res_class, info_name, consume[f_190 - 1], decorate[f_190 - 1],
                            primp[f_190 - 1], equip[f_190 - 1], miss[f_190 - 1]);
        info_a = 0;
        update();
    }
}

/* Vendor quirk: the "Error" message's "10\11\12..." was written with
 * backslashes as separators, which the compiler took as octal escapes. */
void DepositArea::clack_depo_down()
{
    int pushed = 0;
    int n = 0;
    int idx = 0;
    int found_idx = 0;
    int found = 0;
    std::list<void *>::iterator it;
    if (f_190 == 9) {
        for (it = list_184->begin(); it != list_184->end(); it++)
            n++;
        if (s_depo_rows[2] != 0 && s_depo_rows[2] < page_count) {
            f_190 = 7;
            list_184->clear();
            f_1b8++;
            cout << endl << " **Res_shop** 物品: " << f_1b8 << endl;
        } else {
            cout << endl << " **Res_shop** DOWN: error ! " << endl;
        }
        for (it = ress_list->begin(); it != ress_list->end(); it++) {
            if (n < 9) {
                cout << endl << " **Res_shop** DOWN: error ! " << endl;
                break;
            }
            if (n == 9 && s_depo_rows[2] >= page_count) {
                cout << endl << " **Res_shop** DOWN: error ! " << endl;
                break;
            }
            if (found == 1 && pushed < 9 && s_depo_rows[2] != 0 && s_depo_rows[2] < page_count
                && idx - found_idx >= 3) {
                list_184->push_back(*it);
                pushed++;
            } else if (pushed >= 9) {
                break;
            }
            switch (res_class) {
            case 10:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 11:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 12:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 13:
                if (((ConsumeObject *)*it)->getID() == consume[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 20:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 21:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 22:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 23:
                if (((PetPrimp *)*it)->getID() == primp[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 24:
                if (((DecorateObject *)*it)->getID() == decorate[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 30:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 31:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 32:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 33:
                if (((EquipmentObject *)*it)->getID() == equip[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            case 40:
                if (((MissionRes *)*it)->getID() == miss[0]->getID()) {
                    found = 1;
                    found_idx = idx;
                }
                break;
            default:
                cout << endl << " **Res_shop** Error: 10\11\12\13\20\21\22\23\24\30\31\32\33  :"
                     << res_class << " error" << endl;
            }
            idx++;
        }
        if (found == 1) {
            s_depo_rows[0]++;
            s_depo_rows[1]++;
            s_depo_rows[2]++;
        }
        if (n == 0 && page_count == 0)
            cout << endl << " **Res_shop** Deposit is null ! " << endl;
    } else if (f_190 < 9) {
        f_190++;
    }
    hide_timer->start(1, true);
}

void ShoppingArea::shop_infor_stop()
{
    hide_timer->stop();
}

void DepositArea::depo_information_stop()
{
    hide_timer->stop();
}

/* Acts on where the stylus went down (press_x / press_y), not where it was
 * released. */
void VarietyShop::mouseReleaseEvent(QMouseEvent *e)
{
    if (s_box_shown == 0) {
        if (press_x >= 264 && press_x <= 282 && press_y >= 6 && press_y <= 24
            && s_info_shown == 0) {
            help_show("[杂货铺]");
            close_pressed = 0;
            help_pressed = 0;
            buy_pressed = 0;
            placing_pressed = 0;
        } else if (press_x >= 286 && press_x <= 304 && press_y >= 6 && press_y <= 24
                   && s_info_shown == 0) {
            close_pressed = 0;
            help_pressed = 0;
            buy_pressed = 0;
            placing_pressed = 0;
            emit close_demo();
        } else if (press_x >= 22 && press_x <= 82 && press_y >= 209 && press_y <= 233) {
            close_pressed = 0;
            help_pressed = 0;
            buy_pressed = 0;
            placing_pressed = 0;
            if (can_buy) {
                emit ress_bye(money);
                can_buy = false;
                QTimer::singleShot(500, this, SLOT(button_bye_show()));
            }
        } else if (press_x > 238 && press_x < 300 && press_y > 208 && press_y < 234) {
            close_pressed = 0;
            help_pressed = 0;
            buy_pressed = 0;
            placing_pressed = 0;
            emit ress_placing(money);
        }
        update();
    }
}

void ButtonArea::drew_ressText()
{
    int x = 0;
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    QString text("");
    p.setPen(yellow);
    if (consume->getID() != 0 || decorate->getID() != 0 || primp->getID() != 0
        || equip->getID() != 0) {
        if (info_c >= 10 && info_c <= 13) {
            if (consume->getEfficacy() != 0) {
                switch (consume->getAddwhat()) {
                case 1:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("金币:"));
                    break;
                case 2:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("经验:"));
                    break;
                case 3:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                    break;
                case 4:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("清洁:"));
                    break;
                case 5:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                    break;
                case 6:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("饥饿:"));
                    break;
                case 7:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                    break;
                case 8:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                    break;
                case 9:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                    break;
                case 10:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                    break;
                default:
                    cout << endl << " **Res_shop** Error: 0~8 :" << endl;
                }
                text.sprintf("+%d", consume->getEfficacy());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (consume->getMoods() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("+%d", consume->getMoods());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (consume->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", consume->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        } else if (info_c >= 20 && info_c <= 24 && info_c != 23) {
            if (decorate->getBloodPerSec() != 0) {
                p.drawText(12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("+%d", decorate->getBloodPerSec());
                p.drawText(52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (decorate->getMoodPerSec() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("+%d", decorate->getMoodPerSec());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (decorate->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", decorate->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        } else if (info_c == 23) {
            if (primp->getPosition() == 1) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("装饰:"));
                p.drawText(x + 52, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("头部"));
                x += 80;
            } else if (primp->getPosition() == 2) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("装饰:"));
                p.drawText(x + 52, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("背部"));
                x += 80;
            }
            if (primp->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", primp->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        } else if (info_c > 29 && info_c < 34) {
            cout << endl << " **Res_shop** ID: " << equip->getID() << endl;
            if (equip->getStrong() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                text.sprintf("+%d", equip->getStrong());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (equip->getBrains() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                text.sprintf("+%d", equip->getBrains());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (equip->getCharm() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                text.sprintf("+%d", equip->getCharm());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (equip->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", equip->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        }
    }
}

void exe_ResShop()
{
    VarietyShop *w = new VarietyShop(0, 0, Qt::WType_TopLevel | Qt::WStyle_Customize);
    w->showMaximized();
}

void MainShop::mouseReleaseEvent(QMouseEvent *e)
{
    if (press_x >= 13 && press_x <= 57 && press_y >= 163 && press_y <= 179 && menu_shown == 1) {
        cout << endl << " **Res_shop** __买卖" << endl;
        exe_ResShop();
        s_shop_state = 1;
        s_ren_count++;
        cout << endl << " **Res_shop** __买卖: " << s_shop_state << endl;
        close();
        delete this;
    } else if (press_x >= 13 && press_x <= 57 && press_y >= 182 && press_y <= 198
               && menu_shown == 1) {
        cout << endl << " **Res_shop** __任务" << endl;
        main_shopRen();
    } else if (press_x > 12 && press_x < 58 && press_y > 200 && press_y < 218 && menu_shown == 1) {
        cout << endl << " **Res_shop** __返回" << endl;
        main_shopClose();
    }
}

void ShoppingArea::shop_ress_bye(int n)
{
    cout << endl << " **Res_shop** ressClass: " << res_class << endl;
    if (res_class >= 10 && res_class <= 13) {
        f_138 = consume[f_104]->getID();
        if (f_138 != 0)
            bye_box_show(n);
    } else if (res_class >= 20 && res_class <= 24 && res_class != 23) {
        f_138 = decorate[f_104]->getID();
        if (f_138 != 0)
            bye_decorate_box(n);
    } else if (res_class == 23) {
        f_138 = primp[f_104]->getID();
        if (f_138 != 0)
            bye_box_show(n);
    } else if (res_class >= 30 && res_class <= 33) {
        f_138 = equip[f_104]->getID();
        if (f_138 != 0)
            bye_box_show(n);
    } else if (res_class == 40) {
        f_138 = miss[f_104]->getID();
        if (f_138 != 0)
            bye_box_show(n);
    }
}

/* Same code as VarietyShop::drew_varietyText (same quirks). */
void ButtonArea::drew_buttonText()
{
    int x = 0;
    int price = 0;
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    QString text("");
    QString name("");
    p.setPen(yellow);
    if (consume->getID() != 0 || decorate->getID() != 0 || primp->getID() != 0
        || equip->getID() != 0) {
        if (info_c >= 10 && info_c <= 13) {
            if (consume->getName() != "") {
                name = consume->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (consume->getEfficacy() != 0) {
                switch (consume->getAddwhat()) {
                case 1:
                    name += codec->toUnicode("金币:");
                    break;
                case 2:
                    name += codec->toUnicode("经验:");
                    break;
                case 3:
                    name += codec->toUnicode("心情:");
                    break;
                case 4:
                    name += codec->toUnicode("清洁:");
                    break;
                case 5:
                    name += codec->toUnicode("体力:");
                    break;
                case 6:
                    name += codec->toUnicode("饥饿:");
                    break;
                case 7:
                    name += codec->toUnicode("亲密:");
                    break;
                case 8:
                    name += codec->toUnicode("智力:");
                    break;
                case 9:
                    name += codec->toUnicode("魅力:");
                    break;
                case 10:
                    name += codec->toUnicode("武力:");
                    break;
                default:
                    cout << endl << " **Res_shop** Error: 0~8 :" << endl;
                }
                text.sprintf("+%d", consume->getEfficacy());
                name = name + text + " ";
            }
            if (consume->getMoods() != 0) {
                text.sprintf("+%d", consume->getMoods());
                name = name + codec->toUnicode("心情:") + text + " ";
            }
            if (consume->getMoney() != 0) {
                price = consume->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        } else if (info_c >= 20 && info_c <= 24 && info_c != 23) {
            if (decorate->getName() != "") {
                name = decorate->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (decorate->getBloodPerSec() != 0) {
                text.sprintf("+%d", decorate->getBloodPerSec());
                name = name + codec->toUnicode("体力:") + text + " ";
            }
            if (decorate->getMoodPerSec() != 0) {
                text.sprintf("+%d", decorate->getMoodPerSec());
                name = name + codec->toUnicode("心情:") + text + " ";
            }
            if (decorate->getMoney() != 0) {
                price = decorate->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        } else if (info_c == 23) {
            if (primp->getName() != "") {
                name = primp->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (primp->getPosition() == 1) {
                name = name + codec->toUnicode("装饰:") + codec->toUnicode("头部") + " ";
            } else if (primp->getPosition() == 2) {
                name = name + codec->toUnicode("装饰:") + codec->toUnicode("背部") + " ";
            }
            if (primp->getMoney() != 0) {
                price = primp->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        } else if (info_c > 29 && info_c < 34) {
            cout << endl << " **Res_shop** ID: " << equip->getID() << endl;
            if (equip->getName() != "") {
                name = equip->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (equip->getStrong() != 0) {
                text.sprintf("+%d", equip->getStrong());
                name = name + codec->toUnicode("武力:") + text + " ";
            }
            if (equip->getBrains() != 0) {
                text.sprintf("+%d", equip->getBrains());
                name = name + codec->toUnicode("智力:") + text + " ";
            }
            if (equip->getCharm() != 0) {
                text.sprintf("+%d", equip->getCharm());
                name = name + codec->toUnicode("魅力:") + text + " ";
            }
            if (equip->getMoney() != 0) {
                price = equip->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        }
    }
}

void VarietyShop::drew_varText()
{
    int x = 0;
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    QString text("");
    p.setPen(yellow);
    if (consume->getID() != 0 || decorate->getID() != 0 || primp->getID() != 0
        || equip->getID() != 0) {
        if (info_c >= 10 && info_c <= 13) {
            if (consume->getEfficacy() != 0) {
                switch (consume->getAddwhat()) {
                case 1:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("金币:"));
                    break;
                case 2:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("经验:"));
                    break;
                case 3:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                    break;
                case 4:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("清洁:"));
                    break;
                case 5:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                    break;
                case 6:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("饥饿:"));
                    break;
                case 7:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("亲密:"));
                    break;
                case 8:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                    break;
                case 9:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                    break;
                case 10:
                    p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                    break;
                default:
                    cout << endl << " **Res_shop** Error: 0~8 :" << endl;
                }
                text.sprintf("+%d", consume->getEfficacy());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (consume->getMoods() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("+%d", consume->getMoods());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (consume->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", consume->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        } else if (info_c >= 20 && info_c <= 24 && info_c != 23) {
            if (decorate->getBloodPerSec() != 0) {
                p.drawText(12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("体力:"));
                text.sprintf("+%d", decorate->getBloodPerSec());
                p.drawText(52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (decorate->getMoodPerSec() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("心情:"));
                text.sprintf("+%d", decorate->getMoodPerSec());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (decorate->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", decorate->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        } else if (info_c == 23) {
            if (primp->getPosition() == 1) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("装饰:"));
                p.drawText(x + 52, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("头部"));
                x += 80;
            } else if (primp->getPosition() == 2) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("装饰:"));
                p.drawText(x + 52, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("背部"));
                x += 80;
            }
            if (primp->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", primp->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        } else if (info_c > 29 && info_c < 34) {
            if (equip->getStrong() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("武力:"));
                text.sprintf("+%d", equip->getStrong());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (equip->getBrains() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("智力:"));
                text.sprintf("+%d", equip->getBrains());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (equip->getCharm() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("魅力:"));
                text.sprintf("+%d", equip->getCharm());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
                x += 70;
            }
            if (equip->getGrade() != 0) {
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak, codec->toUnicode("等级:"));
                text.sprintf("%d", equip->getGrade());
                p.drawText(x + 52, 8, 30, 20, AlignLeft | AlignTop | WordBreak, text);
            }
        }
    }
}

void ButtonArea::shop_talisman_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_special = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 1;
    menu2_shown = 0;
    if (equip_pressed == 1)
        equip_pressed = 0;
    else
        equip_pressed = 0;
    emit clack_button(33);
}

void ButtonArea::shop_protect_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 1;
    cat_talisman = 0;
    menu2_shown = 0;
    if (equip_pressed == 1)
        equip_pressed = 0;
    else
        equip_pressed = 0;
    emit clack_button(32);
}

void ButtonArea::shop_arms_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 1;
    cat_protect = 0;
    cat_talisman = 0;
    menu2_shown = 0;
    if (equip_pressed == 1)
        equip_pressed = 0;
    else
        equip_pressed = 0;
    emit clack_button(31);
}

/* Vendor quirk: the switch handles getAddwhat() 1..10, but its default
 * message says "0~8" (and 0 lands in the default). The sell price is
 * (int)(money * 0.4). */
void VarietyShop::drew_varietyText()
{
    int x = 0;
    int price = 0;
    QTextCodec *codec = qApp->defaultCodec();
    QColor yellow(255, 255, 0);
    QPainter p(&backdrop);
    QString text("");
    QString name("");
    p.setPen(yellow);
    if (consume->getID() != 0 || decorate->getID() != 0 || primp->getID() != 0
        || equip->getID() != 0) {
        if (info_c >= 10 && info_c <= 13) {
            if (consume->getName() != "") {
                name = consume->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (consume->getEfficacy() != 0) {
                switch (consume->getAddwhat()) {
                case 1:
                    name += codec->toUnicode("金币:");
                    break;
                case 2:
                    name += codec->toUnicode("经验:");
                    break;
                case 3:
                    name += codec->toUnicode("心情:");
                    break;
                case 4:
                    name += codec->toUnicode("清洁:");
                    break;
                case 5:
                    name += codec->toUnicode("体力:");
                    break;
                case 6:
                    name += codec->toUnicode("饥饿:");
                    break;
                case 7:
                    name += codec->toUnicode("亲密:");
                    break;
                case 8:
                    name += codec->toUnicode("智力:");
                    break;
                case 9:
                    name += codec->toUnicode("魅力:");
                    break;
                case 10:
                    name += codec->toUnicode("武力:");
                    break;
                default:
                    cout << endl << " **Res_shop** Error: 0~8 :" << endl;
                }
                text.sprintf("+%d", consume->getEfficacy());
                name = name + text + " ";
            }
            if (consume->getMoods() != 0) {
                text.sprintf("+%d", consume->getMoods());
                name = name + codec->toUnicode("心情:") + text + " ";
            }
            if (consume->getMoney() != 0) {
                price = consume->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        } else if (info_c >= 20 && info_c <= 24 && info_c != 23) {
            if (decorate->getName() != "") {
                name = decorate->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (decorate->getBloodPerSec() != 0) {
                text.sprintf("+%d", decorate->getBloodPerSec());
                name = name + codec->toUnicode("体力:") + text + " ";
            }
            if (decorate->getMoodPerSec() != 0) {
                text.sprintf("+%d", decorate->getMoodPerSec());
                name = name + codec->toUnicode("心情:") + text + " ";
            }
            if (decorate->getMoney() != 0) {
                price = decorate->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        } else if (info_c == 23) {
            if (primp->getName() != "") {
                name = primp->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (primp->getPosition() == 1) {
                name = name + codec->toUnicode("装饰:") + codec->toUnicode("头部") + " ";
            } else if (primp->getPosition() == 2) {
                name = name + codec->toUnicode("装饰:") + codec->toUnicode("背部") + " ";
            }
            if (primp->getMoney() != 0) {
                price = primp->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        } else if (info_c > 29 && info_c < 34) {
            cout << endl << " **Res_shop** ID: " << equip->getID() << endl;
            if (equip->getName() != "") {
                name = equip->getName() + " ";
                p.drawText(x + 12, 8, 40, 20, AlignLeft | AlignTop | WordBreak,
                           codec->toUnicode("名称:"));
            }
            if (equip->getStrong() != 0) {
                text.sprintf("+%d", equip->getStrong());
                name = name + codec->toUnicode("武力:") + text + " ";
            }
            if (equip->getBrains() != 0) {
                text.sprintf("+%d", equip->getBrains());
                name = name + codec->toUnicode("智力:") + text + " ";
            }
            if (equip->getCharm() != 0) {
                text.sprintf("+%d", equip->getCharm());
                name = name + codec->toUnicode("魅力:") + text + " ";
            }
            if (equip->getMoney() != 0) {
                price = equip->getMoney();
                price = price * 0.4;
                text.sprintf("%d", price);
                name = name + codec->toUnicode("出售价:") + text;
            }
            p.drawText(x + 52, 8, 300, 20, AlignLeft | AlignTop | WordBreak, name);
        }
    }
}

void ButtonArea::shop_fitmentx_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 1;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu1_shown = 0;
    if (adorn_pressed == 1)
        adorn_pressed = 0;
    else
        adorn_pressed = 0;
    emit clack_button(22);
}

DepositArea::DepositArea(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, 0)
{
    setBackgroundMode(NoBackground);
    setGeometry(164, 52, 152, 155);
    buffer = new QPixmap(320, 240);
    buffer->fill(white);
    show_timer = new QTimer(this);
    hide_timer = new QTimer(this);
    null_consume = new ConsumeObject;
    null_decorate = new DecorateObject;
    null_equip = new EquipmentObject;
    null_primp = new PetPrimp;
    null_miss = new MissionRes;
    info_a = 0;
    f_190 = 1;
    f_198 = 0;
    info_name = "";
    res_class = 11;
    shop_ress_class = res_class;
    f_18c = 0;
    press_x = 0;
    press_y = 0;
    item_count = 0;
    page_count = 0;
    f_1c4 = 0;
    f_1c8 = 0;
    f_1cc = 0;
    f_1ac = 0;
    f_1b0 = 0;
    f_1b4 = 0;
    f_1b8 = 0;
    f_1a0 = 0;
    f_1a4 = 0;
    f_1d8 = 0;
    f_1dc = 0;
    info_b = 0;
    class_DataNull();
    list_184 = new std::list<void *>;
    list_188 = new std::list<void *>;
    ress_list = (std::list<void *> *)reSave->getConsumeSave();
    ress_list = depoFiltrate_list(res_class, ress_list);
    Init_depo_list();
    to_depoList();
    Init_depo_picture();
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
    connect(show_timer, SIGNAL(timeout()), this, SLOT(Information_depoShow()));
    connect(hide_timer, SIGNAL(timeout()), this, SLOT(Information_depohide()));
    scroll_bar = new GraphScrollBar(this);
    scroll_bar->setArrowPixmap("/mnt/Data/pe/icons/shop/button/up_up.png", 0);
    scroll_bar->setSliderPixmap("/mnt/Data/pe/icons/shop/button/to_bar.png");
    scroll_bar->setTrackPixmap("/mnt/Data/pe/icons/shop/button/to_bar_line.png", 0, 0, 0, 0, 0);
    scroll_bar->setGeometry(125, 25, 16, 120);
    scroll_bar->setMinValue(0);
    scroll_bar->setMaxValue(f_1ac - 1);
    scroll_bar->setLineStep(1);
    scroll_bar->setPageStep(3);
    scroll_bar->setOrientation(1);
    scroll_bar->setValue(0);
    connect(scroll_bar, SIGNAL(valueChanged(int)), this, SLOT(scrollBar_value_changed(int)));
}

void ButtonArea::shop_fitment_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 1;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu1_shown = 0;
    if (adorn_pressed == 1)
        adorn_pressed = 0;
    else
        adorn_pressed = 0;
    emit clack_button(24);
}

void ButtonArea::shop_disport_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 1;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu1_shown = 0;
    if (adorn_pressed == 1)
        adorn_pressed = 0;
    else
        adorn_pressed = 0;
    emit clack_button(21);
}

void ButtonArea::shop_headdress_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 1;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu1_shown = 0;
    if (adorn_pressed == 1)
        adorn_pressed = 0;
    else
        adorn_pressed = 0;
    emit clack_button(23);
}

void VarietyShop::close_varDemo()
{
    cout << endl << " **Res_shop** VarietyShop::close_varDemo" << endl;
    pet->money_set(money);
    exe_MainShop();
    close();
    delete this;
}

void ButtonArea::shop_depurate_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 1;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu0_shown = 0;
    if (consume_pressed == 1)
        consume_pressed = 0;
    else
        consume_pressed = 0;
    emit clack_button(12);
}

void ButtonArea::shop_teshu_Show()
{
    cat_consume = 0;
    cat_food = 0;
    cat_clean = 0;
    cat_special = 1;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu0_shown = 0;
    if (consume_pressed == 1)
        consume_pressed = 0;
    else
        consume_pressed = 0;
    emit clack_button(13);
}

void ButtonArea::shop_food_Show()
{
    cat_consume = 0;
    cat_food = 1;
    cat_clean = 0;
    cat_special = 0;
    cat_decorate = 0;
    cat_ornament = 0;
    cat_disport = 0;
    cat_furniture = 0;
    cat_fitment = 0;
    cat_equip = 0;
    cat_arms = 0;
    cat_protect = 0;
    cat_talisman = 0;
    menu0_shown = 0;
    if (consume_pressed == 1)
        consume_pressed = 0;
    else
        consume_pressed = 0;
    emit clack_button(11);
}

/* Opens or closes one of the three category menus. Vendor quirk: each test
 * checks press_x twice and never checks the lower bound of press_y. */
void ButtonArea::mouseReleaseEvent(QMouseEvent *e)
{
    QPixmap a;
    QPixmap b;
    QPixmap c;
    if (s_box_shown == 0 && s_info_shown == 0) {
        if (press_x >= 16 && press_x <= 56 && press_x >= 6 && press_y <= 24) {
            if (consume_down.isNull()) {
                if (consume_down.load("/mnt/Data/pe/icons/shop/button/consume_down.png")) {
                } else {
                    cout << endl << " **Res_shop** consume_down.png load error ! " << endl;
                }
            }
            if (consume_menu.isNull()) {
                if (consume_menu.load("/mnt/Data/pe/icons/shop/button/_consume_menu.png")) {
                } else {
                    cout << endl << " **Res_shop** _consume_menu.png load error ! " << endl;
                }
            }
            if (menu0_shown == 0) {
                menu0 = new shopMessageBox(true, false, 16, 24, 39, 56, consume_menu, a, 0, 0, b, 0, 0, c, c, c, c, 0, 0, 0,
                    0, 0, 39, 18, "/mnt/Data/pe/icons/shop/button/food_up.png", "/mnt/Data/pe/icons/shop/button/food_down.png",
                    0, 18, 39, 18, "/mnt/Data/pe/icons/shop/button/depurate_up.png", "/mnt/Data/pe/icons/shop/button/depurate_down.png",
                    0, 36, 39, 18, "/mnt/Data/pe/icons/shop/button/teshu_up.png", "/mnt/Data/pe/icons/shop/button/teshu_down.png",
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
                menu0->show();
                connect(menu0, SIGNAL(_button_0_clicked()), this, SLOT(shop_food_Show()));
                connect(menu0, SIGNAL(button_1_clicked()), this, SLOT(shop_depurate_Show()));
                connect(menu0, SIGNAL(_button_2_clicked()), this, SLOT(shop_teshu_Show()));
                menu0_shown = 1;
            } else if (menu0_shown == 1) {
                if (menu0 != NULL)
                    delete menu0;
                menu0_shown = 0;
            }
            if (menu1_shown == 1) {
                if (menu1 != NULL)
                    delete menu1;
                menu1_shown = 0;
            }
            if (menu2_shown == 1) {
                if (menu2 != NULL)
                    delete menu2;
                menu2_shown = 0;
            }
            if (consume_pressed == 0)
                consume_pressed = 1;
            else
                consume_pressed = 0;
            adorn_pressed = 0;
            equip_pressed = 0;
            cat_consume = 1;
            cat_food = 0;
            cat_clean = 0;
            cat_special = 0;
            cat_decorate = 0;
            cat_ornament = 0;
            cat_disport = 0;
            cat_furniture = 0;
            cat_fitment = 0;
            cat_equip = 0;
            cat_arms = 0;
            cat_protect = 0;
            cat_talisman = 0;
            emit clack_button(10);
            press_x = 0;
            press_y = 0;
        } else if (press_x >= 59 && press_x <= 99 && press_x >= 6 && press_y <= 24) {
            if (adorn_down.isNull()) {
                if (adorn_down.load("/mnt/Data/pe/icons/shop/button/adorn_down.png")) {
                } else {
                    cout << endl << " **Res_shop** adorn_down.png load error ! " << endl;
                }
            }
            if (decorate_menu.isNull()) {
                if (decorate_menu.load("/mnt/Data/pe/icons/shop/button/_decorate_menu.png")) {
                } else {
                    cout << endl << " **Res_shop** _decorate_menu.png load error ! " << endl;
                }
            }
            if (menu0_shown == 1) {
                if (menu0 != NULL)
                    delete menu0;
                menu0_shown = 0;
            }
            if (menu1_shown == 0) {
                menu1 = new shopMessageBox(true, false, 60, 24, 39, 74, decorate_menu, a, 0, 0, b, 0, 0, c, c, c, c, 0, 0, 0,
                    0, 0, 39, 18, "/mnt/Data/pe/icons/shop/button/headdress_up.png", "/mnt/Data/pe/icons/shop/button/headdress_down.png",
                    0, 18, 39, 18, "/mnt/Data/pe/icons/shop/button/disport_up.png", "/mnt/Data/pe/icons/shop/button/disport_down.png",
                    0, 36, 39, 18, "/mnt/Data/pe/icons/shop/button/fitment_up.png", "/mnt/Data/pe/icons/shop/button/fitment_down.png",
                    0, 54, 39, 18, "/mnt/Data/pe/icons/shop/button/fitmentx_up.png", "/mnt/Data/pe/icons/shop/button/fitmentx_down.png",
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
                menu1->show();
                connect(menu1, SIGNAL(_button_0_clicked()), this, SLOT(shop_headdress_Show()));
                connect(menu1, SIGNAL(button_1_clicked()), this, SLOT(shop_disport_Show()));
                connect(menu1, SIGNAL(_button_2_clicked()), this, SLOT(shop_fitment_Show()));
                connect(menu1, SIGNAL(_button_3_clicked()), this, SLOT(shop_fitmentx_Show()));
                menu1_shown = 1;
            } else if (menu1_shown == 1) {
                if (menu1 != NULL)
                    delete menu1;
                menu1_shown = 0;
            }
            if (menu2_shown == 1) {
                if (menu2 != NULL)
                    delete menu2;
                menu2_shown = 0;
            }
            consume_pressed = 0;
            if (adorn_pressed == 0)
                adorn_pressed = 1;
            else
                adorn_pressed = 0;
            equip_pressed = 0;
            cat_consume = 0;
            cat_food = 0;
            cat_clean = 0;
            cat_special = 0;
            cat_decorate = 1;
            cat_ornament = 0;
            cat_disport = 0;
            cat_furniture = 0;
            cat_fitment = 0;
            cat_equip = 0;
            cat_arms = 0;
            cat_protect = 0;
            cat_talisman = 0;
            emit clack_button(20);
            press_x = 0;
            press_y = 0;
        } else if (press_x > 101 && press_x < 143 && press_x > 5 && press_y < 25) {
            if (equip_down.isNull()) {
                if (equip_down.load("/mnt/Data/pe/icons/shop/button/equip_down.png")) {
                } else {
                    cout << endl << " **Res_shop** equip_down.png load error ! " << endl;
                }
            }
            if (equipment_menu.isNull()) {
                if (equipment_menu.load("/mnt/Data/pe/icons/shop/button/_equipment_menu.png")) {
                } else {
                    cout << endl << " **Res_shop** _equipment_menu.png load error ! " << endl;
                }
            }
            if (menu0_shown == 1) {
                if (menu0 != NULL)
                    delete menu0;
                menu0_shown = 0;
            }
            if (menu1_shown == 1) {
                if (menu1 != NULL)
                    delete menu1;
                menu1_shown = 0;
            }
            if (menu2_shown == 0) {
                menu2 = new shopMessageBox(true, false, 102, 24, 39, 56, equipment_menu, a, 0, 0, b, 0, 0, c, c, c, c, 0, 0, 0,
                    0, 0, 39, 18, "/mnt/Data/pe/icons/shop/button/arms_up.png", "/mnt/Data/pe/icons/shop/button/arms_down.png",
                    0, 18, 39, 18, "/mnt/Data/pe/icons/shop/button/protect_up.png", "/mnt/Data/pe/icons/shop/button/protect_down.png",
                    0, 36, 39, 18, "/mnt/Data/pe/icons/shop/button/talisman_up.png", "/mnt/Data/pe/icons/shop/button/talisman_down.png",
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, false);
                menu2->show();
                connect(menu2, SIGNAL(_button_0_clicked()), this, SLOT(shop_arms_Show()));
                connect(menu2, SIGNAL(button_1_clicked()), this, SLOT(shop_protect_Show()));
                connect(menu2, SIGNAL(_button_2_clicked()), this, SLOT(shop_talisman_Show()));
                menu2_shown = 1;
            } else if (menu2_shown == 1) {
                if (menu2 != NULL)
                    delete menu2;
                menu2_shown = 0;
            }
            consume_pressed = 0;
            adorn_pressed = 0;
            if (equip_pressed == 0)
                equip_pressed = 1;
            else
                equip_pressed = 0;
            cat_consume = 0;
            cat_food = 0;
            cat_clean = 0;
            cat_special = 0;
            cat_decorate = 0;
            cat_ornament = 0;
            cat_disport = 0;
            cat_furniture = 0;
            cat_fitment = 0;
            cat_equip = 1;
            cat_arms = 0;
            cat_protect = 0;
            cat_talisman = 0;
            emit clack_button(30);
            press_x = 0;
            press_y = 0;
        }
        update();
    }
}

VarietyShop::VarietyShop(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f, false)
{
    setBackgroundMode(NoBackground);
    setGeometry(0, 0, 320, 240);
    info_a = 0;
    info_name = "";
    money = 0;
    info_c = 0;
    s_key_focus = 0;
    can_buy = true;
    close_pressed = 0;
    help_pressed = 0;
    buy_pressed = 0;
    placing_pressed = 0;
    info_b = 0;
    buffer = new QPixmap(320, 240);
    buffer->fill(white);
    Init_ShopData();
    Init_picture();
    button_area = new ButtonArea(this, 0, 0);
    shopping_area = new ShoppingArea(this, 0, 0);
    deposit_area = new DepositArea(this, 0, 0);
    connect(this, SIGNAL(close_demo()), this, SLOT(close_varDemo()));
    connect(this, SIGNAL(ress_bye(int)), shopping_area, SLOT(shop_ress_bye(int)));
    connect(this, SIGNAL(ress_placing(int)), deposit_area, SLOT(depo_ressPlacing(int)));
    connect(button_area, SIGNAL(clack_button(int)), shopping_area, SLOT(list_show(int)));
    connect(button_area, SIGNAL(clack_button(int)), deposit_area, SLOT(list_depoShow(int)));
    connect(shopping_area, SIGNAL(InforShop_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)), this,
            SLOT(Infor_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)));
    connect(shopping_area, SIGNAL(update_Money(int)), this, SLOT(update_varMoney(int)));
    connect(shopping_area, SIGNAL(shop_byeDefeat()), this, SLOT(bye_varError()));
    connect(shopping_area, SIGNAL(shop_menu_hide()), button_area, SLOT(button_menu_hide()));
    connect(shopping_area, SIGNAL(InforShop_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)), button_area,
            SLOT(button_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)));
    connect(shopping_area, SIGNAL(InforShop_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)), deposit_area,
            SLOT(Depo_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)));
    connect(shopping_area, SIGNAL(shop_byeOK(int,int)), deposit_area, SLOT(depo_ressBye(int,int)));
    connect(shopping_area, SIGNAL(shop_information_stop()), deposit_area,
            SLOT(depo_information_stop()));
    connect(deposit_area, SIGNAL(InforDepo_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)), this,
            SLOT(Infor_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)));
    connect(deposit_area, SIGNAL(update_Money(int)), this, SLOT(update_varMoney(int)));
    connect(deposit_area, SIGNAL(depo_menu_hide()), button_area, SLOT(button_menu_hide()));
    connect(deposit_area, SIGNAL(InforDepo_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)), button_area,
            SLOT(button_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)));
    connect(deposit_area, SIGNAL(InforDepo_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)), shopping_area,
            SLOT(shop_show(int,int,int,QString,ConsumeObject *,DecorateObject *,PetPrimp *,EquipmentObject *,MissionRes *)));
    connect(deposit_area, SIGNAL(depo_infor_stop()), shopping_area, SLOT(shop_infor_stop()));
    bitBlt(buffer, 0, 0, &backdrop, 0, 0, backdrop.size().width(), backdrop.size().height());
}

void MainShop::Init_picture()
{
    if (back.load("/mnt/Data/pe/icons/shop/shop_back.png")) {
    } else {
        cout << endl << " **Res_shop** shop_back.png load error ! " << endl;
    }
    if (npc.load("/mnt/Data/pe/icons/shop/524320.png")) {
    } else {
        cout << endl << " **Res_shop** 524320.png load error ! " << endl;
    }
    if (dialog.load("/mnt/Data/pe/icons/public/Dialog.png")) {
    } else {
        cout << endl << " **Res_shop** snpctextdialog.png load error ! " << endl;
    }
    if (next.load("/mnt/Data/pe/icons/btn_origin_dialog_next.png")) {
    } else {
        cout << endl << " **Res_shop** btn_origin_dialog_next.png load error ! " << endl;
    }
}

void MainShop::paintEvent(QPaintEvent *e)
{
    cout << endl << " **Res_shop** MainShop::paintEvent" << endl;
    QTextCodec *codec = qApp->defaultCodec();
    QPainter p(&back);
    p.setFont(*font);
    p.setPen(*color);
    if (menu_shown == 1) {
        QFontMetrics fm = p.fontMetrics();
        int w = fm.width(QString("1.买卖"));
        p.drawText(12, 177, codec->toUnicode("1.买卖"));
        p.drawLine(12, 179, w + 12, 179);
        p.drawText(12, 198, codec->toUnicode("2.任务"));
        p.drawLine(12, 200, w + 12, 200);
        p.drawText(12, 218, codec->toUnicode("3.离开"));
        p.drawLine(12, 220, w + 12, 220);
        p.drawPixmap(286, 205, next);
    }
    bitBlt(this, 0, 0, &back, 0, 0, back.size().width(), back.size().height());
}

void MainShop::main_shopRen()
{
    QTextCodec *codec = qApp->defaultCodec();
    QColor white(255, 255, 255);
    bitBlt(&back, 0, 0, buffer, 0, 0, buffer->size().width(), buffer->size().height());
    QPainter p(&back);
    p.drawPixmap(0, 0, dialog);
    p.setPen(white);
    p.drawText(25, 150, codec->toUnicode("布鲁诺"));
    setBackgroundPixmap(back);
    menu_shown = 0;
    update();
    text_view_ren = new myTextView(this, QPixmap(), true,
                                   qApp->defaultCodec()->toUnicode("噢，级别不够，宠物还不能接受任务！"),
                                   12, 162, 299, 68, false, QFont(QString("noah"), 12, 75, false),
                                   QColor(255, 255, 0));
    text_view_ren->show();
    connect(text_view_ren, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_ren()));
}

ShopBox::ShopBox(int x, int y, int w, int h, int price, QPixmap p0, QPixmap p1, QPixmap p2,
                 QPixmap p3, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    setGeometry(x, y, w, h);
    back = new QPixmap();
    back->resize(w, h);
    back->fill(parent, x, y);
    setBackgroundPixmap(*back);
    count = 1;
    pix_index = 0;
    total = price;
    this->price = price;
    pix[0] = p0;
    pix[1] = p1;
    pix[2] = p2;
    pix[3] = p3;
}

shopMessageBox::shopMessageBox(bool a, bool has_count, int x, int y, int w, int h,
                               QPixmap back, QPixmap room_pack, int ress_x, int ress_y,
                               QPixmap ress_pix, int pet_x, int pet_y, QPixmap pet0,
                               QPixmap pet2, QPixmap pet3, QPixmap pet1, int box1_x,
                               int box1_y, int price,
                               int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                               int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                               int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                               int x3, int y3, int w3, int h3, const char *n3, const char *p3,
                               int x4, int y4, int w4, int h4, const char *n4, const char *p4,
                               int x5, int y5, int w5, int h5, const char *n5, const char *p5,
                               bool modal)
    : NMQWidget(0, 0, modal ? WStyle_Customize | WType_Modal : WStyle_Customize, false)
{
    setGeometry(x, y, w, h);
    QWidget *active = qApp->activeWindow();
    QPixmap bg = QPixmap::grabWindow(active->winId(), x, y, w, h);
    QPainter p(&bg);
    p.drawPixmap(x, y, back);
    setBackgroundPixmap(bg);
    QPixmap empty;
    this->has_count = has_count;
    this->room_pack = room_pack;
    this->ress_pix = ress_pix;
    this->ress_x = ress_x;
    this->ress_y = ress_y;
    pet_pix0 = pet0;
    pet_pix1 = pet1;
    pet_pix2 = pet2;
    pet_pix3 = pet3;
    this->pet_x = pet_x;
    this->pet_y = pet_y;
    count = 1;
    pet_dir = 0;
    has_button[0] = 0;
    has_button[1] = 0;
    has_button[2] = 0;
    has_button[3] = 0;
    has_button[4] = 0;
    has_button[5] = 0;
    has_box[0] = 0;
    has_box[1] = 0;
    has_box[2] = 0;
    if (n0 != NULL) {
        button[0] = new myButton(this, 0, x0, y0, w0, h0, n0, p0, 0, 0x40, 0, true);
        connect(button[0], SIGNAL(clicked()), this, SLOT(button_0_click_emit()));
        has_button[0] = 1;
    }
    if (n1 != NULL) {
        button[1] = new myButton(this, 0, x1, y1, w1, h1, n1, p1, 0, 0x40, 0, true);
        connect(button[1], SIGNAL(clicked()), this, SLOT(button_1_click_emit()));
        has_button[1] = 1;
    }
    if (n2 != NULL) {
        button[2] = new myButton(this, 0, x2, y2, w2, h2, n2, p2, 0, 0x40, 0, true);
        connect(button[2], SIGNAL(clicked()), this, SLOT(button_2_click_emit()));
        has_button[2] = 1;
    }
    if (n3 != NULL) {
        button[3] = new myButton(this, 0, x3, y3, w3, h3, n3, p3, 0, 0x40, 0, true);
        connect(button[3], SIGNAL(clicked()), this, SLOT(button_3_click_emit()));
        has_button[3] = 1;
    }
    if (n4 != NULL) {
        button[4] = new myButton(this, 0, x4, y4, w4, h4, n4, p4, 0, 0x40, 0, true);
        connect(button[4], SIGNAL(clicked()), this, SLOT(button_4_click_emit()));
        has_button[4] = 1;
    }
    if (n5 != NULL) {
        button[5] = new myButton(this, 0, x5, y5, w5, h5, n5, p5, 0, 0x40, 0, true);
        connect(button[5], SIGNAL(clicked()), this, SLOT(button_5_click_emit()));
        has_button[5] = 1;
    }
    if (this->has_count) {
        box[0] = new ShopBox(167, 203, 20, 14, 0, empty, empty, empty, empty, this, 0, 0);
        connect(this, SIGNAL(button_2_clicked(int)), box[0], SLOT(button_click_show(int)));
        connect(this, SIGNAL(button_3_clicked(int)), box[0], SLOT(button_click_show(int)));
        box[1] = new ShopBox(box1_x, box1_y, 100, 14, price, empty, empty, empty, empty,
                             this, 0, 0);
        connect(this, SIGNAL(button_2_clicked(int)), box[1], SLOT(button_click_show(int)));
        connect(this, SIGNAL(button_3_clicked(int)), box[1], SLOT(button_click_show(int)));
        has_box[0] = 1;
        has_box[1] = 1;
    }
    if (pet_pix0.isNull() != true) {
        box[2] = new ShopBox(this->pet_x, this->pet_y, 42, 45, 0, pet_pix0, pet_pix1, pet_pix2,
                             pet_pix3, this, 0, 0);
        connect(this, SIGNAL(button_4_clicked(int)), box[2], SLOT(click_pet_show(int)));
        connect(this, SIGNAL(button_5_clicked(int)), box[2], SLOT(click_pet_show(int)));
        has_box[2] = 1;
    }
}

ShopBox::~ShopBox()
{
    delete back;
}

void ShopBox::click_pet_show(int n)
{
    cout << "pet_show = " << n << endl;
    pix_index = n;
    update();
}

void MainShop::dialog_scroll_close()
{
    cout << endl << " **Res_shop** MainShop::dialog_scroll_close" << endl;
    if (s_shop_state == 1) {
        cout << endl << " **Res_shop** Close window ! " << s_shop_state << endl;
        s_shop_state = 2;
    }
    close();
    delete this;
}

void ShopBox::paintEvent(QPaintEvent *e)
{
    QColor color(255, 255, 0);
    QString text("");
    QPainter p(this);
    p.setPen(color);
    p.setFont(QFont(QString("noah"), 12, 75, false));
    if (pix[pix_index].isNull()) {
        if (total == 0) {
            text.sprintf("%d", count);
            p.drawText(0, 0, 20, 14, AlignHCenter | AlignTop | WordBreak, text);
        } else {
            text.sprintf("%d", total);
            p.drawText(0, 0, 100, 14, AlignLeft | AlignTop | WordBreak, text);
        }
    } else if (pix[pix_index].isNull() != true) {
        p.drawPixmap(0, 0, pix[pix_index]);
    }
}

/* Vendor quirk: which text views get deleted depends on s_shop_state;
 * text_view_ren is never deleted here, and in state 1 text_view leaks once
 * s_ren_count reaches 2. */
MainShop::~MainShop()
{
    cout << endl << " **Res_shop** MainShop::~MainShop" << endl;
    delete font;
    delete color;
    if (s_shop_state == 0) {
        cout << endl << " **Res_shop** delete text_view " << endl;
        cout << endl << " **Res_shop** delete text_view_close " << endl;
        delete text_view;
        delete text_view_close;
    } else if (s_shop_state == 1) {
        if (s_ren_count < 2) {
            cout << endl << " **Res_shop** delete text_view " << endl;
            delete text_view;
        } else {
            cout << endl << " **Res_shop** no delete text_view " << endl;
        }
    } else if (s_shop_state == 2) {
        cout << endl << " **Res_shop** delete text_view_close " << endl;
        s_shop_state = 0;
        s_ren_count = 0;
        delete text_view_close;
    }
    delete buffer;
}

shopMessageBox::~shopMessageBox()
{
    cout << endl << " **Res_shop** shopMessageBox::~shopMessageBox" << endl;
    if (has_button[0] != 0)
        delete button[0];
    if (has_button[1] != 0)
        delete button[1];
    if (has_button[2] != 0)
        delete button[2];
    if (has_button[3] != 0)
        delete button[3];
    if (has_button[4] != 0)
        delete button[4];
    if (has_button[5] != 0)
        delete button[5];
    if (has_box[0] != 0)
        delete box[0];
    if (has_box[1] != 0)
        delete box[1];
    if (has_box[2] != 0)
        delete box[2];
}

void shopMessageBox::paintEvent(QPaintEvent *e)
{
    cout << endl << " **Res_shop** shopMessageBox::paintEvent" << endl;
    QPainter p(this);
    if (ress_pix.isNull()) {
        cout << endl << " **Res_shop** ress_pix is Null " << endl;
    } else {
        cout << endl << " **Res_shop** ress_pix don't Null " << endl;
        p.drawPixmap(ress_x, ress_y, ress_pix);
    }
    if (room_pack.isNull()) {
        cout << endl << " **Res_shop** room_pack is Null " << endl;
    } else {
        cout << endl << " **Res_shop** room_pack don't Null " << endl;
        p.drawPixmap(27, 29, room_pack);
    }
}

void shopMessageBox::button_0_click_emit()
{
    if (has_count) {
        emit button_0_clicked(count);
    } else if (has_count == false) {
        emit _button_0_clicked();
    }
    QTimer::singleShot(5, this, SLOT(delete_all_win()));
}

void shopMessageBox::button_1_click_emit()
{
    emit button_1_clicked();
    QTimer::singleShot(5, this, SLOT(delete_all_win()));
}

/* Vendor quirk: "Min vlaue" is the vendor's spelling. */
void shopMessageBox::button_2_click_emit()
{
    if (has_count) {
        if (count >= 2) {
            count--;
            emit button_2_clicked(count);
        } else {
            cout << endl << " **Res_shop** Min vlaue !" << endl;
        }
    } else if (has_count == false) {
        emit _button_2_clicked();
        QTimer::singleShot(5, this, SLOT(delete_all_win()));
    }
}

void shopMessageBox::button_3_click_emit()
{
    if (has_count) {
        if (count < 99) {
            count++;
            emit button_3_clicked(count);
        } else {
            cout << endl << " **Res_shop** Max value !" << endl;
        }
    } else if (has_count == false) {
        emit _button_3_clicked();
        QTimer::singleShot(5, this, SLOT(delete_all_win()));
    }
}

void DepositArea::depo_ressBye(int id, int num)
{
    if (reSave->ress_add(id, num, 0))
        cout << endl << " **Res_shop** ress add OK" << endl;
    list_depoShow(res_class);
    scroll_bar->setValue(f_1b0 - 1);
}

void shopMessageBox::button_4_click_emit()
{
    if (pet_dir > 0)
        pet_dir--;
    else
        pet_dir = 3;
    emit button_4_clicked(pet_dir);
}

void shopMessageBox::button_5_click_emit()
{
    if (pet_dir < 3)
        pet_dir++;
    else
        pet_dir = 0;
    emit button_5_clicked(pet_dir);
}
