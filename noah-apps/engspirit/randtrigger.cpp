/*
 * randtrigger.cpp: the random events on the map and myTextView (vendor TU
 * 0x5cc080..0x5e618c; see randtrigger.h). Functions are in the vendor's
 * address order (which is GCC's call-graph order, not the source order).
 *
 * Vendor quirks kept:
 * - random_trigger_fight::animation_frams_num_get() calls fclose(NULL) when
 *   frame_info.txt cannot be opened.
 * - random_trigger_select::monster_pixmap() ignores its id argument and
 *   always shows the first picture of the action list.
 * - random_trigger_answer::get_question(): rand() % question_list.size()
 *   traps when there are no questions; question.txt is never closed.
 * - myTextView::page_show() calls back->isNull() and ignores the result.
 * - random_trigger_fight::btn_runAway_click(): the "%d%" in the chance
 *   message is an incomplete conversion.
 */

#include <iostream>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <qapplication.h>
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qevent.h>
#include <qfont.h>
#include <qcolor.h>
#include <qfontmetrics.h>
#include <qstring.h>
#include <qstringlist.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "randtrigger.h"
#include "petrole.h"
#include "respack.h"
#include "ressave.h"
#include "qpetsoundplayer.h"
#include "QScreenWindows.h"
#include "pecommon.h"
#include "room.h"
#include "newcreate.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

/* .data 0x722860: the shop's resource class (used by the shop, the back
 * pack and ResSave). Which TU between petrole and startwin defines it is
 * not recoverable; it sits next to the monster table. */
int shop_ress_class = 10;

/* .data 0x722870 (.data.rel.local): the ten monsters (monster_id 1..10),
 * referenced by no code; the field meanings and names are guesses. The
 * names are space-padded to eight bytes (GBK) as in the vendor's strings. */
struct MonsterInfo
{
    const char *name;
    int v1;
    int v2;
    int v3;
    int v4;
};
MonsterInfo monster_info[10] = {
    { "稻草人", 80, 30, 1, 20 },
    { "蛤里蟆  ", 110, 20, 20, 30 },
    { "潜伏者  ", 125, 35, 1, 35 },
    { "巨钳蟹  ", 160, 40, 1, 40 },
    { "单尾鱼兵", 180, 30, 25, 45 },
    { "魔毒花  ", 210, 45, 10, 50 },
    { "咕咕鸟  ", 255, 50, 20, 55 },
    { "龙贝贝  ", 310, 60, 30, 60 },
    { "卡罗格  ", 600, 60, 60, 120 },
    { "里瑞    ", 640, 100, 40, 100 },
};

/* .bss in definition order: the object starts at 0x73abc0 (after newcreate,
 * padded to 16); answer_question_win 0x73abc4 ... the_screen_window 0x73ac30,
 * below the iostream object at 0x73ac34. */
int randtrigger_unused_c0;          /* 0x73abc0 never referenced; name ours */
random_trigger_answer *answer_question_win;
random_trigger_fight *fight_win;
QPetFightAnswerData the_FAData;
/* Not bool: the vendor stores a "? 1 : 0" result without a bool conversion. */
unsigned char fight_can_runaway;
int random_trigger_select::the_MapItemID;
QScreenWindows *random_trigger_select::the_screen_window;

QString random_trigger_fight::get_pet_physical_sound_file()
{
    QString num;
    QString file;
    int id = pet->id;
    int grade = pet->grade;
    grade--;
    grade /= 5;
    grade++;
    file.append(QString("fight_pet"));
    num = QString::number(id);
    file.append(num);
    file.append(QString("_level_"));
    num = QString::number(grade);
    file.append(num);
    file.append(QString("_physical.mp3"));
    return file;
}

void random_trigger_fight::play_success_sound()
{
    if (!QPetSoundPlayer::IsIdle())
        QPetSoundPlayer::StopPlay();
    QPetSoundPlayer::PlaySound(15, true);
}

QString random_trigger_fight::get_pet_magic_sound_file()
{
    QString num;
    QString file;
    int id = pet->id;
    int grade = pet->grade;
    grade--;
    grade /= 5;
    grade++;
    file.append(QString("fight_pet"));
    num = QString::number(id);
    file.append(num);
    file.append(QString("_level_"));
    num = QString::number(grade);
    file.append(num);
    file.append(QString("_magic.mp3"));
    return file;
}

void random_trigger_answer::btn_quit()
{
}

int myTextView::page_count()
{
    int n = lines.count();
    int pages = n / page_lines;
    if (n % page_lines)
        pages++;
    return pages;
}

void myTextView::paintEvent(QPaintEvent *)
{
    if (first_paint)
        first_paint = false;
    page_show(top_line);
}

void random_trigger_prize::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (show_result) {
            emit FightAnswerSignal(the_FAData.v54, true, the_FAData.v58);
            delete this;
        }
        break;
    }
}

void random_trigger_fight::pet_strength_growup()
{
    pet_strength += pet_strength_up_speed;
    if (pet_strength >= pet_strength_max) {
        pet_timer->stop();
        monster_timer->stop();
        pet_strength = pet_strength_max;
        botton_show();
    }
    disp_pet_strength_bar(NULL);
}

void myTextView::text_reload(QString &text)
{
    text_load(text);
    top_line = 0;
    page_show(top_line);
}

random_trigger_select::~random_trigger_select()
{
}

void random_trigger_punish::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        if (show_result) {
            emit FightAnswerSignal(the_FAData.v54, false, the_FAData.v58);
            delete this;
        }
        break;
    }
}

void myTextView::mouseReleaseEvent(QMouseEvent *e)
{
    switch (e->button()) {
    case LeftButton:
        btn_next_click();
        break;
    }
}

random_trigger_answer::random_trigger_answer(int monster_id)
    : QWidget(0, 0, NOAH_BELOW_FLAGS)
{
    show_choices = false;
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(this)
    QWidget *active = qApp->activeWindow();
    QPixmap back = QPixmap::grabWindow(active->winId(), NOAH_SCREEN_X(active),
                                         NOAH_SCREEN_Y(active), 320, 240);
    this->monster_id = monster_id;
    QPainter p(&back);
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 151, qApp->defaultCodec()->toUnicode(the_FAData.s08));
    p.end();
    setBackgroundPixmap(back);
    question.append(QString(""));
    question.append(QString(""));
    question.append(QString(""));
    question.append(QString(""));
    question.append(QString(""));
    get_question(question);
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode(question[0]),
                               10, 157, 280, 76, false, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
}

void random_trigger_select::runaway_result(bool ok)
{
    if (ok) {
        reSave->ress_add(0x1080004, 1, 1);
    } else {
        pet->temper_add(-10);
        pet->friendly_add(-10);
    }
}

