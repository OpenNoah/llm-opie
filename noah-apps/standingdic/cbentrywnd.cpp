/*
 * cbentrywnd.cpp: CBEntryWnd (see cbentrywnd.h), the start window: six
 * painted list buttons. A tap (or Enter on the hand marker, moved with
 * Up/Down) opens the list's dictionary file with STD_DictInit and shows the
 * input window. Also defines the globals the windows share (cbglobal.h).
 *
 * Reconstructed from the vendor binary.
 * The definition order is a search result (notes 27): gcc 4.1 emits
 * callees before callers, so this order, not the address order, gives
 * every function (and the static initialiser) at the vendor's address.
 */
#include <stdlib.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qevent.h>
#include "cbentrywnd.h"
#include "cbinputwnd.h"
#include "nmcommonwidget.h"
#include "speakword.h"
#include "dictengine.h"
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#endif

QString CAPTIONNAME = (const char *)0;
int FLAG;
bool g_flag;
E_NM_DICTNAME g_CBDict;
QString CHANGBEI_opiepath = getenv("OPIEDIR");

/* A button is pressed (between mousePressEvent's repaint and its end):
   paintEvent then draws the pressed picture of m_cur. */
static bool s_pressed;

CBEntryWnd::CBEntryWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    s_pressed = FALSE;
    m_unused = -1;
    m_cur = 0;
    setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_CATEGORY_BG.png")));
    setCaption(tr("standingdic"));
    clearWFlags(WStyle_Minimize);
    setFixedSize(320, 214);
    setBackgroundMode(NoBackground);
    move(-1, -1);
    show();
}

CBEntryWnd::~CBEntryWnd()
{
}

#ifdef NOAH_HOST_RESIZE
void CBEntryWnd::paintLarge(QPainter &p)
{
    static QPixmap bg;
    if (bg.size() != size()) {
        QImage i = QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_CATEGORY_BG.png")).convertToImage();
        bg.convertFromImage(i.convertDepth(32).smoothScale(width(), height()));
    }
    p.drawPixmap(0, 0, bg);
    p.translate(menuPos().x(), menuPos().y());
}
#endif

void CBEntryWnd::mouseReleaseEvent(QMouseEvent *e)
{
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 19 && e->y() <= 44) {
        repaint(72, 19, 96, 24, TRUE);
        YanyuButtonClicked();
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 47 && e->y() <= 72) {
        repaint(72, 47, 96, 24, TRUE);
        YingmeiButtonClicked();
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 75 && e->y() <= 100) {
        repaint(72, 75, 96, 24, TRUE);
        CountryButtonClicked();
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 103 && e->y() <= 128) {
        repaint(72, 103, 96, 24, TRUE);
        VerbButtonClicked();
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 131 && e->y() <= 156) {
        repaint(72, 131, 96, 24, TRUE);
        WordHeadButtonClicked();
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 159 && e->y() <= 184) {
        repaint(72, 159, 96, 24, TRUE);
        WordTrailButtonClicked();
    }
}

