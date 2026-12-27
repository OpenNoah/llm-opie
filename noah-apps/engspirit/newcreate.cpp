/*
 * newcreate.cpp: the new-game screens (new_create_tip, new_create_self,
 * new_create_recommend, game_property_list), the pet info list, the
 * question list and the globals pet / res_pack / reSave. Vendor TU
 * 0x5bd590..0x5cc074 (ends with the non-virtual destructor thunks); moc TU
 * 0x6ad050..0x6aef80. File name a guess. Functions are in vendor address
 * order.
 *
 * Unexported functions (never called; names ours): pet_info_list_print()
 * (0x5bdb44) and new_create_self::disp_pet_info() (0x5c60b8).
 *
 * Vendor quirks kept:
 * - nickname_load() reads up to 64 bytes into a 64-byte buffer and then
 *   writes the terminator one past its end when the file is exactly 64
 *   bytes long (longer files are cut to 63). Neither it nor
 *   info_index_file_load(), question_list_create() or disp_pet_info()
 *   closes the files it opens.
 * - pet_info_list_create() leaks the index buffer (and the half-built node)
 *   on its skip_null_flag() error returns, and the first one also skips
 *   list_free().
 * - draw_text_init() divides by font_height + line_space without a check
 *   (line_space is 3, so this is never 0).
 * - info_index_file_load() divides by its lines_per_pet argument.
 * - btn_nickname_edit() takes a nickname whose latin1() text is empty as
 *   unicode and copies it as is; otherwise it converts the latin1() bytes
 *   with the default codec ("not unicode").
 * - new_create_self's codec, info_edit and name_label are never set; only
 *   the dead disp_pet_info() uses them. paintEvent() only clears need_disp.
 */
#include <qapplication.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpainter.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qcolor.h>
#include <qpalette.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qcombobox.h>
#include <qmultilineedit.h>
#include <qdatetime.h>
#include <qpe/global.h>
#include <qpe/qcopenvelope_qws.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "newcreate.h"
#include "petrole.h"
#include "graph.h"
#include "startwin.h"
#include "respack.h"
#include "ressave.h"
#include "qtextformat.h"
#include "qpetsoundplayer.h"
#include "pecommon.h"
#include "room.h"
#include "nsrfile.h"
#include "newcreate.h"
#include <qpe/noahfileops.h>   /* empty on the device */

/* .bss 0x73ab90..0x73abb8, in definition order (g++ 4.1 lays out a TU's
 * globals in definition order; __ioinit at 0x73abb8). The object starts at
 * 0x73ab90, right after petrole's __ioinit (0x73ab80, padded to 16). */
int newcreate_unused_90;            /* 0x73ab90 never referenced; name ours */
_pet_info *info_list_top;           /* 0x73ab94 */
std::list<unsigned int> question_list;  /* 0x73ab98 */
T_smart_role *pet;                  /* 0x73aba0 */
int newcreate_unused_a4[3];         /* 0x73aba4 never referenced; name ours */
ResPack *res_pack;                  /* 0x73abb0 */
ResSave *reSave;                    /* 0x73abb4 */

void new_create_tip::list_free()
{
    _pet_info *info;

    while (info_list_top != NULL) {
        info = info_list_top;
        info_list_top = info_list_top->next;
        free(info->text_file);
        free(info->name_file);
        free(info);
    }
}

new_create_self::new_create_self()
    : QWidget(0, 0, 0)
{
    need_disp = true;
    setGeometry(0, 0, 320, 240);
    cur_info = info_list_top;
    pet_id = 1;
    QString file;
    file.append(QString("/mnt/Data/pe/icons/new_create_self_back_"));
    file.append(QString::number(pet_id));
    file.append(QString(".png"));
    printf("\n**PET**  back_pixmap = %s\n", file.data());
    QPixmap back(file);
    setBackgroundPixmap(back);

    btn_prev = new myButton(this, 0, 6, 85, 20, 42,
                            "/mnt/Data/pe/icons/btn_origin_new_create_self_prev.png",
                            "/mnt/Data/pe/icons/btn_press_new_create_self_prev.png", 0, 0,
                            "/mnt/Data/pe/icons/btn_disable_new_create_self_prev.png", false);
    connect(btn_prev, SIGNAL(clicked()), this, SLOT(btn_prev_click()));
    btn_next = new myButton(this, 0, 294, 85, 20, 42,
                            "/mnt/Data/pe/icons/btn_origin_new_create_self_next.png",
                            "/mnt/Data/pe/icons/btn_press_new_create_self_next.png", 0, 0,
                            "/mnt/Data/pe/icons/btn_disable_new_create_self_next.png", true);
    connect(btn_next, SIGNAL(clicked()), this, SLOT(btn_next_click()));
    if (cur_info->next == NULL)
        btn_next->set_enable(false);

    myButton *btn;
    btn = new myButton(this, 0, 50, 203, 62, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_self_quit.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_self_quit.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn = new myButton(this, 0, 206, 203, 62, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_self_ok.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_self_ok.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_ok()));
}

/* Skips the NUL bytes at *p (at most *len of them). Returns 0 at the next
 * text, -1 when *len runs out. */