void random_trigger_fight::mousePressEvent(QMouseEvent *e)
{
    QRect r_physical(btn_physical_x, btn_physical_y, btn_physical_w, btn_physical_h);
    QRect r_magic(btn_magic_x, btn_magic_y, btn_magic_w, btn_magic_h);
    QRect r_runaway(btn_runaway_x, btn_runaway_y, btn_runaway_w, btn_runaway_h);
    int x = e->x();
    int y = e->y();
    switch (e->button()) {
    case LeftButton:
        if (buttons_shown) {
            if (r_physical.contains(x, y))
                btn_physical_attack_click();
            else if (r_magic.contains(x, y))
                btn_magic_attack_click();
            else if (r_runaway.contains(x, y))
                btn_runAway_click();
        }
        break;
    }
}

QPixmap random_trigger_fight::get_pet_head_pixmap()
{
    QString num;
    int id = pet->id;
    int grade = pet->grade;
    grade--;
    grade /= 5;
    grade++;
    QString file;
    file.append(QString("/mnt/Data/pe/icons"));
    file.append(QString("/fight/head_pic/"));
    file.append(QString("pet"));
    num = QString::number(id);
    file.append(num);
    file.append(QString("_level_"));
    num = QString::number(grade);
    file.append(num);
    file.append(QString(".png"));
    return QPixmap(file);
}

void random_trigger_fight::play_pet_physical_attack_sound()
{
    if (!QPetSoundPlayer::IsIdle())
        QPetSoundPlayer::StopPlay();
    QPetSoundPlayer::PlaySound(get_pet_physical_sound_file(), true);
}

void random_trigger_select::mouseReleaseEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();
    switch (e->button()) {
    case LeftButton:
        if (show_choices) {
            if (rect_answer.contains(x, y))
                btn_answerQuestion_click();
            else if (rect_fight.contains(x, y))
                btn_fight_click();
            else if (rect_runaway.contains(x, y))
                btn_runAway_click();
        }
        break;
    }
}

void random_trigger_select::paintEvent(QPaintEvent *)
{
    if (show_choices) {
        QPainter p(this);
        p.setFont(QFont("noah", 12, 75));
        p.setPen(QColor(255, 255, 255));
        QFontMetrics fm = p.fontMetrics();
        QString s;
        int no = 1;
        int x = 10;
        int y = 158;
        if (the_FAData.v54 & 4) {
            s = "";
            rect_answer = QRect(x, y, fm.width(QString("1. 答题")), fm.height());
            s.append(QString::number(no));
            s.append(QString(". 答题"));
            p.drawText(rect_answer.x(), rect_answer.y() + fm.height(),
                       qApp->defaultCodec()->toUnicode(s));
            p.drawLine(rect_answer.x(), rect_answer.y() + fm.height(),
                       rect_answer.x() + rect_answer.width(), rect_answer.y() + fm.height());
            no++;
            y += fm.height();
        }
        if (the_FAData.v54 & 2) {
            s = "";
            rect_fight = QRect(x, y, fm.width(QString("1. 战斗")), fm.height());
            s.append(QString::number(no));
            s.append(QString(". 战斗"));
            p.drawText(rect_fight.x(), rect_fight.y() + fm.height(),
                       qApp->defaultCodec()->toUnicode(s));
            p.drawLine(rect_fight.x(), rect_fight.y() + fm.height(),
                       rect_fight.x() + rect_fight.width(), rect_fight.y() + fm.height());
            no++;
            y += fm.height();
        }
        if (the_FAData.v54 & 1) {
            s = "";
            rect_runaway = QRect(x, y, fm.width(QString("1. 逃跑")), fm.height());
            s.append(QString::number(no));
            s.append(QString(". 逃跑"));
            p.drawText(rect_runaway.x(), rect_runaway.y() + fm.height(),
                       qApp->defaultCodec()->toUnicode(s));
            p.drawLine(rect_runaway.x(), rect_runaway.y() + fm.height(),
                       rect_runaway.x() + rect_runaway.width(), rect_runaway.y() + fm.height());
        }
    }
}

void random_trigger_select::btn_runAway_click()
{
    bool ok = false;
    int chance = (pet->grade - the_FAData.v00) * 5 + 50;
    int r = rand() % 100;
    printf("\n**PET**  runaway opportunity = %d%\n", chance);
    printf("\n**PET**  random data = %d\n", r);
    printf("\n**PET**  monster level = %d\n", the_FAData.v00);
    if (r < chance)
        ok = true;
    if (ok) {
        emit FightAnswerSignal(the_FAData.v54, false, the_FAData.v58);
        int energy = pet->energy;
        pet->energy_add_percent(-0.03f, true);
        QString s("扣除体力 ");
        s.append(QString::number(energy - pet->energy));
        QStringList list;
        list.append(qApp->defaultCodec()->toUnicode("逃跑成功 !"));
        list.append(qApp->defaultCodec()->toUnicode(s));
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             110, 120, QFont("noah", 12, 75),
                                             QColor(255, 255, 255), list, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
        box->show();
        delete this;
    } else {
        QStringList list(qApp->defaultCodec()->toUnicode("想逃跑，没那么容易!"));
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             86, 120, QFont("noah", 12, 75),
                                             QColor(255, 255, 255), list, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
        box->show();
        rect_runaway.setWidth(0);
        the_FAData.v54 &= ~1;
        update();
    }
}

void random_trigger_answer::paintEvent(QPaintEvent *e)
{
    if (show_choices) {
        QRect r;
        r = e->rect();
        QPainter p(this);
        p.setFont(QFont("noah", 12, 75));
        p.setPen(QColor(255, 255, 255));
        QFontMetrics fm = p.fontMetrics();
        rect_a = QRect(10, 157, fm.width(question[1]), fm.height());
        p.drawText(rect_a.x(), rect_a.y() + fm.height(),
                   qApp->defaultCodec()->toUnicode(question[1]));
        rect_b = QRect(10, 176, fm.width(question[2]), fm.height());
        p.drawText(rect_b.x(), rect_b.y() + fm.height(),
                   qApp->defaultCodec()->toUnicode(question[2]));
        rect_c = QRect(10, 195, fm.width(question[3]), fm.height());
        p.drawText(rect_c.x(), rect_c.y() + fm.height(),
                   qApp->defaultCodec()->toUnicode(question[3]));
        p.end();
    }
}

random_trigger_prize::~random_trigger_prize()
{
}

void random_trigger_prize::paintEvent(QPaintEvent *)
{
    if (show_result) {
        QPainter p(this);
        p.setFont(QFont("noah", 12, 75));
        p.setPen(QColor(255, 255, 255));
        p.drawText(15, 180, qApp->defaultCodec()->toUnicode(result));
        p.end();
    }
}

void random_trigger_answer::get_question(QStringList &q)
{
    FILE *fp;
    int pos;
    std::list<unsigned int>::iterator it;
    QString line;
#ifndef __mips__
    if (question_list.size() == 0)
        return;
#endif
    unsigned int index = rand() % question_list.size();
    printf("\n**PET**  question index = %d !\n", index);
    it = question_list.begin();
    for (; (int)index > 0; index--)
        it++;
    pos = *it;
    char buf[1024];
    if ((fp = fopen(NOAH_PATH_C( "/mnt/Data/pe/question.txt" ), "r")) != NULL) {
        fseek(fp, pos, SEEK_SET);
        for (int i = 0; i < 5; i++) {
            if (read_line(fp, buf, 1000) != 0)
                break;
            q[i] = buf;
        }
    }
}

