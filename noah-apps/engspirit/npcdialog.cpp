/*
 * npcdialog.cpp: NpcDialog (vendor TU 0x611710..0x613ce8; the TU includes
 * <iostream>, whose static-init pair sits at 0x611778..0x6118e8).
 * Function order follows the vendor's addresses.
 */
#include <qapplication.h>
#include <qpe/noahstage.h>   /* NOAH_VIEW_*: host builds */
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qcolor.h>
#include <qrect.h>
#include <iostream>
#include <stdio.h>

#include "npcdialog.h"
#include "inifile.h"
#include "qtextformat.h"

void NpcDialog::btn_quit()
{
    delete this;
}

void NpcDialog::paintEvent(QPaintEvent *)
{
    PaintUI();
}

NpcDialog::NpcDialog(int npc_id, QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WType_TopLevel | WStyle_Customize)
{
    QTextCodec *codec;
    QTimer *timer;
    QString words;
    IniFile ini(QString("/mnt/Data/pe/ini/npcs.ini"), false);
    unsigned int count;

    ini.ini_file_read_int("system", "count", count);
    printf("npcs.ini count is:%d\n", count);
    for (int i = 0; i < count; i++) {
        QString section;
        unsigned int id;
        section.sprintf("%s%d", "npc", i);
        ini.ini_file_read_int((char *)section.ascii(), "ID", id);
        if (npc_id == id) {
            ini.ini_file_read_string((char *)section.ascii(), "Name", npc_name);
            ini.ini_file_read_string((char *)section.ascii(), "headPng", head_png);
            ini.ini_file_read_string((char *)section.ascii(), "words", words);
            break;
        }
    }

    codec = QTextCodec::codecForName("GBK");
    npc_name = codec->toUnicode((const char *)npc_name);
    QTextFormat::StringToStringList(codec->toUnicode((const char *)words), lines, 280,
                                    "noah", 16);
    setBackgroundMode(NoBackground);

#ifdef NOAH_HOST_RESIZE     /* the map's window may be larger than the screen */
    NOAH_VIEW_BELOW(this)
    QPixmap back = QPixmap::grabWindow(qApp->activeWindow()->winId(),
                                       NOAH_SCREEN_X(qApp->activeWindow()),
                                       NOAH_SCREEN_Y(qApp->activeWindow()), 320, 240);
#else
    QPixmap back = QPixmap::grabWindow(qApp->activeWindow()->winId());
#endif
    QPixmap frame(QString("/mnt/Data/pe/icons/public/Dialog.png"));
    if (frame.isNull()) {
        qWarning("Error Load Pixmap:%s\n", "/mnt/Data/pe/icons/public/Dialog.png");
        return;
    }
    QPainter p(&back);
    QString head;
    head.sprintf("%s/%s.png", "/mnt/Data/pe/icons", head_png.ascii());
    QPixmap head_pix(QString(head.ascii()));
    if (!head_pix.isNull())
        p.drawPixmap(back.width() - head_pix.width(), 0, head_pix);
    p.drawPixmap(0, 0, frame);
    setBackgroundPixmap(back);
    QDialog::setGeometry((320 - back.width()) / 2, 240 - back.height(),
                         back.width(), back.height());
    top_line = 0;
    tick = 0;
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(showNextIconsTimers()));
    timer->start(500);
}

NpcDialog::~NpcDialog()
{
}

void NpcDialog::mouseReleaseEvent(QMouseEvent *e)
{
    top_line += 4;
    if (top_line >= lines.count())
        delete this;
    else if (QRect(293, 206, 19, 18).contains(e->pos()))
        delete this;
    else
        PaintUI();
}

void NpcDialog::PaintUI()
{
    QPainter p(this);
    QPixmap next;

    if (tick & 1)
        next.load(QString("/mnt/Data/pe/icons/btn_origin_dialog_next.png"));
    else
        next.load(QString("/mnt/Data/pe/icons/btn_press_dialog_next.png"));
    p.drawPixmap(293, 206, next);

    QFont font(QString("noah"), 16);
    QFontMetrics fm(font);
    p.setFont(font);
    p.setPen(QColor(255, 255, 255));
    int w = fm.width(npc_name);
    p.drawText(49 - w / 2, backgroundPixmap()->height() - 91, npc_name);

    for (int i = 0; i < 4 && top_line + i < lines.count(); i++)
        p.drawText(9, backgroundPixmap()->height() + i * 18 - 62, lines[top_line + i]);
}

void NpcDialog::showNextIconsTimers()
{
    tick++;
    update();
}