int new_create_tip::skip_null_flag(char **p, int *len)
{
    while (*len > 0) {
        if (**p != '\0')
            return 0;
        (*p)++;
        (*len)--;
    }
    return -1;
}

void new_create_self::paintEvent(QPaintEvent *)
{
    if (need_disp)
        need_disp = false;
}

new_create_tip::~new_create_tip()
{
    painter->end();
    delete painter;
}

void new_create_recommend::comboBox_grade_change(int index)
{
    switch (index) {
    case 0:
        grade_val = 1;
        break;
    case 1:
        grade_val = 2;
        break;
    case 2:
        grade_val = 3;
        break;
    }
}

void new_create_self::btn_ok()
{
    printf("\n**PET**  pet_id  = %d\n", pet_id);
    printf("\n**PET**  vocation  = %d\n", cur_info->vocation);
    pet = new T_smart_role(false, pet_id, cur_info->vocation);
    nickname_load(pet);
    QDateTime now = QDateTime::currentDateTime();
    pet->birth_year = now.date().year();
    pet->birth_month = now.date().month();
    pet->birth_day = now.date().day();
    pet->birth_hour = now.time().hour();
    pet->birth_minute = now.time().minute();
    pet->birth_second = now.time().second();
    printf("\n**PET**  birth_month = %d\n", pet->birth_month);
    printf("\n**PET**  birth_day = %d\n", pet->birth_day);
    game_property_list *w = new game_property_list();
    w->show();
    pet_save(pet);
    delete this;
}

void new_create_recommend::comboBox_gender_change(int index)
{
    switch (index) {
    case 0:
        gender_val = 1;
        break;
    case 1:
        gender_val = 2;
        break;
    }
}

/* Builds info_list_top from info_index.txt: per pet the vocation, the age,
 * the text file and the name file. */
int new_create_tip::pet_info_list_create()
{
    int count;
    int size;
    char *p;
    _pet_info *info;
    int i;
    int n;
    char *buf;

    if ((buf = info_index_file_load(&count, &size, 4)) == NULL) {
        puts("\n**PET**  info index file load error !");
        return -1;
    }
    printf("\n**PET**  %s() pet amount = %d\n", "pet_info_list_create", count);
    p = buf;
    if (info_list_top != NULL)
        list_free();
    for (i = 0; i < count; i++) {
        if ((info = (_pet_info *)malloc(sizeof(_pet_info))) == NULL) {
            puts("\n**PET**  malloc error !");
            list_free();
            return -1;
        }
        memset(info, 0, sizeof(_pet_info));
        if (skip_null_flag(&p, &size) != 0) {
            puts("\n**PET**  skip_null_flag() error !");
            return -1;
        }
        QString s;
        bool b;
        n = strlen(p);
        s = QString(p);
        info->vocation = (T_VOCATION)s.toInt(&b);
        p += n;
        size -= n;
        if (skip_null_flag(&p, &size) != 0) {
            puts("\n**PET**  skip_null_flag() error !");
            return -1;
        }
        n = strlen(p);
        s = QString(p);
        info->age = s.toInt(&b);
        p += n;
        size -= n;
        if (skip_null_flag(&p, &size) != 0) {
            puts("\n**PET**  skip_null_flag() error !");
            return -1;
        }
        n = strlen(p);
        if ((info->text_file = (char *)malloc(n + 1)) == NULL) {
            puts("\n**PET**  malloc error !");
            free(info);
            list_free();
            return -1;
        }
        strcpy(info->text_file, p);
        p += n;
        size -= n;
        if (skip_null_flag(&p, &size) != 0) {
            puts("\n**PET**  skip_null_flag() error !");
            return -1;
        }
        n = strlen(p);
        if ((info->name_file = (char *)malloc(n + 1)) == NULL) {
            puts("\n**PET**  malloc error !");
            free(info->text_file);
            free(info);
            list_free();
            return -1;
        }
        strcpy(info->name_file, p);
        p += n;
        size -= n;
        gel_link_node_append((_gel_link_entry **)&info_list_top, (_gel_link_entry *)info);
    }
    delete [] buf;
    return 0;
}

void new_create_self::btn_quit()
{
    new_create_tip *w = new new_create_tip();
    w->show();
    delete this;
}

new_create_self::~new_create_self()
{
}

void new_create_recommend::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    case Key_Return:
        QTimer::singleShot(0, this, SLOT(btn_ok()));
        break;
    }
}

QString new_create_self::portrait_pic_load(int id)
{
    QString num;
    QString pic = "";
    pic.append(QString("pet"));
    num = QString::number(id);
    pic.append(num);
    pic.append(QString("_level_1.png"));
    printf("\n**PET**  %s(), portrait_pic = %s\n", "portrait_pic_load", pic.data());
    return pic;
}