void random_trigger_answer::mouseReleaseEvent(QMouseEvent *e)
{
    QString sel;
    int x = e->x();
    int y = e->y();
    switch (e->button()) {
    case LeftButton:
        if (show_choices) {
            if (rect_a.contains(x, y))
                sel = "[A]";
            else if (rect_b.contains(x, y))
                sel = "[B]";
            else if (rect_c.contains(x, y))
                sel = "[C]";
            if (!sel.isEmpty()) {
                printf("\n**PET**  select is = %s\n", sel.data());
                printf("\n**PET**  right is = %s\n", question[4].data());
                if (question[4].compare(sel) == 0) {
                    random_trigger_prize *w = new random_trigger_prize(monster_id);
                    w->show();
                } else {
                    random_trigger_punish *w = new random_trigger_punish(monster_id);
                    w->show();
                }
                delete this;
            }
        }
        break;
    }
}

void random_trigger_prize::dialog_scroll_end()
{
    int n;
    switch (the_FAData.v54) {
    case 4:
        n = the_FAData.v34;
        if (the_FAData.v34 != 0) {
            switch (the_FAData.v30) {
            case 1:
                result.append(QString("金币 + "));
                result.append(QString::number(n));
                pet->money_add(n);
                break;
            case 2:
                result.append(QString("经验 + "));
                result.append(QString::number(n));
                pet->experience_add(n);
                break;
            case 3:
                n = (pet->temper + n > pet->temper_max) ? pet->temper_max - pet->temper : n;
                result.append(QString("心情 + "));
                result.append(QString::number(n));
                pet->temper_add(n);
                break;
            case 4:
                n = (pet->cleanness + n > pet->cleanness_max) ? pet->cleanness_max - pet->cleanness
                                                              : n;
                result.append(QString("清洁 + "));
                result.append(QString::number(n));
                pet->cleanness_add(n);
                break;
            case 5:
                n = (pet->energy + n > pet->energy_max) ? pet->energy_max - pet->energy : n;
                result.append(QString("体力 + "));
                result.append(QString::number(n));
                pet->energy_add(n);
                break;
            case 6:
                n = (pet->hunger > pet->hunger_max) ? 0 : n;
                result.append(QString("饥饿 + "));
                result.append(QString::number(n));
                pet->hunger_add(n);
                break;
            case 7:
                n = (pet->friendly + n > pet->friendly_max) ? pet->friendly_max - pet->friendly
                                                            : n;
                result.append(QString("亲密 + "));
                result.append(QString::number(n));
                pet->friendly_add(n);
                break;
            case 8:
                result.append(QString("智力 + "));
                result.append(QString::number(n));
                pet->intelligence_add(n);
                break;
            case 9:
                result.append(QString("魅力 + "));
                result.append(QString::number(n));
                pet->charm_add(n);
                break;
            case 10:
                result.append(QString("武力 + "));
                result.append(QString::number(n));
                pet->force_add(n);
                break;
            }
        }
        break;
    case 2:
        result.append(QString("金币 + "));
        result.append(QString::number(the_FAData.v28));
        pet->money_add(the_FAData.v28);
        if (the_FAData.v2c > 0) {
            result.append(QString(", "));
            result.append(res_pack->getResName(the_FAData.v2c));
            result.append(QString("+ 1 "));
            reSave->ress_add(the_FAData.v2c, 1, 1);
        }
        break;
    }
    if (!result.isEmpty()) {
        text_view->hide();
        show_result = true;
        update(0, 160, 320, 80);
    } else {
        emit FightAnswerSignal(the_FAData.v54, true, the_FAData.v58);
        delete this;
    }
}

random_trigger_select::random_trigger_select(QPetFightAnswerData *fa, QScreenWindows *screen)
    : QWidget(0, 0, NOAH_BELOW_FLAGS)
{
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(this)
    the_MapItemID = 0;
    the_screen_window = screen;
    show_choices = false;
    the_FAData = *fa;
    printf("\n**PET**  FAData->ID =  %d\n", fa->v04);
    printf("\n**PET**  FAData->SelecAAr =  0x%x\n", fa->v54);
    printf("\n**PET**  FAData->lstAction.count() =  %d\n", fa->l50.count());
    printf("\n**PET**  FAData->Afterwar_Money =  %d\n", fa->v28);
    printf("\n**PET**  FAData->Afterwar_Lost =  %d\n", fa->v2c);
    printf("\n**PET**  FAData->Afteranswer_Rewards =  %d\n", fa->v30);
    printf("\n**PET**  FAData->Afteranswer_count =  %d\n", fa->v34);
    printf("\n**PET**  FAData->fallWar_Rewards =  %d\n", fa->v3c);
    printf("\n**PET**  FAData->fallWar_count =  %d\n", fa->v40);
    fight_can_runaway = (the_FAData.v54 & 1) ? 1 : 0;
    QWidget *active = qApp->activeWindow();
    QPixmap back = QPixmap::grabWindow(active->winId(), NOAH_SCREEN_X(active),
                                         NOAH_SCREEN_Y(active), 320, 240);
    monster_id = rand() % 10;
    monster_id = monster_id + 1;
    printf("\n**PET**  monster id =  %d\n", monster_id);
    QPainter p(&back);
    QPixmap monster = monster_pixmap(&the_FAData, monster_id);
    p.drawPixmap(0, 0, monster, 0, 60);
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 151, qApp->defaultCodec()->toUnicode(the_FAData.s08));
    p.end();
    setBackgroundPixmap(back);
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode(the_FAData.s48),
                               10, 157, 280, 76, false, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
    connect(this, SIGNAL(FightAnswerSignal(int, bool, int)), the_screen_window,
            SLOT(FightAnswerSlot(int, bool, int)));
}

QPixmap random_trigger_fight::get_monster_head_pixmap()
{
    QString file;
    file.append(QString("/mnt/Data/pe/icons/"));
    file.append(the_FAData.s20);
    file.append(QString(".png"));
    return QPixmap(file);
}

random_trigger_answer::~random_trigger_answer()
{
    printf("\n**PET**  pet's hunger value - 1%% !!\n");
    pet->hunger_add_percent(-0.01f);
    pet->cleanness_add(-1);
}

void random_trigger_fight::monster_strength_growup()
{
    monster_strength += monster_strength_up_speed;
    if (monster_strength >= monster_strength_max) {
        pet_timer->stop();
        monster_timer->stop();
        monster_strength = monster_strength_max;
        monster_frame = 0;
        monster_attacking = true;
        if (!attack_timer->isActive()) {
            attack_timer->start(100);
            play_monster_attack_sound();
        }
    }
    disp_monster_strength_bar(NULL);
}

