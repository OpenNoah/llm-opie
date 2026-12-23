/*
 * wbentrywnd.cpp: WBEntryWnd (see wbentrywnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qevent.h>
#include "wbentrywnd.h"
#include "wbmainwnd.h"
#include "wbglobal.h"
#include "nmcommonwidget.h"
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#include <qpe/noahpage.h>
/* The two buttons stay in the middle of a larger window. */
#define LEFT ((width() - 320) / 2)
#define TOP ((height() - 214) / 2)
#else
#define LEFT 0
#define TOP 0
#endif

E_WB_Dict language;
QString WB_opiepath = getenv("OPIEDIR");

/* A button is pressed: paintEvent draws the pressed picture of m_cur. */
static unsigned char s_pressed;

WBEntryWnd::WBEntryWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_cur = -1;
    setCaption(tr("wordbook"));
    setFixedSize(320, 214);
    clearWFlags(WStyle_Minimize);
    setBackgroundPixmap(QPixmap(Dict_qembed_findData(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png").latin1())));
    setBackgroundMode(NoBackground);
    move(-1, -1);
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);
#endif
}

void WBEntryWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
#ifdef NOAH_HOST_RESIZE
    if (size() != QSize(320, 214)) {
        p.drawImage(0, 0, QImage(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png")).smoothScale(width(), height()));
        p.translate(LEFT, TOP);
    } else
#endif
    p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png")));
    p.drawText(68, 34, tr("Please choose.."));
    p.drawPixmap(72, 53, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    p.drawPixmap(72, 101, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    if (m_cur == -1)
        p.drawPixmap(48, 55, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (m_cur == 0)
        p.drawPixmap(48, 103, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (s_pressed == TRUE) {
        if (m_cur == -1)
            p.drawPixmap(72, 53, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        else
            p.drawPixmap(72, 101, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
    }
    p.drawText(72, 72, tr(" 1.英文单词"));
    p.drawText(72, 120, tr(" 2.中文单词"));
    p.end();
}

void WBEntryWnd::mousePressEvent(QMouseEvent *e)
{
    const int x = e->x() - LEFT, y = e->y() - TOP;
    s_pressed = TRUE;
    if (x >= 48 && x <= 168 && y >= 48 && y <= 72) {
        m_cur = -1;
        repaint(LEFT + 72, TOP + 53, 96, 24, TRUE);
    }
    if (x >= 48 && x <= 168 && y >= 96 && y <= 120) {
        m_cur = 0;
        repaint(LEFT + 72, TOP + 101, 96, 24, TRUE);
    }
    s_pressed = FALSE;
}

void WBEntryWnd::mouseReleaseEvent(QMouseEvent *e)
{
    const int x = e->x() - LEFT, y = e->y() - TOP;
    if (x >= 48 && x <= 168 && y >= 96 && y <= 120) {
        chineseButtonClicked();
        repaint(LEFT + 72, TOP + 101, 96, 24, TRUE);
    }
    if (x >= 48 && x <= 168 && y >= 48 && y <= 72) {
        englishButtonClicked();
        repaint(LEFT + 72, TOP + 53, 96, 24, TRUE);
    }
}

WBEntryWnd::~WBEntryWnd()
{
}

/* Accel events: Enter opens the marked word book, Up and Down move the hand. */
bool WBEntryWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            if (m_cur == 0) {
                qDebug("go to chinese");
                chineseButtonClicked();
            } else {
                qDebug("go to english");
                englishButtonClicked();
            }
            break;
        case Key_Up:
        case Key_Down:
            if (m_cur == -1)
                m_cur = 0;
            else
                m_cur = -1;
            repaint(LEFT + 48, TOP + 103, 24, 24, TRUE);
            repaint(LEFT + 48, TOP + 55, 24, 24, TRUE);
            break;
        }
    }
    return NMQWidget::event(e);
}

void WBEntryWnd::closeEvent(QCloseEvent *e)
{
    WBUnInit();
    QWidget::closeEvent(e);
}

void WBEntryWnd::chineseButtonClicked()
{
    language = WB_DICT_CHINESE;
    WBMainWnd *w = new WBMainWnd(this, "GroupList", WType_TopLevel | WStyle_Dialog, FALSE);
    w->show();
}

void WBEntryWnd::englishButtonClicked()
{
    language = WB_DICT_ENGLISH;
    WBMainWnd *w = new WBMainWnd(this, "GroupList", WType_TopLevel | WStyle_Dialog, FALSE);
    w->show();
}