new_create_tip::new_create_tip()
    : QWidget(0, 0, 0)
{
    is_timeOut_cause = false;
    setGeometry(0, 0, 320, 240);
    if (pet_info_list_create() != 0) {
        puts("\n**PET**  pet_info_list_create() error !");
        return;
    }
    QPixmap back(QString("/mnt/Data/pe/icons/new_create_tip_back.png"));
    setBackgroundPixmap(back);
    text_x = 20;
    text_y = 60;
    text_pixmap.resize(260, 125);
    text_pixmap.fill(this, text_x, text_y);
    text_back = QPixmap(text_pixmap);
    painter = new QPainter();
    painter->begin(&text_pixmap);
    draw_text_init();
    draw_text_to_pixmap();

    myButton *btn;
    btn = new myButton(this, 0, 19, 201, 87, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_tip_quit.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_tip_quit.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn = new myButton(this, 0, 116, 201, 87, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_self.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_self.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_bySelf()));
    btn = new myButton(this, 0, 214, 201, 87, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_recommend.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_recommend.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_recommend()));

    scroll_bar = new GraphScrollBar(this);
    scroll_bar->setGeometry(290, 60, 16, 124);
    scroll_bar->setOrientation(1);
    scroll_bar->setArrowPixmap("/mnt/Data/pe/icons/public/scrollBar_up.png", 0);
    scroll_bar->setSliderPixmap("/mnt/Data/pe/icons/public/scrollBar_slider.png");
    scroll_bar->setTrackPixmap("/mnt/Data/pe/icons/public/scrollBar_track.png", 0, 0, 0, 0, 0);
    scroll_bar->setMinValue(0);
    scroll_bar->setMaxValue(text_lines.count() - lines_per_page);
    scroll_bar->setLineStep(1);
    scroll_bar->setPageStep(lines_per_page);
    scroll_bar->setValue(0);
    connect(scroll_bar, SIGNAL(valueChanged(int)), this, SLOT(scroll_bar_value_changed(int)));

    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(auto_scroll_timerOut()));
    timer->start(1500);
    QPetSoundPlayer::RepeatPlaySound("漫画背景音乐.mp3", -1, true);
}

void new_create_recommend::comboBox_interest_change(int index)
{
    switch (index) {
    case 0:
        interest_val = 1;
        break;
    case 1:
        interest_val = 5;
        break;
    case 2:
        interest_val = 9;
        break;
    }
}

void new_create_recommend::btn_quit()
{
    new_create_tip *w = new new_create_tip();
    w->show();
    delete this;
}

void new_create_recommend::comboBox_character_change(int index)
{
    switch (index) {
    case 0:
        character_val = 1;
        break;
    case 1:
        character_val = 5;
        break;
    case 2:
        character_val = 9;
        break;
    }
}

/* Reads info_index.txt, turns its line ends into NULs. *count = number of
 * text lines / lines_per_pet, *size = buffer size. Returns the buffer
 * (new[]) or NULL. */
char *new_create_tip::info_index_file_load(int *count, int *size, int lines_per_pet)
{
    FILE *fp;
    int n;
    int i;
    char *buf;
    int len;
    char *p;

    if ((fp = fopen(NOAH_PATH_C( "/mnt/Data/pe/icons/pet_info/info_index.txt" ), "r")) == NULL) {
        puts("\n**PET**  info index file open error !");
        return NULL;
    }
    fseek(fp, 0, SEEK_END);
    if ((len = ftell(fp)) < 1)
        return NULL;
    if ((buf = new char[len + 1]) == NULL)
        return NULL;
    *size = len + 1;
    fseek(fp, 0, SEEK_SET);
    fread(buf, 1, len, fp);
    p = buf;
    *count = 1;
    p[len] = 0;
    for (i = 0; i < len; i++) {
        if (p[i] == '\r')
            p[i] = 0;
        if (p[i] == '\n')
            p[i] = 0;
    }
    for (;;) {
        if (skip_null_flag(&p, &len) == 0) {
            n = strlen(p);
            p += n;
            len -= n;
            (*count)++;
        } else {
            break;
        }
    }
    if ((*count = *count / lines_per_pet) == 0) {
        delete [] buf;
        return NULL;
    }
    return buf;
}

