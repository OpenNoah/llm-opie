/*
 * wqwindows.cpp: the word-queue windows (vendor TU 0x6552a0..0x67a8e0).
 * Function order follows the vendor's addresses (each function is tagged
 * with its vendor address).
 *
 * Vendor quirks kept:
 * - HornorRoomWnd never fills its flag shelf (flag_num stays 0).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qpe/qcopenvelope_qws.h>

#include "wqwindows.h"
#include "graph.h"
#include "wordqueue.h"
#include "nsrfile.h"
#include "lsrfile.h"
#include "petrole.h"
#include "wordgamewnd.h"
#include "startwin.h"
#include "prov_u33to39.h"

static HornorRoomExe *hornor_room;

/* @0x6552a0 */
void NsrSelectLibWnd::destroyMe()
{
    delete this;
}

/* @0x655308 */
void ContestSelectLessonWnd::destroyMe()
{
    delete this;
}

/* @0x655370 */
void ContestSelectLessonWnd::setDifficulty(int d)
{
    difficulty = d;
}

/* @0x6553a8 */
void ContestSelectLessonWnd::setSubmode(int m)
{
    submode = m;
}

/* @0x6553e0 */
void StudySelectGradeWnd::destroyMe()
{
    delete this;
}

/* @0x655448 */
void StudySelectGradeWnd::selectedGrade(GraphListViewItem *item, int, int)
{
    /* The vendor keeps a test of item with an empty body (beqz to the next
       instruction); our gcc folds the empty block away. */
    if (item != NULL) {
    }
}

/* @0x655488 */
void StudySelectLessonWnd::destroyMe()
{
    delete this;
}

/* @0x6554f0 */
void StudyEditWordWnd::destroyMe()
{
    delete this;
}

/* @0x655558 */
void ReviewSelectPnumWnd::destroyMe()
{
    delete this;
}

/* @0x6555c0 */
void ReviewSelectLessonWnd::destroyMe()
{
    delete this;
}

/* @0x655628 */
void ReviewSelectLessonWnd::paintEvent(QPaintEvent *)
{
}

/* @0x655650 */
void ReviewSelectLessonWnd::changeDefaultLib()
{
}

/* @0x655674 */
void ReviewSelectLessonWnd::selectedLesson(GraphListViewItem *, int, int)
{
}

/* @0x6556a4 */
void WordQueueContestRecordWnd::destroyMe()
{
    delete this;
}

/* @0x65570c */
void WordCardWnd::destroyMe()
{
    delete this;
}

/* @0x655774 */
void HornorRoomWnd::setBtnStatus()
{
    int last;

    if (first > 0)
        back_btn->setEnabled(true);
    else
        back_btn->setEnabled(false);
    last = 0;
    if (last < flag_num)
        last = flag_num;
    if (last < cup_num)
        last = cup_num;
    if (last < medal_num)
        last = medal_num;
    last = last - 3;
    if (last < 0)
        last = 0;
    if (first < last)
        forward_btn->setEnabled(true);
    else
        forward_btn->setEnabled(false);
}

/* @0x6559c0 */
void HornorRoomWnd::destroyWnd()
{
    delete this;
}

/* @0x655b98 */
void HornorRoomExe::reshow()
{
    if (wnd != NULL) {
        wnd->show();
        wnd->raise();
    }
}

/* @0x655c54 */
void HornorRoomExe::out()
{
    hornor_room = 0;
    puts("Out.");
}

/* @0x655cbc */
void WordQueueSchoolRecordWnd::destroyMe()
{
    puts("Record Wnd destroyed.");
    delete this;
}

/* @0x655d50 */
HornorRoomExe::~HornorRoomExe()
{
}

/* @0x655f24 */
HornorRoomItemWnd::~HornorRoomItemWnd()
{
}

/* @0x656140 */
ReviewSelectLessonWnd::~ReviewSelectLessonWnd()
{
    delete mark;
}

/* @0x656464 */
void WordCardWnd::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.drawPixmap(0, 0, bg);
    if (page != 7) {
        p.drawText(12, 41, 295, 168, WordBreak | AlignTop | AlignLeft, text);
    } else {
        int x = (320 - pic.width()) / 2;
        int y = (240 - pic.height()) / 2;
        p.drawPixmap(x, y, pic);
    }
}

/* @0x656670 */
void ContestSelectLessonWnd::paintEvent(QPaintEvent *)
{
    int x;
    int y;
    QPainter p(this);

    y = 63;
    if (difficulty == 0)
        x = 91;
    else if (difficulty == 1)
        x = 166;
    else
        x = 239;
    p.drawPixmap(x, y, mark);
    y = 88;
    if (submode == 0)
        x = 91;
    else
        x = 201;
    p.drawPixmap(x, y, mark);
}

/* @0x656820 */
ReviewSelectPnumWnd::~ReviewSelectPnumWnd()
{
    delete buffer;
}

/* @0x656d30 */
StudyEditWordWnd::~StudyEditWordWnd()
{
}

/* @0x657024 */
StudySelectLessonWnd::~StudySelectLessonWnd()
{
}

/* @0x657318 */
StudySelectGradeWnd::~StudySelectGradeWnd()
{
}

/* @0x657678 */
ContestSelectLessonWnd::~ContestSelectLessonWnd()
{
}

/* @0x65796c */
HornorRoomItemWnd::HornorRoomItemWnd(QPixmap &pix, QString &text, QWidget *parent,
                                     const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    QPixmap bg(res.getIdContent(0x3c));
    QPainter p(&bg);
    int x = (74 - pix.width()) / 2 + 2;
    int y = (80 - pix.height()) / 2 + 1;
    p.drawPixmap(x, y, pix);
    p.drawText(77, 1, 241, 78, WordBreak | AlignVCenter | AlignLeft, text);
    setGeometry(0, 0, bg.width(), bg.height());
    p.end();
    setBackgroundPixmap(bg);
}

/* @0x657fc4 */
bool HornorRoomWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QWidget::event(e);
}

/* @0x658120 */
bool WordCardWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QDialog::event(e);
}

/* @0x65827c */
bool ReviewSelectLessonWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QWidget::event(e);
}

/* @0x6583d8 */
bool StudyEditWordWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QWidget::event(e);
}

/* @0x658534 */
bool StudySelectLessonWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QWidget::event(e);
}

/* @0x658690 */
bool StudySelectGradeWnd::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate)
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    return QWidget::event(e);
}

/* @0x6587ec */
void HornorRoomWnd::drawMedal(QPainter &p)
{
    int start;
    int last;
    int i;
    int n;
    int cw;
    int hh;
    int x;
    int y;

    if (medal_num > 0) {
        last = medal_num - 3;
        if (last < 0)
            last = 0;
        if (last < first)
            start = last;
        else
            start = first;
        medal_first = start;
        n = medal_num - start;
        if (n > 3)
            n = 3;
        medal_shown = n;
        cw = 228 / n;
        hh = 71;
        y = (hh - medals[0].height()) / 2 + hh * 2 + 1;
        for (i = 0; i < n; i++) {
            x = i * cw + 88;
            x += (cw - medals[start + i].width()) / 2;
            p.drawPixmap(x, y, medals[start + i]);
        }
    }
}

/* @0x658af0 */
void HornorRoomWnd::drawCup(QPainter &p)
{
    int start;
    int last;
    int i;
    int n;
    int cw;
    int hh;
    int x;
    int y;

    if (cup_num > 0) {
        last = cup_num - 3;
        if (last < 0)
            last = 0;
        if (last < first)
            start = last;
        else
            start = first;
        cup_first = start;
        n = cup_num - start;
        if (n > 3)
            n = 3;
        cup_shown = n;
        cw = 228 / n;
        hh = 71;
        y = (hh - cups[0].height()) / 2 + hh + 1;
        for (i = 0; i < n; i++) {
            x = i * cw + 88;
            x += (cw - cups[start + i].width()) / 2;
            p.drawPixmap(x, y, cups[start + i]);
        }
    }
}

/* @0x658df0 */
void HornorRoomWnd::drawFlag(QPainter &p)
{
    int start;
    int last;
    int i;
    int n;
    int cw;
    int x;
    int y;

    last = flag_num - 3;
    if (last < 0)
        last = 0;
    if (flag_num > 0) {
        if (last < first)
            start = last;
        else
            start = first;
        n = flag_num - start;
        if (n > 3)
            n = 3;
        cw = 228 / n;
        y = (71 - flags[0].height()) / 2 + 1;
        for (i = 0; i < n; i++) {
            x = i * cw + 88;
            x += (cw - flags[start + i].width()) / 2;
            p.drawPixmap(x, y, flags[start + i]);
        }
    }
}

/* @0x6590b4 */
void HornorRoomWnd::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    drawFlag(p);
    drawCup(p);
    drawMedal(p);
}