void random_trigger_fight::botton_show()
{
    buttons_shown = true;
    painter->drawPixmap(30, 169, QPixmap(QString("/mnt/Data/pe/icons/fight_ring.png")));
    painter->drawPixmap(btn_physical_x, btn_physical_y,
                        QPixmap(QString("/mnt/Data/pe/icons/btn_origin_random_trigger_fight_physical.png")));
    painter->drawPixmap(btn_magic_x, btn_magic_y,
                        QPixmap(QString("/mnt/Data/pe/icons/btn_origin_random_trigger_fight_magic.png")));
    painter->drawPixmap(btn_runaway_x, btn_runaway_y,
                        QPixmap(QString("/mnt/Data/pe/icons/btn_origin_random_trigger_fight_runaway.png")));
}

void random_trigger_punish::paintEvent(QPaintEvent *)
{
    if (show_result) {
        QPainter p(this);
        p.setFont(QFont("noah", 12, 75));
        p.setPen(QColor(255, 255, 255));
        p.drawText(15, 180, qApp->defaultCodec()->toUnicode(result));
        p.end();
    }
}

void random_trigger_fight::pet_physical_attack_pic_load(int id, int grade, int frames)
{
    QString num;
    grade--;
    grade /= 5;
    grade++;
    for (int i = 0; i < frames; i++) {
        QString *file = new QString;
        file->append(QString("/mnt/Data/pe/icons/fight/"));
        file->append(QString("pet"));
        num = QString::number(id);
        file->append(num);
        file->append(QString("-"));
        num = QString::number(grade);
        file->append(num);
        file->append(QString("-1-"));
        num = QString::number(i + 1);
        file->append(num);
        file->append(QString(".png"));
        pet_physical_pics.push_back(file);
    }
}

random_trigger_prize::random_trigger_prize(int)
    : QWidget(0, 0, NOAH_BELOW_FLAGS)
{
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(this)
    show_result = false;
    QWidget *active = qApp->activeWindow();
    QPixmap back = QPixmap::grabWindow(active->winId(), NOAH_SCREEN_X(active),
                                         NOAH_SCREEN_Y(active), 320, 240);
    QPainter p(&back);
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 151, qApp->defaultCodec()->toUnicode(the_FAData.s08));
    setBackgroundPixmap(back);
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode("小小年纪,厉害啊!接着,这是你应得的奖励!"),
                               10, 157, 280, 76, false, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
    connect(this, SIGNAL(FightAnswerSignal(int, bool, int)),
            random_trigger_select::the_screen_window, SLOT(FightAnswerSlot(int, bool, int)));
}

void random_trigger_fight::pet_magic_attack_pic_load(int id, int grade, int frames)
{
    QString num;
    grade--;
    grade /= 5;
    grade++;
    for (int i = 0; i < frames; i++) {
        QString *file = new QString;
        file->append(QString("/mnt/Data/pe/icons/fight/"));
        file->append(QString("pet"));
        num = QString::number(id);
        file->append(num);
        file->append(QString("-"));
        num = QString::number(grade);
        file->append(num);
        file->append(QString("-2-"));
        num = QString::number(i + 1);
        file->append(num);
        file->append(QString(".png"));
        pet_magic_pics.push_back(file);
    }
}

void random_trigger_select::btn_fight_click()
{
    the_FAData.v54 = 2;
    fight_win = new random_trigger_fight(&the_FAData, monster_id);
    fight_win->show();
    delete this;
}

void random_trigger_fight::button_hide()
{
    buttons_shown = false;
    painter->drawPixmap(0, 140, scene_buf, 0, 90, 115, 100);
}

QPixmap random_trigger_select::monster_pixmap(QPetFightAnswerData *fa, int)
{
    QString num;
    QString file;
    QPixmap pix;
    file.append(QString("/mnt/Data/pe/icons/"));
    file.append(QString(fa->l50[0].ascii()));
    file.append(QString(".png"));
    pix = QPixmap(file);
    return pix;
}

void random_trigger_select::dialog_scroll_end()
{
    text_view->hide();
    update(0, 150, 320, 90);
    show_choices = true;
}

void random_trigger_answer::dialog_scroll_end()
{
    text_view->hide();
    update(0, 150, 320, 100);
    show_choices = true;
}