void new_create_tip::draw_text_init()
{
    QString text("    神秘而美丽的幻希岛，是很多精灵梦寐以求的地方。传说这里四季如春，风景如画。在这里，可以学习到一生受用的知识，可以锻炼浑身是胆的勇气，也可以结识到世界上最诚挚的友情。正因为这里的与世隔绝，岛上的小精灵们无忧无虑的生活在这里，只有智者们悄悄的守护着一个古老的预言。\n");
    text.append(QString("    艾纳雷的到来打破了这种平静。\n"));
    text.append(QString("    他自称是一位求知心切的误入者，多年来的漂泊只为了寻找传说中的智慧圣地--幻希岛。\n"));
    text.append(QString("    他的真诚打动了智慧的长者，他的彬彬有礼打动了淳朴的小精灵。于是，九幽山的旁边建起了一座幻水宫，成立了博学竞技场。艾纳雷描述的岛外世界生动而有趣，竞技场里的智慧问答和可爱小礼物也让小精灵们兴致盎然。\n"));
    text.append(QString("    意外出现在一个清晨，小精灵们像往常一样来到博学竞技场玩耍。答错了问题的时候，并没有像往常一样得到纠正，两边忽然冒出来的虫兵在他们来不及反抗的时候就将小精灵们囚禁了起来。并且强迫他们为幻水宫修建水晶塔。\n"));
    text.append(QString("    当第37个小精灵被关起来的时候，终于惊动了岛主拉温德。他带着大智者瑞希尔和大力士雷伊斯来到幻水宫和艾纳雷理论，并且要他离开幻希岛。\n"));
    text.append(QString("    面对幻希岛的长者们，艾纳雷撕去了往日温和有礼的面具，只是冷笑了数声，以小精灵们的安全为要挟，提出以决斗的方式来解决这件事情。\n"));
    text.append(QString("    长者们被逼无奈之下答应了这个要求，他们有绝对的信心赢得艾纳雷，救出自己的子民和孩子。但艾纳雷的深藏不露反而使他们节节溃败，最终，除了大智者瑞希尔被虫兵逼的退守绿雪森林，岛主拉温德和大力士雷伊斯反而败给了艾纳雷并且被囚禁。\n"));
    text.append(QString("    这对于幻希岛来说，不啻于一场惊天动地的灾变，艾纳雷带来的虫兵开始逐步占领幻希岛。以幻水宫为基地，九幽山、魔幻沼泽、艾泽湖，陆续落入虫兵的掌握。就连大智者瑞希尔带领幸存的小精灵们坚守的绿雪森林，也开始遭到攻击。\n"));
    text.append(QString("    树枝被折断\n"));
    text.append(QString("    叶片已经干枯\n"));
    text.append(QString("    水晶碎屑一样飘落\n"));
    text.append(QString("    浑沌而苦涩的湖水\n"));
    text.append(QString("    扼住精灵的喉咙\n"));
    text.append(QString("    高塔冰一样黯淡\n"));
    text.append(QString("    撕咬精灵的天空\n"));
    text.append(QString("    没有云朵的雪白\n"));
    text.append(QString("    湖水丢却了她的温润\n"));
    text.append(QString("    一如被折断的翅膀\n"));
    text.append(QString("    在死去前躺下\n"));
    text.append(QString("    血，无声的呜咽\n"));
    text.append(QString("    森林，无力的啜泣\n"));
    text.append(QString("    魔虫岛岛主之子艾纳雷的诡计入侵实现了千百年前的预言，神谕的开启近在眼前。\n"));
    text.append(QString("    大智者瑞希尔一边指挥众精灵抗击虫兵，一边燃起祭祀的火焰。蓝色的火焰中浮现出的是三位英雄的样子：\n"));
    text.append(QString("    岛主拉温德的儿子嘟嘟卡、大力士雷伊斯的侄子艾普伦、来自神秘国度的精灵鸟后裔薇小朵。\n"));
    text.append(QString("    负载了全族安危的三位小英雄踏上了讨伐艾纳雷，拯救幻希岛的旅程。\n"));
    text.append(QString("    艾泽湖的虫兵首领是代勒，艾纳雷手下的一名悍将。原本澄净的湖水在虫兵占领后变得浑浊不堪，原本居住在湖中的精灵也消失殆尽，只剩下变异的生物。\n"));
    text.append(QString("    嘟嘟卡是一位天生的王者。他统帅的天赋让他带领着小精灵们溜进艾泽湖，成功的击败了代勒，污浊的湖水开始渐渐的透明。杂草丛生的湖边，孕育精灵的铃兰花悄悄的吐出了嫩芽。\n"));
    text.append(QString("    魔幻沼泽，作为英雄们旅程的第二站，原本静谧安详的地方如今充斥了各种虫兵，变得阴森而恐怖。\n"));
    text.append(QString("    薇小朵对整个幻希岛的地形熟悉无比，艾普伦力大无穷，潮水般的虫兵无法阻挡计谋和勇气并存的队伍前进的脚步。沼泽的安宁在逐渐恢复。\n"));
    text.append(QString("    最后一站就是九幽山，山上的幻水宫是艾纳雷的大本营和根据地。那里囚禁着岛主拉温德和大力士雷伊斯，还有很多受到艾纳雷压迫的小精灵们。九幽山的地势险峻，峭壁高陡，给幻水宫形成了天然的屏障，要想突破相当的困难。\n"));
    text.append(QString("    继续前进还是返回等待援助？\n"));
    text.append(QString("    小英雄们选择了前者。\n"));
    text.append(QString("    拯救家园是深刻在他们生命中的责任而不是命运。只有打败了艾纳雷，才能救出亲人和朋友……\n"));
    text.append(QString("    在曾经的磨练中，小精灵们看到了朋友和自己的成长，学会了包容、理解、坚强、帮助，拥有了更多的智慧和力量。同样的理想和希望让他们有了更大的决定和勇气来拯救幻希岛，尽自己最大的努力保护原本美丽、和平的家园……\n"));

    painter->setFont(QFont(QString("noah"), 12, 50));
    painter->setPen(QColor(255, 255, 0));
    QTextFormat::StringToStringList(qApp->defaultCodec()->toUnicode((const char *)text),
                                    text_lines, text_pixmap.width(), "noah", 12);
    printf("\n**PET**  text total lines = %d\n", text_lines.count());
    QFontMetrics fm = painter->fontMetrics();
    text_height = text_pixmap.height();
    font_height = fm.height();
    printf("\n**PET**  font height = %d\n", font_height);
    line_space = 3;
    top_line = 0;
    first_y = font_height;
    scroll_step = 1;
    lines_per_page = text_height / (font_height + line_space);
    printf("\n**PET**  lines per page = %d\n", lines_per_page);
    at_end = false;
}