/* @0x65919c */
void HornorRoomWnd::mouseReleaseEvent(QMouseEvent *e)
{
    QPixmap pix;
    int i;
    int x;
    int y;
    int px;
    int py;
    int w;
    int h;
    int cw;
    int hh;

    x = e->x();
    y = e->y();
    if (x > 87 && x < 316 && y > 0 && y < 214) {
        switch ((y * 3 - 3) / 213) {
        default:
            return;
        case 0:
            break;
        case 1:
            i = (x - 88) * cup_shown / 228;
            if (i < cup_shown) {
                pix = cups[cup_first + i];
                w = pix.width();
                h = pix.height();
                cw = 228 / cup_shown;
                px = cw * i + (cw - w) / 2 + 88;
                hh = 71;
                py = (hh - h) / 2 + 72;
                if (x >= px && x < px + w && y >= py && y < py + h) {
                    if (item)
                        delete item;
                    item = new HornorRoomItemWnd(pix, cup_texts[cup_first + i], this, 0,
                                                 WType_TopLevel | WStyle_Customize);
                    item->show();
                    return;
                }
            }
            break;
        case 2:
            i = (x - 88) * medal_shown / 228;
            if (i < medal_shown) {
                pix = medals[medal_first + i];
                w = pix.width();
                h = pix.height();
                cw = 228 / medal_shown;
                px = cw * i + (cw - w) / 2 + 88;
                hh = 71;
                py = (hh - h) / 2 + 143;
                if (x >= px && x < px + w && y >= py && y < py + h) {
                    if (item)
                        delete item;
                    item = new HornorRoomItemWnd(pix, medal_texts[medal_first + i], this, 0,
                                                 WType_TopLevel | WStyle_Customize);
                    item->show();
                    return;
                }
            }
            break;
        }
    }
    if (item != NULL) {
        delete item;
        item = 0;
    }
}

/* @0x659a60 */
void WordCardWnd::ok_cb()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659ac8 */
void WordQueueSchoolRecordWnd::back()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659b30 */
void WordQueueContestRecordWnd::close_btn_cb()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659b98 */
bool ReviewSelectPnumWnd::event(QEvent *e)
{
    switch (e->type()) {
    case QEvent::KeyPress: {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            return true;
        break;
    }
    case QEvent::KeyRelease: {
        QKeyEvent *ke = (QKeyEvent *)e;
        int k = ke->key();
        if (k == Key_Escape) {
            QTimer::singleShot(0, this, SLOT(cancelSelect()));
            return true;
        }
        break;
    }
    case QEvent::WindowActivate:
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
        break;
    default:
        break;
    }
    return QWidget::event(e);
}

/* @0x659de8 */
void StudySelectLessonWnd::cancelSelect()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659e50 */
void StudySelectGradeWnd::cancelSelect()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659eb8 */
void ContestSelectLessonWnd::cancelSelect()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659f20 */
void NsrSelectLibWnd::abandonSelect()
{
    setResult(0);
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x659fac */
void HornorRoomWnd::forward()
{
    int last;

    last = 0;
    if (last < flag_num)
        last = flag_num;
    if (last < cup_num)
        last = cup_num;
    if (last < medal_num)
        last = medal_num;
    last = last - 3;
    if (last < 0)
        last = 0;
    if (first < last) {
        if (item != NULL) {
            delete item;
            item = 0;
        }
        first++;
        setBtnStatus();
        update();
    }
}

/* @0x65a1a0 */
void HornorRoomWnd::back()
{
    if (first > 0) {
        if (item != NULL) {
            delete item;
            item = 0;
        }
        first--;
        setBtnStatus();
        update();
    }
}

/* @0x65a2c8 */
void HornorRoomWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(destroyWnd()));
        break;
    case Key_Left:
        back();
        break;
    case Key_Right:
        forward();
        break;
    }
}

/* @0x65a3d4 */
bool WordQueueContestRecordWnd::event(QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            return true;
    } else if (e->type() == QEvent::KeyRelease) {
        QKeyEvent *ke = (QKeyEvent *)e;
        int k = ke->key();
        switch (k) {
        case Key_Escape:
            QTimer::singleShot(0, this, SLOT(destroyMe()));
            return true;
        case Key_Up:
            if (cheat) {
                exp += 100;
                update();
                break;
            }
        case Key_Down:
            if (cheat) {
                if (exp >= 100)
                    exp -= 100;
                update();
                break;
            }
        case Key_Left:
            if (cheat) {
                if (potential > 0)
                    potential--;
                update();
                break;
            }
        case Key_Right:
            if (cheat) {
                potential++;
                update();
                break;
            }
        case Key_Enter:
            if (cheat) {
                gold += 50;
                update();
                break;
            }
            if (cheat_keys[cheat_pos] == k) {
                cheat_pos++;
                if (cheat_pos >= 8) {
                    cheat = true;
                    update();
                }
            } else {
                cheat_pos = 0;
            }
            break;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    }
    return QDialog::event(e);
}

/* @0x65a944 */
void ReviewSelectPnumWnd::change_btn_icon()
{
    frame++;
    frame = frame % 17;
    update();
}

/* @0x65aa1c */
HornorRoomWnd::~HornorRoomWnd()
{
}