random_trigger_punish::random_trigger_punish(int)
    : QWidget(0, 0, NOAH_BELOW_FLAGS)
{
    setGeometry(0, 0, 320, 240);
    NOAH_VIEW_BELOW(this)
    show_result = false;
    QWidget *active = qApp->activeWindow();
    QPixmap back = QPixmap::grabWindow(active->winId(), NOAH_SCREEN_X(active),
                                         NOAH_SCREEN_Y(active), 320, 240);
    QPainter p(&back);
    QPixmap dialog(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    p.drawPixmap(0, 0, dialog);
    p.setFont(QFont("noah", 12, 50));
    p.setPen(QColor(255, 255, 255));
    p.drawText(22, 151, qApp->defaultCodec()->toUnicode(the_FAData.s08));
    setBackgroundPixmap(back);
    text_view = new myTextView(this, QPixmap(), true,
                               qApp->defaultCodec()->toUnicode("哼,花拳绣腿一个,回去继续修炼吧 !"),
                               10, 157, 280, 76, false, QFont("noah", 12, 75),
                               QColor(255, 255, 255));
    connect(text_view, SIGNAL(scroll_end()), this, SLOT(dialog_scroll_end()));
    next_tip = new next_page_tip(this, 290, 210, "/mnt/Data/pe/icons/btn_origin_dialog_next.png",
                                 "/mnt/Data/pe/icons/btn_press_dialog_next.png");
    connect(this, SIGNAL(FightAnswerSignal(int, bool, int)),
            random_trigger_select::the_screen_window, SLOT(FightAnswerSlot(int, bool, int)));
}

void random_trigger_punish::dialog_scroll_end()
{
    int n = the_FAData.v40;
    if (n < 0)
        n = -n;
    switch (the_FAData.v54) {
    case 2:
    case 4:
        if (n != 0) {
            switch (the_FAData.v3c) {
            case 1:
                n = QMIN(pet->money, n);
                result.append(QString("金币 - "));
                result.append(QString::number(n));
                pet->money_add(-n);
                break;
            case 2:
                n = QMIN(pet->experience, n);
                result.append(QString("经验 - "));
                result.append(QString::number(n));
                pet->experience_add(-n);
                break;
            case 3:
                n = QMIN(n, pet->temper - pet->temper_min);
                result.append(QString("心情 - "));
                result.append(QString::number(n));
                pet->temper_add(-n);
                break;
            case 4:
                n = QMIN(n, pet->cleanness - pet->cleanness_min);
                result.append(QString("清洁 - "));
                result.append(QString::number(n));
                pet->cleanness_add(-n);
                break;
            case 5:
                n = QMIN(n, pet->energy - pet->energy_min);
                result.append(QString("体力 - "));
                result.append(QString::number(n));
                pet->energy_add(-n);
                break;
            case 6:
                n = QMIN(n, pet->hunger - pet->hunger_min);
                result.append(QString("饥饿 - "));
                result.append(QString::number(n));
                pet->hunger_add(-n);
                break;
            case 7:
                n = QMIN(n, pet->friendly - pet->friendly_min);
                result.append(QString("亲密 - "));
                result.append(QString::number(n));
                pet->friendly_add(-n);
                break;
            case 8:
                n = QMIN(pet->intelligence, n);
                result.append(QString("智力 - "));
                result.append(QString::number(n));
                pet->intelligence_add(-n);
                break;
            case 9:
                n = QMIN(pet->charm, n);
                result.append(QString("魅力 - "));
                result.append(QString::number(n));
                pet->charm_add(-n);
                break;
            case 10:
                n = QMIN(pet->force, n);
                result.append(QString("武力 - "));
                result.append(QString::number(n));
                pet->force_add(-n);
                break;
            }
        }
        break;
    }
    if (!result.isEmpty()) {
        text_view->hide();
        show_result = true;
        update(0, 160, 320, 80);
    } else {
        emit FightAnswerSignal(the_FAData.v54, false, the_FAData.v58);
        delete this;
    }
}

random_trigger_fight::random_trigger_fight(QPetFightAnswerData *fa, int monster_id)
    : QWidget(0, 0, 0)
{
    setGeometry(0, 0, 320, 240);
    first_paint = true;
    buttons_shown = false;
    setBackgroundMode(NoBackground);
    this->monster_id = monster_id;
    monster_blood_init = QMAX(fa->v1c, 1);
    monster_force = QMAX(fa->v10, 1);
    monster_intelligence = QMAX(fa->v14, 1);
    monster_charm = QMAX(fa->v0c, 1);
    monster_attacking = false;
    pet_attacking = false;
    pet_attack_kind = 0;
    pet_frame = 0;
    monster_frame = 0;
    pet_blood = pet_blood_max = pet->energy_max;
    monster_blood = monster_blood_max = monster_blood_init;
    pet_strength_max = 100;
    pet_strength = 0;
    monster_strength_max = 100;
    monster_strength = 0;
    printf("\n**PET**  ::pet->charm = %d\n", pet->charm);
    printf("\n**PET**  monster_charm = %d\n", monster_charm);
    if (pet->charm < monster_charm) {
        pet_strength_up_speed = 10;
        monster_strength_up_speed = (monster_charm - pet->charm) * 10 / monster_charm + 10;
    } else {
        monster_strength_up_speed = 10;
        pet_strength_up_speed = (pet->charm - monster_charm) * 10 / pet->charm + 10;
    }
    pet_blood_down_speed = monster_force * monster_force * 10 / pet->force / pet->charm;
    monster_blood_down_speed_physical =
        pet->force * pet->force * 10 / monster_force / monster_charm;
    monster_blood_down_speed_magic = (int)(pet->intelligence * pet->intelligence * 13.5
                                           / monster_intelligence / monster_charm);
    if (pet_blood_down_speed < 1)
        pet_blood_down_speed = 1;
    if (monster_blood_down_speed_physical < 1)
        monster_blood_down_speed_physical = 1;
    if (monster_blood_down_speed_magic < 1)
        monster_blood_down_speed_magic = 1;
    printf("\n**PET**  pet_strength_up_speed = %d\n", pet_strength_up_speed);
    printf("\n**PET**  monster_strength_up_speed = %d\n", monster_strength_up_speed);
    printf("\n**PET**  pet_blood_down_speed = %d\n", pet_blood_down_speed);
    printf("\n**PET**  monster_blood_down_speed_physical = %d\n",
           monster_blood_down_speed_physical);
    printf("\n**PET**  monster_blood_down_speed_magic = %d\n", monster_blood_down_speed_magic);
    QPixmap back(QString("/mnt/Data/pe/icons/random_trigger_fight_back.png"));
    scene_back.resize(320, 190);
    bitBlt(&scene_back, 0, 0, &back, 0, 50);
    scene_buf.resize(320, 190);
    slot_back = QPixmap(QString("/mnt/Data/pe/icons/fight_slot_back.png"));
    slot_blood = QPixmap(QString("/mnt/Data/pe/icons/fight_slot_blood.png"));
    slot_energy = QPixmap(QString("/mnt/Data/pe/icons/fight_slot_energy.png"));
    animation_frams_num_get(&the_FAData, pet->id, pet->grade, this->monster_id);
    printf("\n**PET**  pet_physcial_animation_frames_total = %d\n", pet_physical_frames);
    printf("\n**PET**  pet_magic_animation_frames_total = %d\n", pet_magic_frames);
    printf("\n**PET**  monster_animation_frames_total = %d\n", monster_frames);
    pet_physical_attack_pic_load(pet->id, pet->grade, pet_physical_frames);
    pet_magic_attack_pic_load(pet->id, pet->grade, pet_magic_frames);
    monster_attack_pic_load(&the_FAData, this->monster_id, monster_frames);
    btn_physical_x = 40;
    btn_physical_y = 158;
    btn_physical_w = 52;
    btn_physical_h = 28;
    btn_magic_x = 7;
    btn_magic_y = 196;
    btn_magic_w = 52;
    btn_magic_h = 30;
    btn_runaway_x = 92;
    btn_runaway_y = 196;
    btn_runaway_w = 26;
    btn_runaway_h = 30;
    pet_timer = new QTimer(this);
    connect(pet_timer, SIGNAL(timeout()), this, SLOT(pet_strength_growup()));
    pet_timer->start(400);
    monster_timer = new QTimer(this);
    connect(monster_timer, SIGNAL(timeout()), this, SLOT(monster_strength_growup()));
    monster_timer->start(400);
    attack_timer = new QTimer(this);
    connect(attack_timer, SIGNAL(timeout()), this, SLOT(attack_timerOut()));
    painter = new QPainter(this);
    painter->setFont(QFont("noah", 12, 50));
    painter->setPen(QColor(255, 255, 255));
    scene_painter = new QPainter(&scene_buf);
    scene_painter->drawPixmap(0, 0, scene_back);
    scene_painter->drawPixmap(0, 0, get_animation_pixmap(pet_physical_pics, 0), 0, 50);
    connect(this, SIGNAL(FightAnswerSignal(int, bool, int)),
            random_trigger_select::the_screen_window, SLOT(FightAnswerSlot(int, bool, int)));
}

random_trigger_fight::~random_trigger_fight()
{
    painter->end();
    delete painter;
    scene_painter->end();
    delete scene_painter;
    printf("\n**PET**  pet's hunger value - 1%% !!\n");
    pet->hunger_add_percent(-0.01f);
    pet->cleanness_add(-1);
}

void random_trigger_fight::paintEvent(QPaintEvent *)
{
    if (first_paint) {
        first_paint = false;
        QPixmap back(QString("/mnt/Data/pe/icons/random_trigger_fight_back.png"));
        painter->drawPixmap(0, 0, back);
        disp_pet_blood_bar(NULL);
        disp_monster_blood_bar(NULL);
        disp_pet_strength_bar(NULL);
        disp_monster_strength_bar(NULL);
        painter->drawPixmap(0, 0, get_pet_head_pixmap());
        painter->drawPixmap(275, 0, get_monster_head_pixmap());
        QPixmap pix;
        pix = get_animation_pixmap(pet_physical_pics, 0);
        painter->drawPixmap(0, 0, pix);
        pix = get_animation_pixmap(monster_pics, 0);
        painter->drawPixmap(0, 0, pix);
    } else {
        QPainter p;
        QPixmap back(QString("/mnt/Data/pe/icons/random_trigger_fight_back.png"));
        p.begin(&back);
        disp_pet_blood_bar(&p);
        disp_monster_blood_bar(&p);
        disp_pet_strength_bar(&p);
        disp_monster_strength_bar(&p);
        p.drawPixmap(0, 0, get_pet_head_pixmap());
        p.drawPixmap(275, 0, get_monster_head_pixmap());
        QPixmap pix;
        pix = get_animation_pixmap(pet_physical_pics, 0);
        p.drawPixmap(0, 0, pix);
        pix = get_animation_pixmap(monster_pics, 0);
        p.drawPixmap(0, 0, pix);
        painter->drawPixmap(0, 0, back);
        if (buttons_shown)
            botton_show();
    }
}

void random_trigger_fight::animation_frams_num_get(QPetFightAnswerData *fa, int id, int grade,
                                                  int monster_id)
{
    QString num;
    QString monster_tag;
    QString physical_tag;
    QString magic_tag;
    pet_physical_frames = 4;
    pet_magic_frames = 4;
    monster_frames = fa->l50.count();
    monster_tag.append(QString("[monster_"));
    num = QString::number(monster_id);
    monster_tag.append(num);
    monster_tag.append(QString("]"));
    grade--;
    grade /= 5;
    grade++;
    physical_tag.append(QString("[pet"));
    num = QString::number(id);
    physical_tag.append(num);
    physical_tag.append(QString("_level_"));
    num = QString::number(grade);
    physical_tag.append(num);
    physical_tag.append(QString("_physical]"));
    magic_tag.append(QString("[pet"));
    num = QString::number(id);
    magic_tag.append(num);
    magic_tag.append(QString("_level_"));
    num = QString::number(grade);
    magic_tag.append(num);
    magic_tag.append(QString("_magic]"));
    bool ok;
    char buf[600];
    FILE *fp;
    if ((fp = fopen(NOAH_PATH_C( "/mnt/Data/pe/icons/fight/frame_info.txt" ), "r")) != NULL) {
        int n = 2;
        while (read_line(fp, buf, 500) == 0) {
            if (pet_physical_frames == 4) {
                if (strcmp(physical_tag.data(), buf) == 0) {
                    if (read_line(fp, buf, 500) == 0) {
                        num = QString(buf);
                        pet_physical_frames = num.toInt(&ok, 10);
                    }
                    n--;
                }
            }
            if (pet_magic_frames == 4) {
                if (strcmp(magic_tag.data(), buf) == 0) {
                    if (read_line(fp, buf, 500) == 0) {
                        num = QString(buf);
                        pet_magic_frames = num.toInt(&ok, 10);
                    }
                    n--;
                }
            }
            if (n <= 0) {
                fclose(fp);
                return;
            }
        }
    }
    /* Vendor quirk: also reached with fp == NULL */
#ifndef __mips__
    if (fp != NULL)
#endif
    fclose(fp);
}

void random_trigger_fight::monster_attack_pic_load(QPetFightAnswerData *fa, int, int)
{
    QString num;
    for (int i = 0; i < fa->l50.count(); i++) {
        QString *file = new QString;
        file->append(QString("/mnt/Data/pe/icons/"));
        file->append(QString(fa->l50[i].ascii()));
        file->append(QString(".png"));
        monster_pics.push_back(file);
    }
}

void random_trigger_fight::runAway_fail()
{
    pet_strength = 0;
    buttons_shown = false;
    pet_timer->start(400);
    monster_timer->start(400);
}

void random_trigger_fight::disp_pet_strength_bar(QPainter *p)
{
    int len;
    int w;
    QPainter *dst;
    int head_x, head_y, bar_x, bar_y;
    w = slot_energy.size().width();
    dst = (p == NULL) ? painter : p;
    len = pet_strength * w / pet_strength_max;
    QPixmap bar(slot_back);
    QPainter bp(&bar);
    bp.drawPixmap(4, 3, slot_energy, 0, 0, len);
    QString s;
    s = QString::number(pet_strength);
    s.append(QString("/"));
    s.append(QString::number(pet_strength_max));
    bp.setFont(QFont("noah", 12, 50));
    bp.setPen(QColor(255, 255, 255));
    bp.drawText(16, 14, s);
    head_x = 0;
    head_y = 0;
    bar_x = 34;
    bar_y = 26;
    QRect r;
    QRect head(head_x, head_y, get_pet_head_pixmap().width(), get_pet_head_pixmap().height());
    QRect area(bar_x, bar_y, bar.width(), bar.height());
    r = head.intersect(area);
    if (r.isValid())
        bp.drawPixmap(r.x() - bar_x, r.y() - bar_y, get_pet_head_pixmap(), r.x() - head_x, r.y() - head_y);
    dst->drawPixmap(bar_x, bar_y, bar);
}

void random_trigger_fight::btn_physical_attack_click()
{
    pet_strength = 0;
    disp_pet_strength_bar(NULL);
    play_pet_physical_attack_sound();
    button_hide();
    pet_frame = 0;
    pet_attack_kind = 0;
    pet_attacking = true;
    if (!attack_timer->isActive())
        attack_timer->start(100);
}

void random_trigger_select::btn_answerQuestion_click()
{
    the_FAData.v54 = 4;
    answer_question_win = new random_trigger_answer(monster_id);
    answer_question_win->show();
    delete this;
}

void random_trigger_fight::disp_monster_strength_bar(QPainter *p)
{
    int len;
    int w;
    QPainter *dst;
    int head_x, head_y, bar_x, bar_y;
    w = slot_energy.size().width();
    dst = (p == NULL) ? painter : p;
    len = monster_strength * w / monster_strength_max;
    QPixmap bar(slot_back);
    QPainter bp(&bar);
    bp.drawPixmap(w - len + 4, 3, slot_energy, 0, 0, len);
    QString s;
    s = QString::number(monster_strength);
    s.append(QString("/"));
    s.append(QString::number(monster_strength_max));
    bp.setFont(QFont("noah", 12, 50));
    bp.setPen(QColor(255, 255, 255));
    bp.drawText(36, 14, s);
    head_x = 275;
    head_y = 0;
    bar_x = 169;
    bar_y = 26;
    QRect r;
    QRect head(head_x, head_y, get_pet_head_pixmap().width(), get_pet_head_pixmap().height());
    QRect area(bar_x, bar_y, bar.width(), bar.height());
    r = head.intersect(area);
    if (r.isValid())
        bp.drawPixmap(r.x() - bar_x, r.y() - bar_y, get_monster_head_pixmap(), r.x() - head_x, r.y() - head_y);
    dst->drawPixmap(bar_x, bar_y, bar);
}

void random_trigger_fight::disp_pet_blood_bar(QPainter *p)
{
    int len;
    int w;
    QPainter *dst;
    int head_x, head_y, bar_x, bar_y;
    w = slot_blood.size().width();
    dst = (p == NULL) ? painter : p;
    len = pet_blood * w / pet_blood_max;
    QPixmap bar(slot_back);
    QPainter bp(&bar);
    bp.drawPixmap(4, 3, slot_blood, 0, 0, len);
    QString s("HP ");
    s.append(QString::number(pet_blood));
    s.append(QString("/"));
    s.append(QString::number(pet_blood_max));
    bp.setFont(QFont("noah", 12, 50));
    bp.setPen(QColor(255, 255, 255));
    bp.drawText(16, 14, s);
    head_x = 0;
    head_y = 0;
    bar_x = 34;
    bar_y = 7;
    QRect r;
    QRect head(head_x, head_y, get_pet_head_pixmap().width(), get_pet_head_pixmap().height());
    QRect area(bar_x, bar_y, bar.width(), bar.height());
    r = head.intersect(area);
    if (r.isValid())
        bp.drawPixmap(r.x() - bar_x, r.y() - bar_y, get_pet_head_pixmap(), r.x() - head_x, r.y() - head_y);
    dst->drawPixmap(bar_x, bar_y, bar);
}

void random_trigger_fight::disp_monster_blood_bar(QPainter *p)
{
    int len;
    int w;
    QPainter *dst;
    int head_x, head_y, bar_x, bar_y;
    w = slot_blood.size().width();
    dst = (p == NULL) ? painter : p;
    len = monster_blood * w / monster_blood_max;
    QPixmap bar(slot_back);
    QPainter bp(&bar);
    bp.drawPixmap(w - len + 4, 3, slot_blood, 0, 0, len);
    QString s;
    s = QString::number(monster_blood);
    s.append(QString("/"));
    s.append(QString::number(monster_blood_max));
    s.append(QString(" HP"));
    bp.setFont(QFont("noah", 12, 50));
    bp.setPen(QColor(255, 255, 255));
    bp.drawText(36, 14, s);
    dst->drawPixmap(275, 0, get_monster_head_pixmap());
    head_x = 275;
    head_y = 0;
    bar_x = 169;
    bar_y = 7;
    QRect r;
    QRect head(head_x, head_y, get_pet_head_pixmap().width(), get_pet_head_pixmap().height());
    QRect area(bar_x, bar_y, bar.width(), bar.height());
    r = head.intersect(area);
    if (r.isValid())
        bp.drawPixmap(r.x() - bar_x, r.y() - bar_y, get_monster_head_pixmap(), r.x() - head_x, r.y() - head_y);
    dst->drawPixmap(bar_x, bar_y, bar);
}

random_trigger_punish::~random_trigger_punish()
{
}

void random_trigger_fight::monster_die_cartoon_play_timeOut()
{
    int i;
    int step;
    int half;
    int top = 80;
    int h = 160;
    step = h / die_step;
    half = step / 2;
    if (step < 2) {
        step = 1;
        half = 1;
    }
    for (i = 0; i < die_step; i++)
        painter->drawPixmap(160, i * step + top + half, scene_back, 160,
                            i * step + top + half - 50, 160, 1);
    die_step <<= 1;
    if (die_step > 128) {
        painter->drawPixmap(160, 50, scene_back, 160, 0, 160, 190);
        random_trigger_prize *w = new random_trigger_prize(monster_id);
        w->show();
        delete this;
    }
}

QPixmap random_trigger_fight::get_animation_pixmap(std::list<QString *> &l, int n)
{
    QPixmap pix;
    std::list<QString *>::iterator *it;
    if ((it = list_node_seek(l, n)) != NULL) {
        QString *file = **it;
        pix = QPixmap(*file);
        delete it;
    }
    return pix;
}

void random_trigger_fight::btn_runAway_click()
{
    bool ok = false;
    if (fight_can_runaway) {
        int chance = (pet->grade - the_FAData.v00) * 5 + 50;
        int r = rand() % 100;
        printf("\n**PET**  runaway opportunity = %d%\n", chance);
        printf("\n**PET**  random data = %d\n", r);
        printf("\n**PET**  monster level = %d\n", the_FAData.v00);
        if (r < chance)
            ok = true;
    }
    if (ok) {
        int energy = pet->energy;
        pet->energy_add_percent(-0.03f, true);
        emit FightAnswerSignal(the_FAData.v54, false, the_FAData.v58);
        QString s("扣除体力 ");
        s.append(QString::number(energy - pet->energy));
        QStringList list;
        list.append(qApp->defaultCodec()->toUnicode("逃跑成功 !"));
        list.append(qApp->defaultCodec()->toUnicode(s));
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             110, 120, QFont("noah", 12, 75),
                                             QColor(255, 255, 255), list, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
        box->show();
        delete this;
    } else {
        QStringList list(qApp->defaultCodec()->toUnicode("想逃跑，没那么容易!"));
        myMessageBox *box = new myMessageBox(0, 0, 320, 240, "/mnt/Data/pe/icons/tip_blank.png",
                                             86, 120, QFont("noah", 12, 75),
                                             QColor(255, 255, 255), list, 229, 79, 20, 20,
                                             "/mnt/Data/pe/icons/public/btn_origin_close.png",
                                             "/mnt/Data/pe/icons/public/btn_press_close.png",
                                             0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, true);
        box->show();
        connect(box, SIGNAL(button_0_clicked()), this, SLOT(runAway_fail()));
    }
}

void random_trigger_fight::attack_timerOut()
{
    if (monster_attacking) {
        if (monster_frame < monster_frames - 1) {
            monster_frame++;
        } else {
            monster_frame = 0;
            monster_strength = 0;
            monster_attacking = false;
            pet_blood -= pet_blood_down_speed;
            if (pet_blood < 1) {
                pet_blood = 0;
                disp_pet_blood_bar(NULL);
                random_trigger_punish *w = new random_trigger_punish(monster_id);
                w->show();
                play_fail_sound();
                pet->energy_add_percent(-0.05f, true);
                delete this;
                return;
            }
            disp_pet_blood_bar(NULL);
            disp_monster_strength_bar(NULL);
        }
    }
    if (pet_attacking) {
        switch (pet_attack_kind) {
        case 0:
            if (pet_frame < pet_physical_frames - 1) {
                pet_frame++;
            } else {
                pet_frame = 0;
                pet_attacking = false;
                monster_blood -= monster_blood_down_speed_physical;
                if (monster_blood < 1) {
                    play_success_sound();
                    monster_blood = 0;
                    disp_monster_blood_bar(NULL);
                    monster_die_cartoon_play();
                    return;
                }
                disp_monster_blood_bar(NULL);
            }
            break;
        case 1:
            if (pet_frame < pet_magic_frames - 1) {
                pet_frame++;
            } else {
                pet_frame = 0;
                pet_attacking = false;
                monster_blood -= monster_blood_down_speed_magic;
                if (monster_blood < 1) {
                    play_success_sound();
                    monster_blood = 0;
                    disp_monster_blood_bar(NULL);
                    monster_die_cartoon_play();
                    return;
                }
                disp_monster_blood_bar(NULL);
            }
            break;
        default:
            pet_attacking = false;
            break;
        }
    }
    QPixmap pix;
    scene_painter->drawPixmap(0, 0, scene_back);
    switch (pet_attack_kind) {
    case 0:
        pix = get_animation_pixmap(pet_physical_pics, pet_frame);
        scene_painter->drawPixmap(0, 0, pix, 0, 50);
        break;
    case 1:
        if (pet_attacking)
            pix = get_animation_pixmap(pet_magic_pics, pet_frame);
        else
            pix = get_animation_pixmap(pet_physical_pics, pet_frame);
        scene_painter->drawPixmap(0, 0, pix, 0, 50);
        break;
    }
    pix = get_animation_pixmap(monster_pics, monster_frame);
    scene_painter->drawPixmap(0, 0, pix, 0, 50);
    pix = scene_buf;
    if (buttons_shown) {
        QPixmap btn;
        btn = QPixmap(QString("/mnt/Data/pe/icons/fight_ring.png"));
        bitBlt(&pix, 30, 119, &btn, 0, 0);
        btn = QPixmap(QString("/mnt/Data/pe/icons/btn_origin_random_trigger_fight_physical.png"));
        bitBlt(&pix, btn_physical_x, btn_physical_y - 50, &btn, 0, 0);
        btn = QPixmap(QString("/mnt/Data/pe/icons/btn_origin_random_trigger_fight_magic.png"));
        bitBlt(&pix, btn_magic_x, btn_magic_y - 50, &btn, 0, 0);
        btn = QPixmap(QString("/mnt/Data/pe/icons/btn_origin_random_trigger_fight_runaway.png"));
        bitBlt(&pix, btn_runaway_x, btn_runaway_y - 50, &btn, 0, 0);
    }
    painter->drawPixmap(0, 50, pix);
    if (!pet_attacking && !monster_attacking) {
        attack_timer->stop();
        pet_timer->start(400);
        monster_timer->start(400);
    }
}

QString random_trigger_fight::get_monster_sound_file()
{
    QString num;
    QString file;
    file.append(QString("fight_monster_"));
    num = QString::number(monster_id);
    file.append(num);
    file.append(QString(".mp3"));
    return file;
}

std::list<QString *>::iterator *random_trigger_fight::list_node_seek(std::list<QString *> &l,
                                                                   int n)
{
    std::list<QString *>::iterator *it = new std::list<QString *>::iterator;
    *it = l.begin();
    while (*it != l.end()) {
        n--;
        if (n < 0)
            return it;
        (*it)++;
    }
    delete it;
    return NULL;
}

void random_trigger_fight::play_fail_sound()
{
    if (!QPetSoundPlayer::IsIdle())
        QPetSoundPlayer::StopPlay();
    QPetSoundPlayer::PlaySound(16, true);
}

void random_trigger_fight::monster_die_cartoon_play()
{
    pet_timer->stop();
    monster_timer->stop();
    attack_timer->stop();
    painter->drawPixmap(0, 50, scene_back);
    QPixmap pix;
    pix = get_animation_pixmap(pet_physical_pics, 0);
    painter->drawPixmap(0, 0, pix);
    pix = get_animation_pixmap(monster_pics, 0);
    painter->drawPixmap(0, 0, pix);
    QTimer *timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(monster_die_cartoon_play_timeOut()));
    timer->start(500);
    die_step = 2;
}