void new_create_tip::draw_text_to_pixmap()
{
    QString line = "";
    int y = first_y;
    int i = top_line;

    painter->drawPixmap(0, 0, text_back);
    at_end = false;
    while (y < text_height + font_height) {
        if (i >= text_lines.count()) {
            at_end = true;
            timer->stop();
            break;
        }
        line = text_lines[i];
        painter->drawText(0, y, line);
        i++;
        y += line_space;
        y += font_height;
    }
    QPainter p(this);
    p.drawPixmap(text_x, text_y, text_pixmap);
    p.end();
}

void new_create_tip::mousePressEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();

    switch (e->button()) {
    case LeftButton:
        puts("\n**PET**  mouse press !");
        if (timer->isActive()) {
            if (x >= text_x && x < text_x + text_pixmap.width()
                && y >= text_y && y < text_y + text_pixmap.height())
                timer->stop();
        } else {
            timer->start(140);
        }
        break;
    }
}

void new_create_tip::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Up:
        if (top_line > scroll_bar->minValue()) {
            top_line--;
            printf("Set Value:%d\n", top_line);
            scroll_bar->setValue(top_line);
        }
        break;
    case Key_Down:
        if (top_line < scroll_bar->maxValue()) {
            top_line++;
            printf("Set Value:%d\n", top_line);
            scroll_bar->setValue(top_line);
        }
        break;
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    }
}

/* never called (name from its message): the pet's name, portrait and
 * description */
void new_create_self::disp_pet_info()
{
    QPainter p(this);
    char path[260];
    char name[60];
    FILE *fp;
    int len;
    char *buf;

    strcpy(path, "/mnt/Data/pe/icons");
    strcat(path, "/pet_info/");
    strcat(path, cur_info->name_file);
    if ((fp = fopen(NOAH_PATH_C( path ), "r")) == NULL) {
        printf("\n**PET** %s(), file open error !\n", "disp_pet_info");
        return;
    }
    if (read_line(fp, name, 50) == 0)
        name_label->setText(codec->toUnicode(name));

    QString pic;
    pic = portrait_pic_load(pet_id);
    strcpy(path, "/mnt/Data/pe/icons");
    strcat(path, "/portrait/");
    strcat(path, pic.data());
    QPixmap portrait((QString(path)));
    QPixmap back;
    back.resize(90, 120);
    back.fill(this, 45, 70);
    p.drawPixmap(45, 70, back);
    p.drawPixmap(45, 70, portrait);

    strcpy(path, "/mnt/Data/pe/icons");
    strcat(path, "/pet_info/");
    strcat(path, cur_info->text_file);
    if ((fp = fopen(NOAH_PATH_C( path ), "r")) == NULL) {
        printf("\n**PET** %s(), file open error !\n", "disp_pet_info");
        return;
    }
    fseek(fp, 0, SEEK_END);
    if ((len = ftell(fp)) < 1) {
        puts("\n**PET**  text length  = 0!");
        return;
    }
    buf = new char[len + 1];
    fseek(fp, 0, SEEK_SET);
    fread(buf, 1, len, fp);
    buf[len] = 0;
    info_edit->setText(codec->toUnicode(buf));
    delete [] buf;
}

void new_create_tip::btn_recommend()
{
    new_create_recommend *w = new new_create_recommend();
    w->show();
    delete this;
}

void new_create_self::btn_prev_click()
{
    pet_id--;
    QString file;
    file.append(QString("/mnt/Data/pe/icons/new_create_self_back_"));
    file.append(QString::number(pet_id));
    file.append(QString(".png"));
    printf("\n**PET**  back_pixmap = %s\n", file.data());
    QPixmap back(file);
    setBackgroundPixmap(back);
    cur_info = cur_info->prev;
    btn_next->set_enable(true);
    if (cur_info == info_list_top)
        btn_prev->set_enable(false);
}

void new_create_self::btn_next_click()
{
    pet_id++;
    QString file;
    file.append(QString("/mnt/Data/pe/icons/new_create_self_back_"));
    file.append(QString::number(pet_id));
    file.append(QString(".png"));
    printf("\n**PET**  back_pixmap = %s\n", file.data());
    QPixmap back(file);
    setBackgroundPixmap(back);
    cur_info = cur_info->next;
    btn_prev->set_enable(true);
    if (cur_info->next == NULL)
        btn_next->set_enable(false);
}

void new_create_self::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    case Key_Left:
        if (btn_prev->is_enable())
            QTimer::singleShot(0, this, SLOT(btn_prev_click()));
        break;
    case Key_Right:
        if (btn_next->is_enable())
            QTimer::singleShot(0, this, SLOT(btn_next_click()));
        break;
    case Key_Return:
        QTimer::singleShot(0, this, SLOT(btn_ok()));
        break;
    }
}

void new_create_tip::btn_up_click()
{
    timer->stop();
    if (top_line > 0) {
        top_line--;
        first_y = font_height;
        draw_text_to_pixmap();
    }
}

new_create_recommend::~new_create_recommend()
{
}