void CBEntryWnd::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
#ifdef NOAH_HOST_RESIZE
    if (size() != QSize(320, 214))
        paintLarge(p);
    else {
#endif
    p.drawPixmap(0, 194, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_attrsbanner_bg.png")));
    p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_CATEGORY_BG.png")));
#ifdef NOAH_HOST_RESIZE
    }
#endif
    p.drawPixmap(72, 19, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    p.drawPixmap(72, 47, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    p.drawPixmap(72, 75, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    p.drawPixmap(72, 103, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    p.drawPixmap(72, 131, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    p.drawPixmap(72, 159, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button.png")));
    if (s_pressed) {
        if (m_cur == 0)
            p.drawPixmap(72, 19, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        if (m_cur == 1)
            p.drawPixmap(72, 47, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        if (m_cur == 2)
            p.drawPixmap(72, 75, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        if (m_cur == 3)
            p.drawPixmap(72, 103, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        if (m_cur == 4)
            p.drawPixmap(72, 131, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
        if (m_cur == 5)
            p.drawPixmap(72, 159, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_button_on.png")));
    }
    if (m_cur == 0)
        p.drawPixmap(43, 19, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (m_cur == 1)
        p.drawPixmap(43, 48, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (m_cur == 2)
        p.drawPixmap(43, 77, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (m_cur == 3)
        p.drawPixmap(43, 106, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (m_cur == 4)
        p.drawPixmap(43, 135, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    if (m_cur == 5)
        p.drawPixmap(43, 164, QPixmap(Dict_qembed_findData("/pics/np1000/dict/deco_hand.png")));
    p.drawText(77, 38, tr("1. Proverb"));
    p.drawText(77, 66, tr("2. PersonName"));
    p.drawText(77, 94, tr("3. PlaceName"));
    p.drawText(72, 122, tr("4. IrrVerb"));
    p.drawText(72, 150, tr("5. WordHead"));
    p.drawText(72, 178, tr("6. WordTail"));
    p.end();
}

void CBEntryWnd::closeEvent(QCloseEvent *e)
{
    Speakword_Final();
    QWidget::closeEvent(e);
}

void CBEntryWnd::CountryButtonClicked()
{
    FLAG = 1;
    g_CBDict = DICT_CB_PLACENAME;
    g_flag = FALSE;
    CAPTIONNAME = tr("PlaceName");
    STD_DictInit((CHANGBEI_opiepath + "/data/" + "CB_PlaceName.bin").latin1());
    CBInputWnd *w = new CBInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

void CBEntryWnd::VerbButtonClicked()
{
    FLAG = 2;
    g_CBDict = DICT_CB_IRRVERB;
    g_flag = FALSE;
    CAPTIONNAME = tr("IrrVerb");
    STD_DictInit((CHANGBEI_opiepath + "/data/" + "CB_IrrVerb.bin").latin1());
    CBInputWnd *w = new CBInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

void CBEntryWnd::WordHeadButtonClicked()
{
    FLAG = 1;
    g_CBDict = DICT_CB_WORDHEAD;
    g_flag = FALSE;
    CAPTIONNAME = tr("WordHead");
    STD_DictInit((CHANGBEI_opiepath + "/data/" + "CB_WordHead.bin").latin1());
    CBInputWnd *w = new CBInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

void CBEntryWnd::WordTrailButtonClicked()
{
    FLAG = 1;
    g_CBDict = DICT_CB_WORDTAIL;
    g_flag = TRUE;
    CAPTIONNAME = tr("WordTail");
    STD_DictInit((CHANGBEI_opiepath + "/data/" + "CB_WordTail.bin").latin1());
    CBInputWnd *w = new CBInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

void CBEntryWnd::YanyuButtonClicked()
{
    FLAG = 0;
    g_CBDict = DICT_CB_PROVERB;
    g_flag = FALSE;
    CAPTIONNAME = tr("Proverb");
    STD_DictInit((CHANGBEI_opiepath + "/data/" + "CB_PROVERB.bin").latin1());
    CBInputWnd *w = new CBInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

void CBEntryWnd::YingmeiButtonClicked()
{
    FLAG = 1;
    g_CBDict = DICT_CB_PERSONNAME;
    g_flag = FALSE;
    CAPTIONNAME = tr("PersonName");
    STD_DictInit((CHANGBEI_opiepath + "/data/" + "CB_PERSONNAME.bin").latin1());
    CBInputWnd *w = new CBInputWnd(this, "Initial", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

/* Accel events: Enter opens the current list, Up/Down move the hand.
   Vendor quirk, kept: Escape closes the window and then falls through into
   the Up handling (no break). */
bool CBEntryWnd::event(QEvent *e)
{
#ifdef NOAH_HOST_RESIZE
    if (e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonRelease) {
        QMouseEvent *me = (QMouseEvent *)e;
        QMouseEvent m(e->type(), me->pos() - menuPos(), me->globalPos(), me->button(), me->state());
        return NMQWidget::event(&m);
    }
#endif
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Enter:
            if (m_cur == 0)
                YanyuButtonClicked();
            else if (m_cur == 1)
                YingmeiButtonClicked();
            else if (m_cur == 2)
                CountryButtonClicked();
            else if (m_cur == 3)
                VerbButtonClicked();
            else if (m_cur == 4)
                WordHeadButtonClicked();
            else if (m_cur == 5)
                WordTrailButtonClicked();
            break;
        case Key_Escape:
            close();
        case Key_Up:
            if (m_cur == 0) {
                m_cur = 5;
                repaint(43, 19, 24, 24, TRUE);
                repaint(43, 164, 24, 24, TRUE);
            } else if (m_cur == 1) {
                m_cur = 0;
                repaint(43, 19, 24, 24, TRUE);
                repaint(43, 48, 24, 24, TRUE);
            } else if (m_cur == 2) {
                m_cur = 1;
                repaint(43, 48, 24, 24, TRUE);
                repaint(43, 77, 24, 24, TRUE);
            } else if (m_cur == 3) {
                m_cur = 2;
                repaint(43, 77, 24, 24, TRUE);
                repaint(43, 106, 24, 24, TRUE);
            } else if (m_cur == 4) {
                m_cur = 3;
                repaint(43, 106, 24, 24, TRUE);
                repaint(43, 135, 24, 24, TRUE);
            } else if (m_cur == 5) {
                m_cur = 4;
                repaint(43, 135, 24, 24, TRUE);
                repaint(43, 164, 24, 24, TRUE);
            }
            break;
        case Key_Down:
            if (m_cur == 0) {
                m_cur = 1;
                repaint(43, 19, 24, 24, TRUE);
                repaint(43, 48, 24, 24, TRUE);
            } else if (m_cur == 1) {
                m_cur = 2;
                repaint(43, 48, 24, 24, TRUE);
                repaint(43, 77, 24, 24, TRUE);
            } else if (m_cur == 2) {
                m_cur = 3;
                repaint(43, 77, 24, 24, TRUE);
                repaint(43, 106, 24, 24, TRUE);
            } else if (m_cur == 3) {
                m_cur = 4;
                repaint(43, 106, 24, 24, TRUE);
                repaint(43, 135, 24, 24, TRUE);
            } else if (m_cur == 4) {
                m_cur = 5;
                repaint(43, 135, 24, 24, TRUE);
                repaint(43, 164, 24, 24, TRUE);
            } else if (m_cur == 5) {
                m_cur = 0;
                repaint(43, 164, 24, 24, TRUE);
                repaint(43, 19, 24, 24, TRUE);
            }
            break;
        }
    }
    return NMQWidget::event(e);
}

void CBEntryWnd::mousePressEvent(QMouseEvent *e)
{
    s_pressed = TRUE;
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 19 && e->y() <= 44) {
        m_cur = 0;
        repaint(72, 19, 96, 24, TRUE);
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 47 && e->y() <= 72) {
        m_cur = 1;
        repaint(72, 47, 96, 24, TRUE);
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 75 && e->y() <= 100) {
        m_cur = 2;
        repaint(72, 75, 96, 24, TRUE);
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 103 && e->y() <= 128) {
        m_cur = 3;
        repaint(72, 103, 96, 24, TRUE);
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 131 && e->y() <= 156) {
        m_cur = 4;
        repaint(72, 131, 96, 24, TRUE);
    }
    if (e->x() >= 72 && e->x() <= 168 && e->y() >= 159 && e->y() <= 184) {
        m_cur = 5;
        repaint(72, 159, 96, 24, TRUE);
    }
    s_pressed = FALSE;
}