void random_trigger_fight::btn_magic_attack_click()
{
    play_pet_magic_attack_sound();
    pet_strength = 0;
    disp_pet_strength_bar(NULL);
    button_hide();
    pet_frame = 0;
    pet_attack_kind = 1;
    pet_attacking = true;
    if (!attack_timer->isActive())
        attack_timer->start(100);
}

myTextView::myTextView(QWidget *parent, QPixmap pix, bool parent_back, QString text, int x,
                       int y, int w, int h, bool flag, QFont font, QColor color)
    : QWidget(parent, 0, 0)
{
    setGeometry(x, y, w, h);
    this->font = font;
    this->color = color;
    first_paint = true;
    back = new QPixmap;
    if (!parent_back) {
        *back = pix;
    } else {
        back->resize(w, h);
        back->fill(parent, x, y);
    }
    setBackgroundPixmap(*back);
    painter = new QPainter(this);
    painter->setFont(font);
    painter->setPen(color);
    QFontMetrics fm = painter->fontMetrics();
    line_height = fm.height();
    geo_x = x;
    geo_y = y;
    geo_w = w;
    geo_h = h;
    val_c4 = 2;
    line_spacing = 0;
    margin = 5;
    page_lines = height() / (line_height + line_spacing);
    top_line = 0;
    this->flag = flag;
    text_load(text);
    painter->end();
}