new_create_recommend::new_create_recommend()
    : QWidget(0, 0, 0)
{
    myButton *btn;

    setGeometry(0, 0, 320, 240);
    QPixmap back(QString("/mnt/Data/pe/icons/new_create_recommend_back.png"));
    setBackgroundPixmap(back);
    QTextCodec *codec = QTextCodec::codecForName("GBK");

    grade_val = 1;
    combo_grade = new QComboBox(false, this, "");
    combo_grade->setGeometry(QRect(205, 55, 100, 22));
    combo_grade->clear();
    combo_grade->insertItem(codec->toUnicode("小学"));
    combo_grade->insertItem(codec->toUnicode("初中"));
    combo_grade->insertItem(codec->toUnicode("高中"));
    connect(combo_grade, SIGNAL(activated(int)), this, SLOT(comboBox_grade_change(int)));

    gender_val = 1;
    combo_gender = new QComboBox(false, this, "");
    combo_gender->setGeometry(QRect(205, 87, 100, 22));
    combo_gender->clear();
    combo_gender->insertItem(codec->toUnicode("女"));
    combo_gender->insertItem(codec->toUnicode("男"));
    connect(combo_gender, SIGNAL(activated(int)), this, SLOT(comboBox_gender_change(int)));

    interest_val = 1;
    combo_interest = new QComboBox(false, this, "");
    combo_interest->setGeometry(QRect(205, 119, 100, 22));
    combo_interest->clear();
    combo_interest->insertItem(codec->toUnicode("音乐/绘画"));
    combo_interest->insertItem(codec->toUnicode("读书/写作"));
    combo_interest->insertItem(codec->toUnicode("运动/逛街"));
    connect(combo_interest, SIGNAL(activated(int)), this, SLOT(comboBox_interest_change(int)));

    character_val = 1;
    combo_character = new QComboBox(false, this, "");
    combo_character->setGeometry(QRect(205, 151, 100, 22));
    combo_character->clear();
    combo_character->insertItem(codec->toUnicode("安静/细心"));
    combo_character->insertItem(codec->toUnicode("聪明/热情"));
    combo_character->insertItem(codec->toUnicode("独立/果断"));
    connect(combo_character, SIGNAL(activated(int)), this, SLOT(comboBox_character_change(int)));

    btn = new myButton(this, 0, 50, 202, 65, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_self_quit.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_self_quit.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn = new myButton(this, 0, 206, 202, 65, 26,
                       "/mnt/Data/pe/icons/btn_origin_new_create_recommend_ok.png",
                       "/mnt/Data/pe/icons/btn_press_new_create_recommend_ok.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_ok()));
}

void new_create_recommend::btn_ok()
{
    int sum = grade_val + gender_val + interest_val + character_val;
    int id;
    _pet_info *info;

    printf("\n**PET**  grade_val = %d \n", grade_val);
    printf("\n**PET**  gender_val = %d \n", gender_val);
    printf("\n**PET**  interest_val = %d \n", interest_val);
    printf("\n**PET**  character_val = %d \n", character_val);
    if (sum < 11)
        id = 1;
    else if (sum < 19)
        id = 2;
    else
        id = 3;
    if ((info = (_pet_info *)gel_link_seek((_gel_link_entry *)info_list_top, id - 1)) == NULL) {
        puts("\n**PET**  info list seek error !");
        return;
    }
    printf("\n**PET**  pet id = %d\n", id);
    pet = new T_smart_role(false, id, info->vocation);
    nickname_load(pet);
    QDateTime now = QDateTime::currentDateTime();
    pet->birth_year = now.date().year();
    pet->birth_month = now.date().month();
    pet->birth_day = now.date().day();
    pet->birth_hour = now.time().hour();
    pet->birth_minute = now.time().minute();
    pet->birth_second = now.time().second();
    printf("\n**PET**  birth_month = %d\n", pet->birth_month);
    printf("\n**PET**  birth_day = %d\n", pet->birth_day);
    game_property_list *w = new game_property_list();
    w->show();
    pet_save(pet);
    delete this;
}

void new_create_tip::btn_bySelf()
{
    new_create_self *w = new new_create_self();
    w->show();
    delete this;
}

game_property_list::game_property_list()
    : QWidget(0, 0, 0)
{
    myButton *btn;
    QTextCodec *codec;
    QLabel *label;
    setGeometry(0, 0, 320, 240);
    pet_id = pet->id;
    QPixmap back(QString("/mnt/Data/pe/icons/game_property_list_back.png"));
    if (!back.isNull())
        setBackgroundPixmap(back);
    codec = QTextCodec::codecForName("GBK");
    QPalette pal;
    QString nick((QChar *)pet->nickname, pet->nickname_len);

    nickname_label = new QLabel(nick, this);
    nickname_label->setGeometry(191, 25, 100, 20);
    nickname_label->setBackgroundOrigin(WindowOrigin);
    nickname_label->setBackgroundPixmap(back);
    nickname_label->setFont(QFont(QString("noah"), 12, 75));
    pal.setColor(QColorGroup::Foreground, white);
    nickname_label->setPalette(pal);

    nickname_edit = new QLineEdit(this);
    nickname_edit->setGeometry(187, 23, 90, 24);
    nickname_edit->setMaxLength(5);
    nickname_edit->hide();
    nickname_edit->setText(nick);
    nickname_edit->setDefInputMethods(0x1d, 0x10);

    QString grade = QString::number(pet->grade);
    label = new QLabel(grade, this);
    label->setGeometry(200, 56, 100, 20);
    label->setBackgroundOrigin(WindowOrigin);
    label->setBackgroundPixmap(back);
    label->setFont(QFont(QString("noah"), 12, 75));
    pal.setColor(QColorGroup::Foreground, white);
    label->setPalette(pal);

    btn = new myButton(this, 0, 279, 24, 22, 22,
                       "/mnt/Data/pe/icons/btn_origin_nickname_edit.png",
                       "/mnt/Data/pe/icons/btn_press_nickname_edit.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_nickname_edit()));
    btn = new myButton(this, 0, 18, 201, 87, 26,
                       "/mnt/Data/pe/icons/btn_origin_game_quit.png",
                       "/mnt/Data/pe/icons/btn_press_game_quit.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_quit()));
    btn = new myButton(this, 0, 116, 201, 87, 26,
                       "/mnt/Data/pe/icons/btn_origin_game_recreate.png",
                       "/mnt/Data/pe/icons/btn_press_game_recreate.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_recreate()));
    btn = new myButton(this, 0, 214, 201, 87, 26,
                       "/mnt/Data/pe/icons/btn_origin_game_start.png",
                       "/mnt/Data/pe/icons/btn_press_game_start.png", 0, 0x40, 0, true);
    connect(btn, SIGNAL(clicked()), this, SLOT(btn_start()));

    res_ready = false;
    QTimer::singleShot(0, this, SLOT(res_pack_init()));
}

game_property_list::~game_property_list()
{
    QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
}

void new_create_tip::btn_quit()
{
    T_start_win *win = new T_start_win();
    win->show();
    delete this;
}

void new_create_tip::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawPixmap(text_x, text_y, text_pixmap);
    p.end();
}

void game_property_list::paintEvent(QPaintEvent *)
{
    QString pic;
    pic = new_create_self::portrait_pic_load(pet_id);
    char path[260];
    strcpy(path, "/mnt/Data/pe/icons");
    strcat(path, "/portrait/");
    strcat(path, pic.data());
    QPixmap portrait((QString(path)));
    QPixmap back;
    back.resize(90, 120);
    back.fill(this, 45, 70);
    QPainter p(this);
    p.drawPixmap(45, 70, back);
    p.drawPixmap(45, 70, portrait);
    p.drawPixmap(188, 92, T_pet_status_tip::get_bar_pixmap(pet->hunger, pet->hunger_max));
    p.drawPixmap(188, 112, T_pet_status_tip::get_bar_pixmap(pet->cleanness, pet->cleanness_max));
    p.drawPixmap(188, 132, T_pet_status_tip::get_bar_pixmap(pet->temper, pet->temper_max));
    p.drawPixmap(188, 152, T_pet_status_tip::get_bar_pixmap(pet->health, pet->health_max));
    p.drawPixmap(188, 172, T_pet_status_tip::get_bar_pixmap(pet->friendly, pet->friendly_max));
    p.end();
}

void game_property_list::btn_nickname_edit()
{
    if (nickname_edit->isHidden()) {
        nickname_edit->show();
        nickname_edit->setFocus();
    } else {
        Global::hideInputMethod();
        QString text;
        text = nickname_edit->text();
        if (text.latin1()[0] == '\0') {
            memcpy(pet->nickname, text.unicode(), (text.length() + 1) << 1);
            pet->nickname_len = text.length();
        } else {
            puts("\n**PET**  not unicode !!!");
            QString s = qApp->defaultCodec()->toUnicode(text.latin1());
            pet->nickname_len = s.length();
            memcpy(pet->nickname, s.unicode(), (pet->nickname_len + 1) << 1);
        }
        nickname_label->setText(text);
        nickname_edit->hide();
    }
}

void game_property_list::btn_quit()
{
    if (!res_ready)
        return;
    delete res_pack;
    delete reSave;
    delete pet;
    T_start_win *win = new T_start_win();
    win->show();
    delete this;
}

void game_property_list::btn_recreate()
{
    myMessageBox *box = new myMessageBox(0, 0, 320, 240,
        "/mnt/Data/pe/icons/recreate_again.png",
        91, 153, 62, 26,
        "/mnt/Data/pe/icons/btn_origin_new_create_self_ok.png",
        "/mnt/Data/pe/icons/btn_press_new_create_self_ok.png",
        164, 153, 62, 26,
        "/mnt/Data/pe/icons/btn_origin_new_create_self_quit.png",
        "/mnt/Data/pe/icons/btn_press_new_create_self_quit.png",
        0, 0, 0, 0, 0, 0, true);
    connect(box, SIGNAL(button_0_clicked()), this, SLOT(tip_ok()));
    connect(box, SIGNAL(button_1_clicked()), this, SLOT(tip_cancel()));
    box->show();
}

void game_property_list::btn_start()
{
    if (!res_ready)
        return;
    parlor = new T_room(1, 1, 160, 80, 55, 230 - pet->walk_size.height());
    parlor->show();
    pet->set_active(true);
    delete this;
}

void new_create_tip::btn_down_click()
{
    timer->stop();
    if (!at_end) {
        top_line++;
        first_y = font_height;
        draw_text_to_pixmap();
    }
}

void game_property_list::tip_ok()
{
#ifdef NOAH_HOST_ROOTFS
    noahRemove("/Settings/pe/petData");
#else
    system(NOAH_SHELL_C( "rm /Settings/pe/petData" ));
#endif
    NsrFile *nsr = get_nsrhandle();
    nsr->reset();
#ifdef NOAH_HOST_ROOTFS
    noahRemove("/Settings/pe/homeData");
#else
    system(NOAH_SHELL_C( "rm /Settings/pe/homeData" ));
#endif
#ifdef NOAH_HOST_ROOTFS
    noahRemove("/Settings/pe/resData");
#else
    system(NOAH_SHELL_C( "rm /Settings/pe/resData" ));
#endif
#ifdef NOAH_HOST_ROOTFS
    noahRemove("/Settings/pe/armsData");
#else
    system(NOAH_SHELL_C( "rm /Settings/pe/armsData" ));
#endif
    new_create_tip *w = new new_create_tip();
    w->show();
    delete this;
}

void game_property_list::res_pack_init()
{
    res_pack = new ResPack();
    reSave = new ResSave();
    res_ready = true;
}

void game_property_list::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(btn_quit()));
        break;
    case Key_Return:
        QTimer::singleShot(0, this, SLOT(btn_start()));
        break;
    }
}

void new_create_tip::scroll_bar_value_changed(int value)
{
    printf("\n**PET**  data = %d \n", value);
    printf("\n**PET**  is_timeOut_cause = %d \n", is_timeOut_cause);
    if (is_timeOut_cause) {
        is_timeOut_cause = false;
    } else {
        timer->stop();
        top_line = value;
        first_y = font_height;
        draw_text_to_pixmap();
    }
}

/* Collects the file offset of each "[question]" section of question.txt.
 * Returns false when there is none. */
bool question_list_create()
{
    unsigned int pos = 0;
    char buf[1024];
    FILE *fp;
    int i;
    const char *tag = "[question]";

    question_list.clear();
    if ((fp = fopen(NOAH_PATH_C( "/mnt/Data/pe/question.txt" ), "r")) == NULL) {
        printf("\n**PET** %s file open error !\n", "/mnt/Data/pe/question.txt");
        return 0;
    }
    while (read_line(fp, buf, 1000) == 0) {
        if (strcmp(tag, buf) == 0) {
            pos = ftell(fp);
            question_list.push_back(pos);
            for (i = 0; i < 5; i++) {
                if (read_line(fp, buf, 500) != 0)
                    break;
            }
        }
    }
    if (question_list.size() == 0)
        return 0;
    return 1;
}

void game_property_list::lzwtest_timerOutDone()
{
}

/* The default nickname of role's pet kind, from its name file. */
void nickname_load(T_smart_role *role)
{
    _pet_info *info;

    role->nickname_len = 0;
    if ((info = (_pet_info *)gel_link_seek((_gel_link_entry *)info_list_top, role->id - 1)) == NULL) {
        puts("\n**PET**  info list seek error !");
    } else if (info->name_file != NULL) {
        QString file;
        file.append(QString("/mnt/Data/pe/icons"));
        file.append(QString("/pet_info/"));
        file.append(QString(info->name_file));
        FILE *fp;
        if ((fp = fopen(NOAH_PATH_C( file.data() ), "r")) != NULL) {
            int len;
            fseek(fp, 0, SEEK_END);
            if ((len = ftell(fp)) > 0) {
                char name[64];
                fseek(fp, 0, SEEK_SET);
                /* Vendor quirk: 64 stays 64, so name[64] = 0 overflows */
#ifdef __mips__
                if (len > sizeof(name))
#else
                if (len >= (int)sizeof(name))
#endif
                    len = sizeof(name) - 1;
                fread(name, 1, len, fp);
                name[len] = 0;
                QString s = qApp->defaultCodec()->toUnicode(name);
                role->nickname_len = s.length();
                memcpy(role->nickname, s.unicode(), (role->nickname_len + 1) << 1);
            }
        } else {
            puts("\n**PET**  file open error !");
        }
    }
}

/* never called (name ours) */
void pet_info_list_print()
{
    _pet_info *info;

    info = info_list_top;
    while (info != NULL) {
        printf("\n**PET** vocation : %d\n", info->vocation);
        printf("\n**PET** age : %d\n", info->age);
        printf("\n**PET** text_file : %s\n", info->text_file);
        printf("\n**PET** name_file : %s\n", info->name_file);
        info = info->next;
    }
}

void game_property_list::tip_cancel()
{
}

void new_create_tip::auto_scroll_timerOut()
{
    timer->changeInterval(140);
    first_y -= scroll_step;
    if (first_y < 1) {
        top_line++;
        is_timeOut_cause = true;
        printf("Set Value:%d\n", top_line);
        scroll_bar->setValue(top_line);
        first_y = font_height + line_space - scroll_step;
    } else {
        first_y -= scroll_step;
    }
    draw_text_to_pixmap();
}