/* @0x65ae54 */
HornorRoomWnd::HornorRoomWnd(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    GraphPushButton *btn;
    NsrFile *nsr;
    int i;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    QPixmap bg(res.getIdContent(0x38));

    if (!bg.isNull())
        setBackgroundPixmap(bg);

    btn = new GraphPushButton(this);
    btn->setGeometry(20, 206, 62, 26);
    btn->setStatusPixmap(res, 2, 0x3d, 0x3e, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(destroyWnd()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(249, 212, 20, 20);
    btn->setStatusPixmap(res, 0, 0x39, 0x3b, 0x3a);
    connect(btn, SIGNAL(clicked()), this, SLOT(back()));
    btn->setFocusPolicy(NoFocus);
    back_btn = btn;

    btn = new GraphPushButton(this);
    btn->setGeometry(280, 212, 20, 20);
    btn->setStatusPixmap(res, 0, 0x3f, 0x41, 0x40);
    connect(btn, SIGNAL(clicked()), this, SLOT(forward()));
    btn->setFocusPolicy(NoFocus);
    forward_btn = btn;

    first = 0;
    reserved = 0;
    medal_shown = 0;
    cup_shown = medal_shown;
    nsr = get_nsrhandle();
    flag_num = 0;
    cup_num = nsr->getCupNum();
    if (cup_num > 10)
        cup_num = 10;
    medal_num = nsr->getMedalNum();
    if (medal_num > 27)
        medal_num = 27;
    int cup_pix[10] = { 0x11, 0x15, 0x17, 0x19, 0x1b, 0x1d, 0x1f, 0x21, 0x23, 0x13 };
    int cup_text[10] = { 0x12, 0x16, 0x18, 0x1a, 0x1c, 0x1e, 0x20, 0x22, 0x24, 0x14 };
    int medal_pix[27] = {
        0x42, 0x44, 0x46, 0x66, 0x68, 0x6a, 0x54, 0x56, 0x58,
        0x48, 0x4a, 0x4c, 0x6c, 0x6e, 0x70, 0x5a, 0x5c, 0x5e,
        0x4e, 0x50, 0x52, 0x72, 0x74, 0x76, 0x60, 0x62, 0x64
    };
    int medal_text[27] = {
        0x43, 0x45, 0x47, 0x67, 0x69, 0x6b, 0x55, 0x57, 0x59,
        0x49, 0x4b, 0x4d, 0x6d, 0x6f, 0x71, 0x5b, 0x5d, 0x5f,
        0x4f, 0x51, 0x53, 0x73, 0x75, 0x77, 0x61, 0x63, 0x65
    };
    for (i = 0; i < cup_num; i++) {
        cups.append(res.getIdContent(cup_pix[i]));
        cup_texts.append(res.getIdContentString(cup_text[i]));
    }
    for (i = 0; i < medal_num; i++) {
        medals.append(res.getIdContent(medal_pix[i]));
        medal_texts.append(res.getIdContentString(medal_text[i]));
    }
    item = 0;
    setBtnStatus();
    resize(320, 240);
}

/* @0x65b8e4 */
HornorRoomExe::HornorRoomExe()
    : QObject(0, 0)
{
    wnd = new HornorRoomWnd(0, 0, WType_TopLevel | WStyle_Customize);
    connect(wnd, SIGNAL(destroyed()), this, SLOT(out()));
    wnd->show();
}

/* @0x65ba40 */
void exe_EnterHornorRoom()
{
    if (hornor_room == NULL)
        hornor_room = new HornorRoomExe();
    else
        hornor_room->reshow();
}

/* @0x65c6f8 */
void ExciseResultWnd::toNext()
{
    selectResult(2);
    close();
}

/* @0x65c770 */
void ExciseResultWnd::showCard()
{
    selectResult(1);
    close();
}

/* @0x65c7e8 */
void ExciseResultWnd::redo()
{
    selectResult(0);
    close();
}

/* @0x65c860 */
ExciseResultWnd::~ExciseResultWnd()
{
    puts("####Excise Window destroyed.");
}

/* @0x65cadc */
WordCardWnd::~WordCardWnd()
{
}

/* @0x65cea8 */
NsrSelectLibWnd::~NsrSelectLibWnd()
{
}

/* @0x65d130 */
void WordCardWnd::showExampleWord()
{
    if (has_example == false || page == 6)
        return;
    text = example;
    page = 6;
    update();
}

/* @0x65d204 */
ExciseResultWnd::ExciseResultWnd(WordQueue *q, int i, int status, QWidget *parent,
                                 const char *name, WFlags f)
    : QDialog(parent, name, true, f)
{
    int x;
    int y;
    int w;
    int h;
    GraphPushButton *btn;
    char buf[68];

    queue = q;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    QPixmap bg(res.getIdContent(0x2e));
    QPainter p(&bg);
    QString str;
    w = bg.width();
    h = bg.height();
    x = (320 - w) / 2;
    y = (240 - h) / 2;
    setGeometry(x, y, w, h);
    QPixmap pix;

    pix = res.getIdContent(0x2f);
    btn = new GraphPushButton(this);
    btn->setGeometry(80, 117, pix.width(), pix.height());
    btn->setPixmap(pix);
    connect(btn, SIGNAL(clicked()), this, SLOT(showCard()));

    pix = res.getIdContent(0x2c);
    btn = new GraphPushButton(this);
    btn->setGeometry(151, 117, pix.width(), pix.height());
    btn->setPixmap(pix);
    connect(btn, SIGNAL(clicked()), this, SLOT(toNext()));

    str = tr("单词:");
    str += queue->getWord(i);
    p.drawText(10, 58, 194, 22, AlignVCenter, str);
    if (status == 1) {
        p.drawText(10, 31, 194, 22, AlignVCenter, tr("真棒！答对了"));
        sprintf(buf, "奖励:    金币+%2d    经验+%2d", queue->getGold(i), queue->getExp(i));
        p.drawText(10, 84, 234, 22, AlignVCenter, tr(buf));
        p.drawPixmap(52, 84, res.getIdContent(4));
        p.drawPixmap(140, 81, res.getIdContent(3));
    } else {
        pix = res.getIdContent(0x2d);
        btn = new GraphPushButton(this);
        btn->setGeometry(9, 117, pix.width(), pix.height());
        btn->setPixmap(pix);
        connect(btn, SIGNAL(clicked()), this, SLOT(redo()));
        p.drawText(10, 31, 194, 22, AlignVCenter, tr("真遗憾！答错了，继续加油!"));
        p.drawText(10, 84, 194, 22, AlignVCenter, tr("奖励:答错了是没有奖励的!"));
    }
    p.end();
    setBackgroundPixmap(bg);
}

/* @0x65ebcc */
void WordCardWnd::playSound()
{
    if (has_sound)
        queue->playSound(index);
}

/* @0x65ec54 */
void WordCardWnd::showWordPIC()
{
    if (has_pic == false || page == 7)
        return;
    page = 7;
    if (pic.isNull() == false) {
        update();
    } else {
        int len = 0;
        unsigned char *data = GetPicContent(queue->getWordId(index), 0, &len);
        if (data != NULL) {
            QByteArray a(len);
            memcpy(a.data(), data, len);
            free(data);
            QPixmap tmp(a);
            pic = tmp;
            update();
        }
    }
}

/* @0x65eec4 */
void WordCardWnd::showXingJinWord()
{
    if (has_xingjin == false || page == 5)
        return;
    QStringList list;
    QString s;
    int i;
    int n;
    list = queue->getXingJinWord(index);
    n = list.count();
    i = 0;
    while (true) {
        s += list[i];
        if (i >= n)
            break;
        s += '\n';
        i++;
    }
    text = s;
    page = 5;
    update();
}

/* @0x65f134 */
void WordCardWnd::showTongyinWord()
{
    if (has_tongyin == false || page == 4)
        return;
    QStringList list;
    QString s;
    int i;
    int n;
    list = queue->getTongYinWord(index);
    n = list.count();
    i = 0;
    while (true) {
        s += list[i];
        if (i >= n)
            break;
        s += '\n';
        i++;
    }
    text = s;
    page = 4;
    update();
}

/* @0x65f3a4 */
void WordCardWnd::showJinYiWord()
{
    if (has_jinyi == false || page == 3)
        return;
    QStringList list;
    QString s;
    int i;
    int n;
    list = queue->getJinYiWord(index);
    n = list.count();
    i = 0;
    while (true) {
        s += list[i];
        if (i >= n)
            break;
        s += '\n';
        i++;
    }
    text = s;
    page = 3;
    update();
}

/* @0x65f614 */
void WordCardWnd::showFanyiWord()
{
    if (has_fanyi == false || page == 2)
        return;
    QStringList list;
    QString s;
    int i;
    int n;
    list = queue->getFanYiWord(index);
    n = list.count();
    i = 0;
    while (true) {
        s += list[i];
        if (i >= n)
            break;
        s += '\n';
        i++;
    }
    text = s;
    page = 2;
    update();
}

/* @0x65f884 */
void WordCardWnd::showexplanation()
{
    if (page != 1) {
        text = queue->getExplanation(index);
        page = 1;
        update();
    }
}

/* @0x65f98c */
void WordCardWnd::create_btn_list()
{
    GraphPushButton *btn;

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showexplanation()));
    btn->setGeometry(12, 211, 37, 20);
    btn->setStatusPixmap(&bg, 12, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showFanyiWord()));
    btn->setGeometry(55, 211, 37, 20);
    btn->setStatusPixmap(&bg, 55, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setEnabled(has_fanyi);

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showJinYiWord()));
    btn->setGeometry(98, 211, 37, 20);
    btn->setStatusPixmap(&bg, 98, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setEnabled(has_jinyi);

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showTongyinWord()));
    btn->setGeometry(141, 211, 37, 20);
    btn->setStatusPixmap(&bg, 141, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setEnabled(has_tongyin);

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showXingJinWord()));
    btn->setGeometry(184, 211, 37, 20);
    btn->setStatusPixmap(&bg, 184, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setEnabled(has_xingjin);

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showExampleWord()));
    btn->setGeometry(227, 211, 37, 20);
    btn->setStatusPixmap(&bg, 227, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setEnabled(has_example);

    btn = new GraphPushButton(this);
    connect(btn, SIGNAL(clicked()), this, SLOT(showWordPIC()));
    btn->setGeometry(270, 211, 37, 20);
    btn->setStatusPixmap(&bg, 270, 211, 37, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setEnabled(has_pic);

    page = 0;
    showexplanation();
}

/* @0x6603e4 */
WordCardWnd::WordCardWnd(WordQueue *q, int i, QWidget *parent, const char *name, WFlags f)
    : QDialog(parent, name, true, f)
{
    int id;
    GraphPushButton *btn;
    CWJLWordFlags *flags;
    char *liju;
    QTextCodec *codec;

    setBackgroundMode(NoBackground);
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    bg = res.getIdContent(0xb5);
    queue = q;
    index = i;
    id = queue->getWordId(i);

    btn = new GraphPushButton(this);
    btn->setGeometry(287, 14, 23, 23);
    btn->setStatusPixmap(&bg, 287, 14, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(ok_cb()));

    QPainter p(&bg);
    p.drawText(34, 13, 243, 24, AlignVCenter | AlignLeft, queue->getWord(i) + queue->getPhon(i));
    p.end();

    flags = GetWordFlagsById(id);
    has_fanyi = false;
    has_jinyi = false;
    has_tongyin = false;
    has_xingjin = false;
    has_example = false;
    has_pic = false;
    if (flags != NULL) {
        if (flags->flags[3])
            has_fanyi = true;
        if (flags->flags[2])
            has_jinyi = true;
        if (flags->flags[5])
            has_tongyin = true;
        if (flags->flags[4])
            has_xingjin = true;
        if (flags->flags[7])
            has_pic = true;
        liju = NULL;
        liju = GetLiJu(id);
        if (liju != NULL) {
            codec = qApp->defaultCodec();
            example = codec->toUnicode(liju);
            free(liju);
            has_example = true;
        }
        free(flags);
    }
    has_sound = queue->canSound(i);

    btn = new GraphPushButton(this);
    btn->setGeometry(14, 17, 20, 20);
    btn->setStatusPixmap(&bg, 14, 17, 20, 20, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(playSound()));
    if (has_sound == false)
        btn->setEnabled(false);
    create_btn_list();
    resize(320, 240);
    if (has_sound)
        queue->playSound(i);
}

/* @0x661734 */
WordQueueSchoolRecordWnd::~WordQueueSchoolRecordWnd()
{
    free(rewards);
    pet->money_add(gold);
    pet->experience_add(exp);
    get_nsrhandle()->save();
}

/* @0x661ba8 */
void WordQueueSchoolRecordWnd::displayHelp()
{
    help_show2("[学园成绩]");
}

/* @0x661c04 */
void ReviewSelectLessonWnd::displayHelp()
{
    help_show2("[复习选课]");
}

/* @0x661c60 */
void StudySelectLessonWnd::displayHelp()
{
    help_show2("[学园选课]");
}

/* @0x661cbc */
void StudySelectGradeWnd::displayHelp()
{
    help_show2("[学园选年级]");
}

/* @0x661d18 */
void WordQueueSchoolRecordWnd::fill_list()
{
    GraphListViewItem item(2);
    WordItem *words;

    page_btn[mode]->invertOnOffPixmap();
    list->clear();
    if (mode == 0) {
        int n = queue->getWordNum();
        if (n == 0)
            return;
        words = queue->getWordsList();
        int shown = 0;
        for (int i = 0; i < n; i++) {
            if (words[i].status != 1) {
                item.fill(0, queue->getWord(i));
                list->append(item);
                shown++;
            }
        }
        if (shown > 0) {
            list->setStartLine(0);
            list->setFocusIndex(0);
        }
    } else if (mode == 1) {
        int n = queue->getWordNum();
        if (n == 0)
            return;
        words = queue->getWordsList();
        int shown = 0;
        for (int i = 0; i < n; i++) {
            if (words[i].status == 1) {
                item.fill(0, queue->getWord(i));
                list->append(item);
                shown++;
            }
        }
        if (shown > 0) {
            list->setStartLine(0);
            list->setFocusIndex(0);
        }
    } else if (mode == 2) {
        int n = queue->getSkipWordsNum();
        if (n == 0) {
            list->update();
            return;
        }
        words = queue->getSkipWordsList();
        for (int i = 0; i < n; i++) {
            item.fill(0, QString(words[i].word));
            list->append(item);
        }
        list->setStartLine(0);
        list->setFocusIndex(0);
    } else if (mode == 3) {
        int n = queue->getWordNum();
        if (n == 0)
            return;
        words = queue->getWordsList();
        int shown = 0;
        for (int i = 0; i < n; i++) {
            if (words[i].status == 1) {
                item.fill(0, queue->getWord(i));
                item.fill(1, QString::number(rewards[i].gold));
                list->append(item);
                shown++;
            }
        }
        if (shown > 0) {
            list->setStartLine(0);
            list->setFocusIndex(0);
        }
    } else {
        int n = queue->getWordNum();
        if (n == 0)
            return;
        words = queue->getWordsList();
        int shown = 0;
        for (int i = 0; i < n; i++) {
            if (words[i].status == 1) {
                item.fill(0, queue->getWord(i));
                item.fill(1, QString::number(rewards[i].exp));
                list->append(item);
                shown++;
            }
        }
        if (shown > 0) {
            list->setStartLine(0);
            list->setFocusIndex(0);
        }
    }
    list->update();
}

/* @0x662954 */
bool WordQueueSchoolRecordWnd::event(QEvent *e)
{
    switch (e->type()) {
    case QEvent::KeyPress: {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            return true;
        break;
    }
    case QEvent::KeyRelease: {
        QKeyEvent *ke = (QKeyEvent *)e;
        int k = ke->key();
        if (k == Key_Escape) {
            QTimer::singleShot(0, this, SLOT(destroyMe()));
            return true;
        }
        if (k == Key_Up) {
            page_btn[mode]->invertOnOffPixmap();
            mode--;
            if (mode < 0)
                mode = 4;
            fill_list();
        } else if (k == Key_Down) {
            page_btn[mode]->invertOnOffPixmap();
            mode++;
            if (mode > 4)
                mode = 0;
            fill_list();
        }
        break;
    }
    case QEvent::WindowActivate:
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
        break;
    default:
        break;
    }
    return QDialog::event(e);
}

/* @0x662d00 */
void WordQueueSchoolRecordWnd::change_show_content()
{
    int i;
    const QObject *s = sender();

    for (i = 0; i < 5; i++) {
        if (page_btn[i] == s)
            break;
    }
    if (i < 5 && mode != i) {
        page_btn[mode]->invertOnOffPixmap();
        mode = i;
        fill_list();
    }
}

/* @0x662e4c */
WordQueueSchoolRecordWnd::WordQueueSchoolRecordWnd(WordQueue *q, QWidget *parent,
                                                   const char *name, WFlags f)
    : QDialog(parent, name, true, f)
{
    int right;
    int wrong;
    int total_gold;
    int total_exp;
    int i;
    int n;
    int lesson;
    NsrFile *nsr;
    LsrFile *lsr;
    IdTimeInfo *info;
    bool review;
    WordItem *words;
    GraphPushButton *btn;

    nsr = get_nsrhandle();
    lsr = nsr->GetActiveLsrInfo();
    queue = q;
    lesson = queue->getLessonIndex();
    review = queue->getReviewModeFlag();
    n = queue->getWordNum();
    rewards = (WordReward *)malloc(n * 8);
    words = queue->getWordsList();
    total_gold = 0;
    right = 0;
    total_exp = 0;
    for (i = 0; i < n; i++) {
        if (words[i].status == 1) {
            info = lsr->getIdInfo(words[i].id);
            if (info->practice_num == 0)
                nsr->incSchoolWordNum();
            rewards[i].gold = lsr->calIdGold(lesson, info);
            total_gold += rewards[i].gold;
            if (info->practice_num == 0 || review) {
                rewards[i].exp = lsr->calIdExp(lesson, info, review);
                total_exp += rewards[i].exp;
                lsr->incPracticeNum(words[i].id, review);
            } else {
                rewards[i].exp = 0;
            }
            right++;
        }
    }
    nsr->increaseDayRecord(right, n, total_gold);
    wrong = n - right;

    QPixmap bg;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    switch (queue->getScene()) {
    case 4:
        bg = res.getIdContent(0x95);
        break;
    case 3:
        bg = res.getIdContent(0x8c);
        break;
    case 5:
        bg = res.getIdContent(0x98);
        break;
    }

    btn = new GraphPushButton(this);
    btn->setGeometry(293, 5, 23, 23);
    btn->setStatusPixmap(&bg, 293, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(back()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(267, 5, 23, 23);
    btn->setStatusPixmap(&bg, 267, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(displayHelp()));
    btn->setFocusPolicy(NoFocus);

    resize(320, 240);
    exp = total_exp;
    gold = total_gold;

    QString s;
    QPainter p(&bg);
    p.drawText(116, 65, 37, 20, WordBreak | AlignVCenter | AlignHCenter, s.setNum(wrong));
    p.drawText(116, 97, 37, 20, WordBreak | AlignVCenter | AlignHCenter, s.setNum(right));
    p.drawText(116, 131, 37, 20, WordBreak | AlignVCenter | AlignHCenter,
               s.setNum(queue->getSkipWordsNum()));
    p.drawText(116, 164, 37, 20, WordBreak | AlignVCenter | AlignHCenter, s.setNum(total_gold));
    p.drawText(116, 197, 37, 20, WordBreak | AlignVCenter | AlignHCenter, s.setNum(total_exp));
    p.end();
    setBackgroundPixmap(bg);

    list = new GraphListView(this);
    list->setGeometry(166, 51, 143, 179);
    list->setListBackgroundPixmap(bg, 166, 51, 143, 179);
    list->setColumnWidth(0, 100);
    list->setColumnWidth(1, 20);
    list->setVbarGeometry(123, 1, 20, 178);
    list->setVBarArrowPixmap(&bg, 289, 52, 20, 21, &bg, 289, 209, 20, 21);
    list->setVBarTrackPixmap(bg, 289, 52, 20, 178);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(22);
    list->setLineMargin(2, 0);
    list->setListMargin(2, 2);

    page_btn[0] = new GraphPushButton(this);
    page_btn[0]->setGeometry(15, 60, 94, 27);
    page_btn[0]->setFocusPolicy(NoFocus);
    page_btn[0]->setStatusPixmap(res, 2, 0x8f, 0x90, -1);
    connect(page_btn[0], SIGNAL(clicked()), this, SLOT(change_show_content()));
    page_btn[1] = new GraphPushButton(this);
    page_btn[1]->setGeometry(15, 93, 94, 27);
    page_btn[1]->setFocusPolicy(NoFocus);
    page_btn[1]->setStatusPixmap(res, 2, 0x8d, 0x8e, -1);
    connect(page_btn[1], SIGNAL(clicked()), this, SLOT(change_show_content()));
    page_btn[2] = new GraphPushButton(this);
    page_btn[2]->setGeometry(15, 127, 94, 27);
    page_btn[2]->setFocusPolicy(NoFocus);
    page_btn[2]->setStatusPixmap(res, 2, 0x96, 0x97, -1);
    connect(page_btn[2], SIGNAL(clicked()), this, SLOT(change_show_content()));
    page_btn[3] = new GraphPushButton(this);
    page_btn[3]->setGeometry(15, 160, 94, 27);
    page_btn[3]->setFocusPolicy(NoFocus);
    page_btn[3]->setStatusPixmap(res, 2, 0x93, 0x94, -1);
    connect(page_btn[3], SIGNAL(clicked()), this, SLOT(change_show_content()));
    page_btn[4] = new GraphPushButton(this);
    page_btn[4]->setGeometry(15, 193, 94, 27);
    page_btn[4]->setFocusPolicy(NoFocus);
    page_btn[4]->setStatusPixmap(res, 2, 0x91, 0x92, -1);
    connect(page_btn[4], SIGNAL(clicked()), this, SLOT(change_show_content()));
    mode = 0;
    QTimer::singleShot(0, this, SLOT(fill_list()));
}

/* @0x665f34 */
StudySelectLessonWnd::StudySelectLessonWnd(WordQueue *q, IdGroupInfo *g, QWidget *parent,
                                           const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    GraphPushButton *btn;

    queue = q;
    nsr = get_nsrhandle();
    grade = g;
    QPixmap bg;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    switch (queue->getScene()) {
    case 4:
        bg = res.getIdContent(0x9d);
        break;
    case 3:
        bg = res.getIdContent(0x9c);
        break;
    case 5:
        bg = res.getIdContent(0x9e);
        break;
    }
    setBackgroundPixmap(bg);

    btn = new GraphPushButton(this);
    btn->setGeometry(31, 206, 56, 25);
    btn->setStatusPixmap(&bg, 31, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(cancelSelect()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(291, 5, 23, 23);
    btn->setStatusPixmap(&bg, 291, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(displayHelp()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(265, 5, 23, 23);
    btn->setStatusPixmap(&bg, 265, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(changeDefaultLib()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(233, 206, 56, 25);
    btn->setStatusPixmap(&bg, 233, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(forward()));
    btn->setFocusPolicy(NoFocus);

    list = new GraphListView(this);
    list->setGeometry(11, 84, 297, 116);
    list->setListBackgroundPixmap(bg, 11, 84, 297, 116);
    connect(list, SIGNAL(clicked(GraphListViewItem* , int , int )), this,
            SLOT(selectedLesson(GraphListViewItem* , int , int )));
    list->setColumnWidth(0, 190);
    list->setColumnWidth(1, 42);
    list->setColumnWidth(2, 28);
    list->setVbarGeometry(277, 2, 20, 112);
    list->setVBarArrowPixmap(&bg, 288, 86, 20, 20, &bg, 288, 178, 20, 20);
    list->setVBarTrackPixmap(bg, 288, 86, 20, 112);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(28);
    list->setLineMargin(5, 0);
    list->setListMargin(2, 2);
    setGeometry(0, 0, 324, 244);
    busy = false;
    edit_pix = res.getIdContent(0x79);
    QTimer::singleShot(0, this, SLOT(fill_list()));
}

/* @0x667c74 */
void WordQueueContestRecordWnd::paintEvent(QPaintEvent *)
{
    if (cheat) {
        QPainter p(this);
        p.drawText(10, 30, QString("Cheat Mode: open"));
        p.drawText(10, 50, QString("Gold:") + QString::number(gold));
        p.drawText(10, 70, QString("Potential:") + QString::number(potential));
        p.drawText(10, 90, QString("Exp:") + QString::number(exp));
    }
}

/* @0x668098 */
WordQueueContestRecordWnd::~WordQueueContestRecordWnd()
{
    puts("record wnd destroyed");
    pet->money_add(gold);
    pet->potential_add(potential);
    if (cheat)
        pet->experience_add(exp);
    get_nsrhandle()->save();
}

/* @0x6685d8 */
WordQueueContestRecordWnd::WordQueueContestRecordWnd(WordQueue *q, QWidget *parent,
                                                     const char *name, WFlags f)
    : QDialog(parent, name, true, f)
{
    int n;
    int right;
    int total_gold;
    int total_potential;
    int i;
    int k;
    int lesson;
    NsrFile *nsr;
    LsrFile *lsr;
    IdTimeInfo *info;
    WordItem *words;
    int id;
    GraphPushButton *btn;

    nsr = get_nsrhandle();
    lsr = nsr->GetActiveLsrInfo();
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    QPixmap bg(320, 240);
    QPainter p(&bg);
    queue = q;
    words = queue->getWordsList();
    n = queue->getWordNum();
    lesson = queue->getLessonIndex();
    total_potential = 0;
    total_gold = 0;
    right = 0;
    for (i = 0; i < n; i++) {
        if (words[i].status == 1) {
            info = lsr->getIdInfo(words[i].id);
            k = lsr->takePotentialPoint(info);
            if (k != 0) {
                nsr->incContestWordNum();
                total_potential += k;
            }
            total_gold += lsr->calIdGold(lesson, info);
            right++;
        }
    }
    nsr->increaseDayRecord(right, n, total_gold);
    gold = total_gold;
    potential = total_potential;

    QPixmap portrait = T_pet_status_shape::getPetPortrail();
    p.fillRect(0, 0, 320, 240, QBrush(QColor(255, 248, 210)));
    p.drawPixmap((320 - portrait.width()) / 2, 110 - portrait.height() * 3 / 4, portrait);
    p.drawPixmap(0, 0, res.getIdContent(0xf));
    p.drawText(109, 115, 96, 18, SingleLine | AlignVCenter | AlignHCenter, pet->get_pet_nick_name());
    switch (NsrFile::cal_best_score(right, n)) {
    case 1:
        id = 6;
        break;
    case 2:
        id = 7;
        break;
    case 3:
        id = 8;
        break;
    case 4:
        id = 9;
        break;
    default:
        id = 10;
        break;
    }
    p.drawPixmap(4, 139, res.getIdContent(id));
    p.drawText(114, 161, 27, 20, SingleLine | AlignVCenter | AlignLeft, QString::number(n));
    p.drawText(239, 161, 27, 20, SingleLine | AlignVCenter | AlignLeft, QString::number(right));
    p.drawText(114, 182, 42, 20, SingleLine | AlignVCenter | AlignLeft, QString::number(total_gold));
    p.drawText(239, 182, 27, 20, SingleLine | AlignVCenter | AlignLeft, QString::number(total_potential));
    p.drawText(114, 203, 36, 20, SingleLine | AlignVCenter | AlignLeft,
               QString::number(right * 100 / n) + QString("%"));
    p.end();

    btn = new GraphPushButton(this);
    btn->setGeometry(283, 156, 25, 25);
    btn->setStatusPixmap(&bg, 283, 156, 25, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    btn->setFocusPolicy(NoFocus);
    connect(btn, SIGNAL(clicked()), this, SLOT(close_btn_cb()));
    resize(320, 240);
    setBackgroundPixmap(bg);
    cheat = false;
    cheat_pos = 0;
    cheat_keys[0] = cheat_keys[1] = Key_Up;
    cheat_keys[2] = cheat_keys[3] = Key_Down;
    cheat_keys[4] = cheat_keys[5] = Key_Left;
    cheat_keys[6] = cheat_keys[7] = Key_Right;
    exp = 0;
}

/* @0x66a240 */
void StudySelectGradeWnd::forward()
{
    if (busy)
        return;
    int i = list->getFoucsIndex();
    if (i >= 0) {
        busy = true;
        StudySelectLessonWnd *w = new StudySelectLessonWnd(queue, grades[i], this, 0,
                                                           WType_TopLevel | WStyle_Customize);
        queue->pushWidgetToStack(w);
        connect(w, SIGNAL(destroyed()), this, SLOT(backFromLessonWnd()));
        w->show();
    }
}

/* @0x66a410 */
void StudySelectLessonWnd::part_words_ok()
{
    queue->popWidgetFromStack();
    WordQueueFunc func = queue->getFunc();
    if (func != NULL) {
        QWidget *w = func(*queue);
        queue->pushWidgetToStack(w);
        connect(w, SIGNAL(destroyed()), this, SLOT(reselect()));
        w->reparent(this, QPoint(0, 0), true);
    }
}

/* @0x66a594 */
void ReviewSelectLessonWnd::forward()
{
    int i;
    int n;

    if (busy)
        return;
    i = list->getFoucsIndex();
    if (i >= 0) {
        LessonReviewInfo lesson;
        lesson = info->getLessonReviewInfo(i);
        info->removeLessonReviewInfo(i);
        n = lesson.getIdCount();
        queue->allocWordsMem(n);
        for (i = 0; i < n; i++)
            queue->appendId(lesson.getId(i));
        queue->setLessonIndex(lesson.getLessonIndex());
        queue->setReviewModeFlag(1);
        WordQueueFunc func = queue->getFunc();
        if (func != NULL) {
            busy = true;
            QWidget *w = func(*queue);
            queue->pushWidgetToStack(w);
            connect(w, SIGNAL(destroyed()), this, SLOT(reselect()));
            w->reparent(this, QPoint(0, 0), true);
        }
    }
}

/* @0x66a93c */
void ReviewSelectLessonWnd::cancelSelect()
{
    QTimer::singleShot(0, this, SLOT(destroyMe()));
    back();
}

/* @0x66a9bc */
void StudyEditWordWnd::invertWord(GraphListViewItem *item, int row, int)
{
    IdTimeInfo *info = lsr->getIdInfo(lesson->first_id + row);

    if (info->pad != 0) {
        info->pad = 0;
        skipped--;
        item->fill(0, on_pix);
    } else {
        info->pad = 1;
        skipped++;
        item->fill(0, off_pix);
    }
    if (skipped == lesson->id_count)
        forward_btn->setEnabled(false);
    else
        forward_btn->setEnabled(true);
    list->update();
}

/* @0x66ac00 */
void ReviewSelectLessonWnd::fill_list()
{
    int i;
    int idx;
    int n;
    IdGroupInfo *g;
    QTextCodec *codec;

    list->clear();
    GraphListViewItem item(3);
    item.fill(2, *mark);
    n = info->getLessonNum();
    LessonReviewInfo lesson;
    codec = qApp->defaultCodec();
    for (i = 0; i < n; i++) {
        lesson = info->getLessonReviewInfo(i);
        idx = lesson.getLessonIndex();
        g = lsr->getLessonInfo(idx);
        item.fill(0, codec->toUnicode(g->name + 1));
        item.fill(1, QString::number(lesson.getIdCount()));
        list->append(item);
    }
    list->setFocusIndex(0);
}

/* @0x66af90 */
void ReviewSelectLessonWnd::reselect()
{
    queue->popWidgetFromStack();
    busy = false;
    if (info->getLessonNum() == 0) {
        lesson_clear();
        QTimer::singleShot(0, this, SLOT(destroyMe()));
    } else {
        fill_list();
    }
}

/* @0x66b098 */
void ReviewSelectLessonWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(cancelSelect()));
        break;
    case Key_Up:
        list->subLine();
        break;
    case Key_Down:
        list->addLine();
        break;
    case Key_Enter:
        forward();
        break;
    }
}

/* @0x66b214 */
void StudySelectGradeWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(destroyMe()));
        break;
    case Key_Up:
        list->subLine();
        break;
    case Key_Down:
        list->addLine();
        break;
    case Key_Enter:
        forward();
        break;
    }
}

/* @0x66b390 */
ReviewSelectLessonWnd::ReviewSelectLessonWnd(WordQueue *q, LibReviewInfo &r, QWidget *parent,
                                             const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    GraphPushButton *btn;

    info = &r;
    nsr = get_nsrhandle();
    nsr->activeLib(r.getLibId());
    lsr = nsr->GetActiveLsrInfo();
    queue = q;
    QPixmap bg;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    switch (queue->getScene()) {
    case 4:
        bg = res.getIdContent(0x9d);
        break;
    case 3:
        bg = res.getIdContent(0x9c);
        break;
    case 5:
        bg = res.getIdContent(0x9e);
        break;
    }
    setBackgroundPixmap(bg);
    setGeometry(0, 0, 324, 244);

    btn = new GraphPushButton(this);
    btn->setGeometry(31, 206, 56, 25);
    btn->setStatusPixmap(&bg, 31, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(cancelSelect()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(291, 5, 23, 23);
    btn->setStatusPixmap(&bg, 291, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(displayHelp()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(265, 5, 23, 23);
    btn->setStatusPixmap(&bg, 265, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(changeDefaultLib()));
    btn->setEnabled(false);
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(233, 206, 56, 25);
    btn->setStatusPixmap(&bg, 233, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(forward()));
    btn->setFocusPolicy(NoFocus);

    list = new GraphListView(this);
    list->setGeometry(11, 84, 297, 116);
    list->setListBackgroundPixmap(bg, 11, 84, 297, 116);
    connect(list, SIGNAL(clicked(GraphListViewItem* , int , int )), this,
            SLOT(selectedLesson(GraphListViewItem* , int , int )));
    list->setColumnWidth(0, 190);
    list->setColumnWidth(1, 42);
    list->setColumnWidth(2, 28);
    list->setVbarGeometry(277, 2, 20, 112);
    list->setVBarArrowPixmap(&bg, 288, 86, 20, 20, &bg, 288, 178, 20, 20);
    list->setVBarTrackPixmap(bg, 288, 86, 20, 112);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(28);
    list->setLineMargin(5, 0);
    list->setListMargin(2, 2);
    busy = false;
    bg = res.getIdContent(0x79);
    mark = qpixmap_get_effect(bg, 1, 0, 0, -1, -1);
    fill_list();
}

/* @0x66d1f0 */
void ReviewSelectPnumWnd::backFromLessonWnd()
{
    queue->popWidgetFromStack();
    timer->start(500);
    if (report->getTotalIdCount() < 1) {
        review_over();
        QTimer::singleShot(0, this, SLOT(destroyMe()));
    } else {
        busy = false;
    }
}

/* @0x66d310 */
void ReviewSelectPnumWnd::skip()
{
    review_over();
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x66d390 */
void ReviewSelectPnumWnd::cancelSelect()
{
    back();
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x66d410 */
void ReviewSelectPnumWnd::paintEvent(QPaintEvent *)
{
    QPainter p(buffer);
    QPainter wp(this);

    p.drawPixmap(0, 0, bg);
    p.drawPixmap(frame_pos[frame * 2], frame_pos[frame * 2 + 1], frames[frame]);
    p.drawText(135, 64, 42, 16, SingleLine | AlignVCenter | AlignHCenter,
               QString::number(report->getIdCount(0)));
    p.drawText(112, 175, 42, 16, SingleLine | AlignVCenter | AlignHCenter,
               QString::number(report->getIdCount(1)));
    p.drawText(239, 185, 42, 16, SingleLine | AlignVCenter | AlignHCenter,
               QString::number(report->getIdCount(2)));
    p.drawText(251, 75, 36, 16, SingleLine | AlignVCenter | AlignRight,
               QString::number(report->getIdCount(3)));
    wp.drawPixmap(0, 0, *buffer);
}

/* @0x66d91c */
void ReviewSelectPnumWnd::mousePressEvent(QMouseEvent *e)
{
    int x = e->x();
    int y = e->y();

    timer->stop();
    if (x > 128 && x < 181 && y > 11 && y < 64) {
        frame = 0;
    } else if (x > 108 && x < 161 && y > 122 && y < 175) {
        frame = 4;
        update();
    } else if (x > 235 && x < 288 && y > 132 && y < 185) {
        frame = 8;
        update();
    } else if (x > 253 && x < 306 && y > 23 && y < 76) {
        frame = 12;
        update();
    }
}

/* @0x66dba4 */
void ReviewSelectPnumWnd::mouseReleaseEvent(QMouseEvent *e)
{
    int level = -1;

    timer->start(500);
    if (busy)
        return;
    int x = e->x();
    int y = e->y();
    if (x > 128 && x < 181 && y > 11 && y < 64)
        level = 0;
    else if (x > 108 && x < 161 && y > 122 && y < 175)
        level = 1;
    else if (x > 235 && x < 288 && y > 132 && y < 185)
        level = 2;
    else if (x > 253 && x < 306 && y > 23 && y < 76)
        level = 3;
    if (level >= 0 && report->getIdCount(level) > 0) {
        busy = true;
        timer->stop();
        QWidget *w = new ReviewSelectLessonWnd(queue, report->getLibReviewInfo(level, 0), this, 0,
                                               WType_TopLevel | WStyle_Customize);
        queue->pushWidgetToStack(w);
        connect(w, SIGNAL(back()), this, SLOT(backFromLessonWnd()));
        connect(w, SIGNAL(lesson_clear()), this, SLOT(backFromLessonWnd()));
        w->show();
    }
}

/* @0x66dfe8 */
ReviewSelectPnumWnd::ReviewSelectPnumWnd(WordQueue *q, QWidget *parent, const char *name,
                                         WFlags f)
    : QWidget(parent, name, f)
{
    GraphPushButton *btn;
    int i;

    nsr = get_nsrhandle();
    queue = q;
    report = queue->getReviewInfo();
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    bg = res.getIdContent(0x8b);
    buffer = new QPixmap(320, 240);

    btn = new GraphPushButton(this);
    btn->setGeometry(253, 204, 56, 25);
    btn->setStatusPixmap(&bg, 253, 204, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(skip()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(11, 204, 56, 25);
    btn->setStatusPixmap(&bg, 11, 204, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(cancelSelect()));
    btn->setFocusPolicy(NoFocus);

    busy = false;
    frame = 0;
    int ids[17] = {
        0x86, 0x7a, 0x7b, 0x7c, 0x87, 0x7d, 0x7e, 0x7f, 0x88,
        0x80, 0x81, 0x82, 0x89, 0x83, 0x84, 0x85, 0x8a
    };
    int pos[34] = {
        129, 12, 115, 57, 105, 82, 108, 110, 109, 123,
        156, 175, 189, 184, 220, 180, 236, 133, 278, 130,
        287, 103, 286, 75, 254, 24, 236, 27, 208, 36,
        194, 57, 171, 72
    };
    memcpy(frame_pos, pos, sizeof(pos));
    for (i = 0; i < 17; i++)
        frames[i] = res.getIdContent(ids[i]);
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(change_btn_icon()));
    timer->start(500);
    setGeometry(0, 0, 324, 244);
    setBackgroundMode(NoBackground);
}

/* @0x66eff0 */
void StudySelectLessonWnd::reselect()
{
    busy = false;
    queue->popWidgetFromStack();
    queue->clearWordList();
}

/* @0x66f088 */
void ContestSelectLessonWnd::reselect()
{
    busy = false;
    queue->clearWordList();
    queue->popWidgetFromStack();
}

/* @0x66f120 */
void StudySelectLessonWnd::forward()
{
    int i;
    int n;
    int first;
    LsrFile *lsr;
    IdGroupInfo *g;
    int j;

    if (busy)
        return;
    i = list->getFoucsIndex();
    if (i >= 0) {
        lsr = nsr->GetActiveLsrInfo();
        g = lessons[i];
        busy = true;
        first = g->first_id;
        n = g->id_count;
        queue->setReviewModeFlag(0);
        queue->setLessonIndex(lsr->wordId2LessonId(first));
        queue->clearWordList();
        queue->allocWordsMem(n);
        for (j = 0; j < n; j++)
            queue->appendId(first + j);
        WordQueueFunc func = queue->getFunc();
        if (func != NULL) {
            QWidget *w = func(*queue);
            queue->pushWidgetToStack(w);
            connect(w, SIGNAL(destroyed()), this, SLOT(reselect()));
            w->reparent(this, QPoint(0, 0), true);
        }
    }
}

/* @0x66f494 */
void StudySelectLessonWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(destroyMe()));
        break;
    case Key_Up:
        list->subLine();
        break;
    case Key_Down:
        list->addLine();
        break;
    case Key_Enter:
        forward();
        break;
    }
}

/* @0x66f610 */
void StudyEditWordWnd::forward()
{
    int i;
    IdTimeInfo *info;
    int nsel;
    int nskip;

    if (done == 0) {
        done = 1;
        queue->clearWordList();
        nsel = nskip = 0;
        for (i = 0; i < lesson->id_count; i++) {
            info = lsr->getIdInfo(lesson->first_id + i);
            if (info->pad == 0)
                nsel++;
            else
                nskip++;
        }
        queue->setReviewModeFlag(0);
        queue->setLessonIndex(lsr->wordId2LessonId(lesson->first_id));
        queue->allocWordsMem(nsel);
        queue->allocSkipWordsMem(nskip);
        for (i = 0; i < lesson->id_count; i++) {
            info = lsr->getIdInfo(lesson->first_id + i);
            if (info->pad == 0)
                queue->appendId(lesson->first_id + i);
            else
                queue->appendSkipId(lesson->first_id + i);
        }
        QTimer::singleShot(0, this, SLOT(destroyMe()));
        fill_ok();
    }
}

/* @0x66f9dc */
void StudyEditWordWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(esc_cb()));
        break;
    case Key_Up:
        list->subLine();
        break;
    case Key_Down:
        list->addLine();
        break;
    case Key_Enter:
        if (skipped != lesson->id_count)
            forward();
        break;
    }
}

/* @0x66fb84 */
void StudyEditWordWnd::fill_list()
{
    GraphListViewItem item(5);

    list->clear();
    for (int i = 0; i < lesson->id_count; i++) {
        IdTimeInfo *info = lsr->getIdInfo(lesson->first_id + i);
        if (info->pad != 0)
            item.fill(0, off_pix);
        else
            item.fill(0, on_pix);
        char *word = GetMainWordById(lesson->first_id + i);
        item.fill(1, QString(word));
        free(word);
        item.fill(2, QString::number(info->practice_num));
        item.fill(3, QString::number(lsr->calIdExp(lesson_index, info, false)));
        item.fill(4, QString::number(lsr->calIdGold(lesson_index, info)));
        list->append(item);
    }
}

/* @0x66ffdc */
StudyEditWordWnd::StudyEditWordWnd(WordQueue *q, IdGroupInfo *l, QWidget *parent,
                                   const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    int i;
    IdTimeInfo *info;
    GraphPushButton *btn;

    queue = q;
    lesson = l;
    lsr = get_nsrhandle()->GetActiveLsrInfo();
    for (i = 0; i < lesson->id_count; i++) {
        info = lsr->getIdInfo(lesson->first_id + i);
        info->pad = 0;
    }
    skipped = 0;
    QPixmap bg;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    switch (queue->getScene()) {
    case 4:
        bg = res.getIdContent(0x28);
        break;
    case 3:
        bg = res.getIdContent(0x27);
        break;
    case 5:
        bg = res.getIdContent(0x2a);
        break;
    }
    setBackgroundPixmap(bg);

    btn = new GraphPushButton(this);
    btn->setGeometry(21, 206, 56, 25);
    btn->setStatusPixmap(&bg, 21, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(esc_cb()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(95, 206, 56, 25);
    btn->setStatusPixmap(&bg, 95, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(unselect_all()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(169, 206, 56, 25);
    btn->setStatusPixmap(&bg, 169, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(select_all()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(243, 206, 56, 25);
    btn->setStatusPixmap(&bg, 243, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(forward()));
    btn->setFocusPolicy(NoFocus);
    forward_btn = btn;

    list = new GraphListView(this);
    list->setGeometry(12, 41, 296, 158);
    list->setListBackgroundPixmap(bg, 12, 41, 296, 158);
    connect(list, SIGNAL(clicked(GraphListViewItem* , int , int )), this,
            SLOT(invertWord(GraphListViewItem* , int , int )));
    list->setColumnWidth(0, 25);
    list->setColumnWidth(1, 130);
    list->setColumnWidth(2, 50);
    list->setColumnWidth(3, 40);
    list->setColumnWidth(4, 35);
    list->setVbarGeometry(276, 1, 20, 156);
    list->setVBarArrowPixmap(&bg, 288, 42, 20, 18, &bg, 288, 180, 20, 18);
    list->setVBarTrackPixmap(bg, 288, 42, 20, 156);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(25);
    list->setLineMargin(1, 0);
    list->setListMargin(1, 1);
    setGeometry(0, 0, 324, 244);
    done = 0;
    on_pix = res.getIdContent(0x29);
    off_pix = res.getIdContent(0x2b);
    lesson_index = lsr->wordId2LessonId(lesson->first_id);
    fill_list();
}

/* @0x671050 */
void StudySelectLessonWnd::selectedLesson(GraphListViewItem *item, int row, int column)
{
    if (item == NULL || busy)
        return;
    if (column != 2)
        return;
    busy = true;
    QWidget *w = new StudyEditWordWnd(queue, lessons[row], this, 0,
                                      WType_TopLevel | WStyle_Customize);
    queue->pushWidgetToStack(w);
    connect(w, SIGNAL(back()), this, SLOT(reselect()));
    connect(w, SIGNAL(fill_ok()), this, SLOT(part_words_ok()));
    w->show();
}

/* @0x6722c0 */
void StudyEditWordWnd::unselect_all()
{
    for (int i = 0; i < lesson->id_count; i++) {
        IdTimeInfo *info = lsr->getIdInfo(lesson->first_id + i);
        info->pad = 1;
        list->getItem(i)->fill(0, off_pix);
    }
    skipped = lesson->id_count;
    forward_btn->setEnabled(false);
    list->update();
}

/* @0x67247c */
void StudyEditWordWnd::select_all()
{
    for (int i = 0; i < lesson->id_count; i++) {
        IdTimeInfo *info = lsr->getIdInfo(lesson->first_id + i);
        info->pad = 0;
        list->getItem(i)->fill(0, on_pix);
    }
    skipped = 0;
    forward_btn->setEnabled(true);
    list->update();
}

/* @0x672624 */
void StudyEditWordWnd::esc_cb()
{
    back();
    QTimer::singleShot(0, this, SLOT(destroyMe()));
}

/* @0x6726a4 */
void StudySelectLessonWnd::fill_list()
{
    list->clear();
    lessons.clear();
    GraphListViewItem item(3);
    LsrFile *lsr = nsr->GetActiveLsrInfo();
    QTextCodec *codec = qApp->defaultCodec();
    for (IdGroupInfo *g = lsr->getRawChildInfo(grade); g != NULL; g = lsr->getRawBrotherInfo(g)) {
        item.fill(0, codec->toUnicode(g->name + 1));
        item.fill(1, QString::number(g->id_count));
        item.fill(2, edit_pix);
        list->append(item);
        lessons.append(g);
    }
    list->setFocusIndex(0);
}

/* @0x6729cc */
void StudySelectLessonWnd::changeDefaultLib()
{
    nsr->selectDefaultLib(true);
}

/* @0x672a34 */
void StudySelectGradeWnd::changeDefaultLib()
{
    nsr->selectDefaultLib(true);
}

/* @0x672a9c */
void StudySelectGradeWnd::fill_list()
{
    char buf[32];

    if (nsr->activeDefaultLib(true) == false)
        return;
    {
        LsrFile *lsr = nsr->GetActiveLsrInfo();
        IdGroupInfo *root = lsr->getRawRootInfo();
        int start = list->getStartLine();
        int focus = list->getFoucsIndex();
        list->clear();
        grades.clear();
        GraphListViewItem item(3);
        QTextCodec *codec = qApp->defaultCodec();
        for (IdGroupInfo *g = lsr->getRawChildInfo(root); g != NULL;
             g = lsr->getRawBrotherInfo(g)) {
            item.fill(0, codec->toUnicode(g->name + 1));
            if (g->practice[0] == g->id_count) {
                item.fill(1, done_pix);
            } else {
                sprintf(buf, "%d%%", g->practice[0] * 100 / g->id_count);
                item.fill(1, codec->toUnicode(buf));
            }
            if (g->practice[4] == g->id_count) {
                item.fill(2, master_pix);
            } else {
                sprintf(buf, "%d%%", (g->practice[0] + g->practice[1] + g->practice[2] +
                                      g->practice[3] + g->practice[4]) * 20 / g->id_count);
                item.fill(2, codec->toUnicode(buf));
            }
            list->append(item);
            grades.append(g);
        }
        if (focus < 0)
            focus = 0;
        list->setStartLine(start);
        list->setFocusIndex(focus);
    }
}

/* @0x6730c0 */
void StudySelectGradeWnd::backFromLessonWnd()
{
    queue->popWidgetFromStack();
    busy = false;
    fill_list();
}

/* @0x673148 */
StudySelectGradeWnd::StudySelectGradeWnd(WordQueue *q, QWidget *parent, const char *name,
                                         WFlags f)
    : QWidget(parent, name, f)
{
    GraphPushButton *btn;

    queue = q;
    nsr = get_nsrhandle();
    QPixmap bg;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    switch (queue->getScene()) {
    case 4:
        bg = res.getIdContent(0x9a);
        break;
    case 3:
        bg = res.getIdContent(0x99);
        break;
    case 5:
        bg = res.getIdContent(0x9b);
        break;
    }
    setBackgroundPixmap(bg);
    done_pix = res.getIdContent(2);
    master_pix = res.getIdContent(0x30);

    btn = new GraphPushButton(this);
    btn->setGeometry(31, 206, 56, 25);
    btn->setStatusPixmap(2, &bg, 31, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(cancelSelect()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(291, 5, 23, 23);
    btn->setStatusPixmap(&bg, 291, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(displayHelp()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(265, 5, 23, 23);
    btn->setStatusPixmap(&bg, 265, 5, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(changeDefaultLib()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(233, 206, 56, 25);
    btn->setStatusPixmap(&bg, 233, 206, 56, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(forward()));
    btn->setFocusPolicy(NoFocus);

    list = new GraphListView(this);
    list->setGeometry(11, 84, 297, 116);
    list->setListBackgroundPixmap(bg, 11, 84, 297, 116);
    connect(list, SIGNAL(clicked(GraphListViewItem* , int , int )), this,
            SLOT(selectedGrade(GraphListViewItem* , int , int )));
    list->setColumnWidth(0, 190);
    list->setColumnWidth(1, 42);
    list->setColumnWidth(2, 28);
    list->setVbarGeometry(277, 2, 20, 112);
    list->setVBarArrowPixmap(&bg, 288, 86, 20, 20, &bg, 288, 178, 20, 20);
    list->setVBarTrackPixmap(bg, 288, 86, 20, 112);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(28);
    list->setLineMargin(5, 0);
    list->setListMargin(2, 2);
    setGeometry(0, 0, 324, 244);
    busy = false;
    pet->energy_add_percent(-0.04f, false);
    QTimer::singleShot(0, this, SLOT(fill_list()));
}

/* @0x675010 */
ContestSelectLessonWnd::ContestSelectLessonWnd(WordQueue *q, QWidget *parent, const char *name,
                                               WFlags f)
    : QWidget(parent, name, f)
{
    int id;
    GraphPushButton *btn;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");

    switch (q->getScene()) {
    case 2:
        id = 0xc;
        break;
    case 1:
        id = 0xe;
        break;
    case 0:
        id = 0xd;
        break;
    }
    QPixmap bg(res.getIdContent(id));
    setBackgroundPixmap(bg);
    queue = q;

    btn = new GraphPushButton(this);
    btn->setGeometry(291, 4, 25, 25);
    btn->setStatusPixmap(&bg, 291, 4, 25, 25, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(cancelSelect()));
    btn->setFocusPolicy(NoFocus);

    list = new GraphListView(this);
    list->setGeometry(11, 119, 298, 110);
    connect(list, SIGNAL(clicked(GraphListViewItem*, int, int)), this,
            SLOT(selectedLesson(GraphListViewItem*, int, int)));
    list->setColumnWidth(0, 242);
    list->setColumnWidth(1, 32);
    list->setVbarGeometry(277, 2, 20, 107);
    list->setVBarArrowPixmap(&bg, 288, 121, 20, 20, &bg, 288, 208, 20, 20);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setVBarTrackPixmap(bg, 288, 119, 20, 110);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(26);
    list->setListMargin(2, 3);
    list->setLineMargin(16, 0);
    list->setListBackgroundPixmap(bg, 11, 119, 298, 110);
    mark = res.getIdContent(0xb);
    setGeometry(0, 0, 324, 244);
    nsr = get_nsrhandle();
    QTimer::singleShot(0, this, SLOT(filllist()));
    busy = false;
    pet->energy_add_percent(-0.04f, false);
}

/* @0x6762a0 */
void ContestSelectLessonWnd::generateWordQueue(int i)
{
    LsrFile *lsr;
    int j;
    int n;
    int first;
    IdTimeInfo *info;
    IdGroupInfo *g;

    if (busy)
        return;
    {
        busy = true;
        lsr = nsr->GetActiveLsrInfo();
        if (lsr != NULL) {
            g = lsr->getLessonInfo(lessons[i]);
            n = g->id_count;
            first = g->first_id;
            queue->clearWordList();
            queue->allocWordsMem(n);
            queue->setDifficulty(difficulty);
            queue->setSubMode(submode);
            queue->setLessonIndex(lessons[i]);
            for (j = 0; j < n; j++) {
                info = lsr->getIdInfo(first + j);
                if (submode == 0) {
                    if (info->practice_num != 0)
                        queue->appendId(first + j);
                } else {
                    queue->appendId(first + j);
                }
            }
            WordQueueFunc func = 0;
            switch (queue->getScene()) {
            case 2:
                func = exeBalance;
                break;
            case 1:
                func = exe_swimgame;
                break;
            case 0:
                func = exe_shotgame;
                break;
            }
            if (func != NULL) {
                QWidget *w = func(*queue);
                queue->pushWidgetToStack(w);
                connect(w, SIGNAL(destroyed()), this, SLOT(reselect()));
                w->reparent(this, QPoint(0, 0), true);
            }
        }
    }
}

/* @0x676768 */
void ContestSelectLessonWnd::keyReleaseEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        QTimer::singleShot(0, this, SLOT(destroyMe()));
        break;
    case Key_Up:
        list->subLine();
        break;
    case Key_Down:
        list->addLine();
        break;
    case Key_Enter: {
        int i = list->getFoucsIndex();
        if (i >= 0)
            generateWordQueue(i);
        break;
    }
    }
}

/* @0x676924 */
void ContestSelectLessonWnd::selectedLesson(GraphListViewItem *item, int row, int)
{
    if (item == NULL || busy)
        return;
    generateWordQueue(row);
}

/* @0x6769b8 */
void ContestSelectLessonWnd::filllist()
{
    LsrFile *lsr;
    int n;
    QTextCodec *codec;
    char *s;
    int k;
    IdGroupInfo *g;
    int i;

    lsr = nsr->GetActiveLsrInfo();
    if (lsr == NULL) {
        if (nsr->activeDefaultLib(true) == false)
            return;
        lsr = nsr->GetActiveLsrInfo();
    }
    list->clear();
    lessons.clear();
    n = lsr->getLessonCount();
    codec = qApp->defaultCodec();
    GraphListViewItem item(2);
    for (i = 0; i < n; i++) {
        g = lsr->getLessonInfo(i);
        if (submode == 0) {
            k = g->practice[0];
            if (k > 0) {
                s = rindex(g->name, '/');
                if (s != NULL) {
                    s++;
                    item.fill(0, codec->toUnicode(s));
                    item.fill(1, QString::number(k));
                    list->append(item);
                    lessons.append(i);
                }
            }
        } else {
            s = rindex(g->name, '/');
            if (s != NULL) {
                s++;
                item.fill(0, codec->toUnicode(s));
                item.fill(1, QString::number(g->id_count));
                list->append(item);
                lessons.append(i);
            }
        }
    }
    list->setFocusIndex(0);
    list->update();
}

/* @0x676f50 */
bool ContestSelectLessonWnd::event(QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        QMouseEvent *me = (QMouseEvent *)e;
        int x = me->x();
        int y = me->y();
        if (y > 62 && y < 79) {
            if (x > 90 && x < 159) {
                difficulty = 0;
                update();
            } else if (x > 165 && x < 234) {
                difficulty = 1;
                update();
            } else if (x > 238 && x < 307) {
                difficulty = 2;
                update();
            }
        } else if (y > 87 && y < 106) {
            if (x > 90 && x < 186) {
                submode = 0;
                filllist();
                update();
            } else if (x > 200 && x < 296) {
                submode = 1;
                filllist();
                update();
            }
        }
    } else if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    }
    return QWidget::event(e);
}

/* @0x677360 */
void NsrSelectLibWnd::set_default_lib(GraphListViewItem *, int row, int)
{
    if (path != NULL)
        strcpy(path, libs[row].path);
    setResult(1);
    QTimer::singleShot(10, this, SLOT(destroyMe()));
}

/* @0x67746c
 * Not identical (90 diff lines, C1 and C2): the vendor keeps ok and r at the
 * top of the frame (sp+972/968, where gcc puts temporaries); here they sit
 * with the other locals, so every stack offset shifts. Only an always_inline
 * helper moved them there, and that adds a copy of this the vendor lacks.
 * The instructions otherwise match. */
NsrSelectLibWnd::NsrSelectLibWnd(char *p, QWidget *parent, const char *name, WFlags f)
    : QDialog(parent, name, true, f)
{
    int ok;
    int r;
    GraphPushButton *btn;
    int ret;
    QTextCodec *codec;
    DIR *dir;
    struct dirent *ent;
    libpathnode node;
    DataPackInfo info;

    path = p;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");
    QPixmap bg(res.getIdContent(0x9f));
    setGeometry(0, 0, 320, 240);
    setBackgroundPixmap(bg);

    btn = new GraphPushButton(this);
    btn->setGeometry(262, 60, 23, 23);
    btn->setStatusPixmap(&bg, 262, 60, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(abandonSelect()));

    list = new GraphListView(this);
    list->setGeometry(30, 92, 261, 92);
    list->setColumnWidth(0, 239);
    list->setVbarGeometry(242, 1, 20, 92);
    list->setVBarArrowPixmap(&bg, 272, 93, 18, 18, &bg, 272, 165, 18, 18);
    list->setVBarSliderPixmap(res.getIdContent(0x10), 0, 0, -1, -1);
    list->setVBarTrackPixmap(bg, 271, 92, 20, 92);
    list->setForeColor(QColor(207, 93, 0));
    list->setHiForeColor(QColor(255, 255, 255));
    list->setHiBackColor(QColor(207, 93, 0));
    list->setLineHeight(18);
    list->setListMargin(2, 0);
    list->setListBackgroundPixmap(bg, 30, 92, 261, 92);
    connect(list, SIGNAL(clicked(GraphListViewItem*, int, int)), this,
            SLOT(set_default_lib(GraphListViewItem*, int, int)));

    {
        GraphListViewItem item(1);
        codec = qApp->defaultCodec();
        dir = opendir("/mnt/UsrDisk/学习/宠物创世纪/");
        if (dir == NULL) {
            ok = 0;
        } else {
            ent = readdir(dir);
            while (ent != NULL) {
                if (ent->d_type == DT_REG || ent->d_type == DT_LNK) {
                    sprintf(node.path, "%s%s", "/mnt/UsrDisk/学习/宠物创世纪/", ent->d_name);
                    ret = DictIsType(node.path, &info);
                    if (ret == 0) {
                        libs.append(node);
                        item.fill(0, codec->toUnicode(info.rootName));
                        list->append(item);
                    }
                }
                ent = readdir(dir);
            }
            closedir(dir);
            ok = 1;
        }
    }
    /* computed but never used */
    r = (ok == 1);
}