void random_trigger_fight::play_monster_attack_sound()
{
    if (!QPetSoundPlayer::IsIdle())
        QPetSoundPlayer::StopPlay();
    QPetSoundPlayer::PlaySound(get_monster_sound_file(), true);
}

myTextView::~myTextView()
{
    delete painter;
    delete back;
}

void random_trigger_answer::unused_func()
{
}

void random_trigger_fight::play_pet_magic_attack_sound()
{
    if (!QPetSoundPlayer::IsIdle())
        QPetSoundPlayer::StopPlay();
    QPetSoundPlayer::PlaySound(get_pet_magic_sound_file(), true);
}

void myTextView::text_load(QString &text)
{
    int w;
    int cw;
    uint i;
    QFontMetrics fm = painter->fontMetrics();
    QString line("");
    w = 0;
    cw = 0;
    text_ended = false;
    lines.clear();
    for (i = 0; i < text.length(); i++) {
        cw = fm.width(text.at(i));
        if (w + cw <= geo_w - margin) {
            line += text.at(i);
            w += cw;
        } else {
            lines.append(line);
            line = "";
            w = 0;
            line += text.at(i);
            w += cw;
        }
    }
    if (line.length() != 0)
        lines.append(line);
    for (i = 0; i < lines.count(); i++)
        ;
    printf("the showStringList count:%d\n", lines.count());
}

int myTextView::page_show(int line)
{
    QString s("");
    int n;
    int x = 0;
    int y = line_height;
    int i = line;
    if (line >= (int)lines.count()) {
        text_ended = true;
        printf("\n**PET**  emit text_end()\n");
        emit text_end();
        return -1;
    }
    painter->begin(this);
    painter->setPen(color);
    painter->setFont(font);
    back->isNull();
    painter->drawPixmap(0, 0, *back);
    for (n = 0; i < (int)lines.count() && n < page_lines; i++, n++) {
        s = lines[i];
        painter->drawText(x, y, s);
        y += line_height + line_spacing;
    }
    painter->end();
    if (i >= (int)lines.count()) {
        text_ended = true;
        printf("\n**PET**  emit text_end()\n");
        emit text_end();
    }
    return 0;
}

void myTextView::btn_next_click()
{
    if (text_ended) {
        printf("\n**PET**  emit scroll_end()\n");
        emit scroll_end();
    } else {
        if (top_line + page_lines < (int)lines.count()) {
            top_line += page_lines;
            page_show(top_line);
        }
    }
}

