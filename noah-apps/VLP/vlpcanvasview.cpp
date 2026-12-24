/* vlpcanvasview.cpp -- VLPCanvasView, the bench (vendor TU 0x55E830..0x56E8C0
 * with its QList<> instances, static initialiser 0x5608EC). See
 * vlpcanvasview.h. Functions are in the order of the class, not of the
 * vendor's file.
 *
 * Verification: checked against the disassembly only. */

#include "vlpcanvasview.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif
#include "vlptools.h"
#include "vlpruler.h"
#include "vlpbalance.h"
#include "vlpspringbalance.h"
#include "vlpgraduatedflask.h"
#include "vlpthermometer.h"
#include "vlpmercurybaro.h"
#include "vlpliquidpiez.h"
#include "vlpstopwatch.h"
#include "vlplever.h"
#include "vlppulleygroup.h"
#include "vlpgrapnel.h"
#include "vlpbeaker.h"
#include "vlpoverflowcup.h"
#include "vlpalcoholburner.h"
#include "vlphobdais.h"
#include "vlpwood.h"
#include "vlpstone.h"
#include "vlpmovingobject.h"
#include "vlpfireballon.h"
#include "vlppigboat.h"
#include "vlptempcard.h"
#include "vlpnote.h"
#include "vlppicture.h"
#include "vlppoise.h"
#include "vlppoisebox.h"
#include "vlpfoam.h"
#include "vlptable.h"
#include "vlptinsel.h"
#include "vlpliangtong.h"
#include "vlpshaobei.h"
#include "vlpyishuibei.h"
#include "vlpmukuai.h"
#include "vlpshitou.h"
#include "vlpreqiqiu.h"
#include "vlpyundong.h"
#include "vlphualun.h"
#include "vlpgouma.h"
#include "vlpqianshuiting.h"
#include "vlpwenduka.h"
#include "vlptupian.h"
#include "vlpnoteedit.h"
#include "vlplabsetdialog.h"
#include "vlcolordialog.h"
#include "nk2messagebox.h"
#include "vlstorage.h"
#include <qpainter.h>
#include <qpopupmenu.h>
#include <qtimer.h>
#include <qdatetime.h>
#include <math.h>
#include <string.h>
#include <sys/time.h>

/* The popup menu's items (names ours); the item ids. */
enum
{
    MENU_SHOW_GRID = 0,
    MENU_EXP_SETUP,
    MENU_UPRIGHT,
    MENU_LEVEL,
    MENU_BLACK,
    MENU_LIGHT,
    MENU_SLANT,
    MENU_COPY,
    MENU_CUT,
    MENU_PASTE,
    MENU_TIE_JIA,
    MENU_TIE_QUAN,
    MENU_DELETE,
    MENU_ATTRIBUTE,
    MENU_BG_COLOR,
    MENU_PROBE_UP,
    MENU_PROBE_DOWN,
    MENU_PROBE_SIDE,
    MENU_PUT_UPRIGHT,
    MENU_PUT_UPEND,
    MENU_HOLLOW,
    MENU_SOLID,
    MENU_COUNT
};

enum { GRID_STEP = 10 };    /* name ours */

static QString s_strUsedUp = "\xd5\xe2\xd6\xd6\xc6\xf7\xbc\xfe\xd2\xd1\xd3\xc3\xcd\xea\xc1\xcb!"  /* 这种器件已用完了! */;
static QString s_strAskDelete = "\xd2\xaa\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xc6\xf7\xbc\xfe\xc2\xf0\xa3\xbf"  /* 要删除所选器件吗？ */;
static QColor s_gridColor(80, 80, 80);
static const QString s_strMenu[MENU_COUNT] = {
    "\xcf\xd4\xca\xbe\xcd\xf8\xb8\xf1"  /* 显示网格 */,
    "\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3"  /* 实验设置 */,
    "\xb4\xb9\xd6\xb1"  /* 垂直 */,
    "\xcb\xae\xc6\xbd"  /* 水平 */,
    "\xcf\xa8\xc3\xf0"  /* 熄灭 */,
    "\xb5\xe3\xc8\xbc"  /* 点燃 */,
    "\xc7\xe3\xb5\xb9"  /* 倾倒 */,
    "\xb8\xb4\xd6\xc6"  /* 复制 */,
    "\xbc\xf4\xc7\xd0"  /* 剪切 */,
    "\xd5\xb3\xcc\xf9"  /* 粘贴 */,
    "\xcc\xfa\xbc\xd0"  /* 铁夹 */,
    "\xcc\xfa\xc8\xa6"  /* 铁圈 */,
    "\xc9\xbe\xb3\xfd"  /* 删除 */,
    "\xca\xf4\xd0\xd4"  /* 属性 */,
    "\xc9\xe8\xd6\xc3\xb5\xd7\xc9\xab"  /* 设置底色 */,
    "\xcc\xbd\xcd\xb7\xcf\xf2\xc9\xcf"  /* 探头向上 */,
    "\xcc\xbd\xcd\xb7\xcf\xf2\xcf\xc2"  /* 探头向下 */,
    "\xcc\xbd\xcd\xb7\xcf\xf2\xb2\xe0"  /* 探头向侧 */,
    "\xd5\xfd\xb7\xc5"  /* 正放 */,
    "\xb5\xb9\xb7\xc5"  /* 倒放 */,
    "\xbf\xd5\xd0\xc4"  /* 空心 */,
    "\xca\xb5\xd0\xc4"  /* 实心 */
};
static struct timeval s_tv;

VLPCanvasView::VLPCanvasView(QWidget* parent, const char* name, WFlags f)
    : QWidget(parent, name, f), m_popup(0), m_timer(0)
{
    initUI();
}

VLPCanvasView::~VLPCanvasView()
{
    if (m_longPressTimer) {
        delete m_longPressTimer;
        m_longPressTimer = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_popup) {
        delete m_popup;
        m_popup = 0;
    }
    freeGlobalVar();
}

void VLPCanvasView::initVar()
{
    m_iPressX = m_iCurX = width() / 2;
    m_iPressY = m_iCurY = height() / 2;
    m_bWasPlaying = 0;
    m_bPlaying = 0;
    m_bLoading = 0;
    m_bModified = 0;
    m_bPressed = 0;
}

void VLPCanvasView::initUI()
{
    setBackgroundMode(NoBackground);
    setFixedSize(320, 214);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initVar();
    m_bShowGrid = 0;
    m_clipList.clear();
    m_clipImages.clear();
    m_bgColor = QColor(DEFAULT_BG_COLOR);
    m_buffer.resize(320, 240);
    drawGrid();
    m_longPressTimer = new QTimer(this);
    connect(m_longPressTimer, SIGNAL(timeout()), this, SLOT(procLongPress()));
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTiming()));
    newProject();
    QTimer::singleShot(50, this, SLOT(newProject()));
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the off-screen image and the grid follow the widget (the
 * pieces keep their coordinates; more or less of the bench shows). */
void VLPCanvasView::resizeEvent(QResizeEvent*)
{
    if (m_buffer.isNull())
        return;
    vlpSceneWidth = width();
    const QSize s(QMAX(320, width()), QMAX(240, height()));
    if (m_buffer.size() == s)
        return;
    m_buffer.resize(s);
    m_backup = QPixmap();       /* a drag's */
    drawGrid();
    redraw();
}
#endif

void VLPCanvasView::newProject()
{
    initGlobalVar();
    initVar();
    play();
    redraw();
    m_bModified = 0;
    emit mousePressed();
}

QColor VLPCanvasView::backgroundColor() const
{
    return m_bgColor;
}

/* The clock in microseconds (it wraps). Nobody calls it: play() and procTiming() do the same
 * themselves. The name is ours. */
long currentTime()
{
    gettimeofday(&s_tv, 0);
    return s_tv.tv_sec * TIME_UNIT + s_tv.tv_usec;
}

void VLPCanvasView::setBackgroundColor(const QColor& c)
{
    m_bModified = 1;
    m_bgColor = c;
    drawGrid();
    redraw();
}

void VLPCanvasView::procBackgroundColor()
{
    vlColorDialog dlg(backgroundColor(), this, 0);
    if (dlg.exec() == 1)
        setBackgroundColor(dlg.getColor());
}

void VLPCanvasView::setShowGrid(long b)
{
    m_bShowGrid = b;
    m_bModified = 1;
    redraw();
}

/* Draws the grid lines into m_gridImage, on a background that stays
 * uninitialised but for the alpha: the colour is three parts background
 * and one part grey. */
void VLPCanvasView::drawGrid()
{
    int w = m_buffer.width();
    int h = m_buffer.height();
    QPixmap pix(QSize(w, h));
    QPainter p(&pix);
    p.setPen(QColor((m_bgColor.red() * 3 + s_gridColor.red()) / 4,
                    (m_bgColor.green() * 3 + s_gridColor.green()) / 4,
                    (m_bgColor.blue() * 3 + s_gridColor.blue()) / 4));
    for (int y = 0; y < h; y += GRID_STEP)
        p.drawLine(0, y, w, y);
    for (int x = 0; x < w; x += GRID_STEP)
        p.drawLine(x, 0, x, h);
    p.end();
    m_gridImage = pix;
    m_gridImage.setAlphaBuffer(true);
}

/* Selects the topmost piece at (x, y). */
long VLPCanvasView::findObject(int x, int y)
{
    g_pSelectedOne = 0;
    for (VLPUtensil* u = g_utensilList.first(); u; u = g_utensilList.next()) {
        if (u->containsPoint(x, y)) {
            g_pSelectedOne = u;
            return 1;
        }
    }
    return 0;
}

void VLPCanvasView::paintEvent(QPaintEvent*)
{
    bitBlt(this, 0, 0, &m_buffer);
}

void VLPCanvasView::play()
{
    if (!m_bPlaying) {
        gettimeofday(&s_tv, 0);
        m_iLastTime = s_tv.tv_sec * TIME_UNIT + s_tv.tv_usec;
        m_timer->start(200, false);
        m_bPlaying = 1;
        emit played();
        m_bModified = 1;
        m_bWasPlaying = 0;
    }
}

void VLPCanvasView::stop()
{
    if (m_bPlaying) {
        m_timer->stop();
        m_bPlaying = 0;
        emit stopped();
        m_bModified = 1;
    }
}

/* One step of the simulation: tells every piece the microseconds gone by. */
void VLPCanvasView::procTiming()
{
    if (!m_bPlaying || m_bPressed)
        return;
    gettimeofday(&s_tv, 0);
    int n = g_utensilList.count();
    int now = s_tv.tv_sec * TIME_UNIT + s_tv.tv_usec;
#ifdef NOAH_HOST_PORT           /* no jump after a sleep */
    int elapsed = (int)QMIN((unsigned)now - (unsigned)m_iLastTime, 1000000u);
#else
    int elapsed = now - m_iLastTime;
#endif
    m_iLastTime = now;
    for (int i = 0; i < n; i++)
        g_utensilList.at(i)->timeChanged(elapsed);
    redraw();
}


/* Draws the bench: the pieces from the bottom up, a frame round the
 * selected one and the outline of its selected part. */
void VLPCanvasView::redraw()
{
    m_buffer.fill(m_bgColor);
    QPainter p(&m_buffer);
    if (m_bShowGrid)
        p.drawImage(0, 0, m_gridImage);
    for (VLPUtensil* u = g_utensilList.last(); u; u = g_utensilList.prev()) {
        if (u->getImage() == 0)
            continue;
        p.drawImage(u->getX(), u->getY(), *u->getImage());
        if (g_pSelectedOne == u) {
            p.setPen(m_bgColor == red ? QColor(white) : QColor(red));
            p.setBrush(NoBrush);
            p.drawRect(u->baseRect());
            if (u->hasSelectedPart()) {
                QPointArray region = u->selectedPartRegion().copy();
                if (!region.isNull()) {
                    for (int i = 0; i < region.size(); i++)
                        region[i] += u->getRect().topLeft();
                    p.setPen(m_bgColor == blue ? QColor(green) : QColor(blue));
                    p.drawPolygon(region);
                }
            }
        }
    }
    p.end();
    repaint(0, 0, width(), height(), false);
}

/* Drag feedback: a frame where the selected piece (or its part) goes. */
void VLPCanvasView::drawMovingObject()
{
    if (!m_backup.isNull() && g_pSelectedOne) {
        QPainter p(&m_buffer);
        p.setBrush(NoBrush);
        int dx = m_iCurX - m_iPressX;
        int dy = m_iCurY - m_iPressY;
        QRect r;
        if (!g_pSelectedOne->hasSelectedPart()) {
            p.setPen(m_bgColor == red ? QColor(white) : QColor(red));
            r = g_pSelectedOne->baseRect();
            r.moveBy(dx, dy);
        } else {
            p.setPen(m_bgColor == blue ? QColor(green) : QColor(blue));
            r = g_pSelectedOne->tryToMoveSelectedPart(dx, dy);
            if (r.isValid())
                r.moveTopLeft(r.topLeft() + g_pSelectedOne->getRect().topLeft());
        }
        p.drawRect(r);
        p.end();
        repaint(0, 0, width(), height(), false);
        m_buffer = m_backup;
    }
}

/* NOAH_RIGHT_CLICK (builds with a mouse, e.g. host-native ones): a right
 * click opens the long-press menu at once (procLongPress) instead of
 * starting its 300 ms timer; the press logic before it (the object under
 * the pointer) is the same for every button. */
void VLPCanvasView::mousePressEvent(QMouseEvent* e)
{
    QWidget::mousePressEvent(e);
    if (!e)
        return;
    m_iCurX = e->x();
    m_iCurY = e->y();
    m_iPressX = m_iCurX;
    m_iPressY = m_iCurY;
    m_bPressed = 1;
    m_bWasPlaying = m_bPlaying;
    stop();
    if (g_tCreateType == UT_NULL)
        toAdjustObject();
#ifdef NOAH_RIGHT_CLICK
    if (e->button() == RightButton && m_longPressTimer->isActive())
        procLongPress();                /* the long press at once */
#endif
}

/* A drag starts once the pen moves more than 2 pixels from where it went
 * down (or the long press timer has already fired). */
void VLPCanvasView::mouseMoveEvent(QMouseEvent* e)
{
    QWidget::mouseMoveEvent(e);
    if (!e)
        return;
    m_iCurX = e->x();
    m_iCurY = e->y();
    if (m_bPressed && g_tCreateType == UT_NULL && g_pSelectedOne) {
        if (!m_longPressTimer->isActive() || fabs((double)(m_iPressX - m_iCurX)) > 2.0
            || fabs((double)(m_iPressY - m_iCurY)) > 2.0) {
            m_longPressTimer->stop();
            m_bModified = 1;
            drawMovingObject();
        }
    }
}

void VLPCanvasView::mouseReleaseEvent(QMouseEvent* e)
{
    QWidget::mouseReleaseEvent(e);
    if (!e)
        return;
    m_iCurX = e->x();
    m_iCurY = e->y();
    if (g_tCreateType != UT_NULL)
        toCreateObject();
    else if (m_bPressed)
        haveAdjustedObject();
    m_bPressed = 0;
    m_longPressTimer->stop();
    if (m_bWasPlaying)
        play();
}

/* Pen down with no create key: selects what is under the pen, or a part
 * of it. A poise picked in the poise box is selected itself. */
void VLPCanvasView::toAdjustObject()
{
    VLPUtensil* old = g_pSelectedOne;
    long hadPart = old ? old->hasSelectedPart() : 0;
    long part = 0;
    if (findObject(m_iCurX, m_iCurY)) {
        part = g_pSelectedOne->selectPart(m_iCurX - g_pSelectedOne->getX(), m_iCurY - g_pSelectedOne->getY());
        if (part && g_pSelectedOne->getType() == UT_POISE_BOX)
            g_pSelectedOne = ((VLPPoiseBox*)g_pSelectedOne)->selectedPoise();
    }
    if (part || hadPart || old != g_pSelectedOne)
        redraw();
    if ((g_pSelectedOne == 0 || g_pSelectedOne->getType() != UT_POISE) && !part)
        m_longPressTimer->start(800, true);
    {
        QImage img;
        img = m_buffer;
        m_backup = img;
    }
    emit mousePressed();
}

/* Pen up after a drag: moves the selected piece or its part. */
void VLPCanvasView::haveAdjustedObject()
{
    if (g_pSelectedOne) {
        int dx = m_iCurX - m_iPressX;
        int dy = m_iCurY - m_iPressY;
        if (g_pSelectedOne->hasSelectedPart()) {
            g_pSelectedOne->endMoveSelectedPart(dx, dy);
        } else {
            g_pSelectedOne->moveBy(dx, dy);
            toLinkFirstUtensil(g_pSelectedOne);
        }
        redraw();
    }
}

/* Pen up with a create key: makes the piece. */
void VLPCanvasView::toCreateObject()
{
    if (g_tCreateType == UT_NULL)
        return;
    g_pSelectedOne = 0;
    if (createObject())
        m_bModified = 1;
    redraw();
    {
        QImage img;
        img = m_buffer;
        m_backup = img;
    }
    emit mousePressed();
}

void VLPCanvasView::setKey(UTENSIL_TYPE t)
{
    qDebug("ick: %d", t);
    g_tCreateType = t;
}

/* Creates the piece of kind g_tCreateType and selects it. */
long VLPCanvasView::createObject()
{
    UTENSIL_TYPE type = g_tCreateType;
    g_tCreateType = UT_NULL;
    VLPUtensil* u = 0;
    switch (type) {
    case UT_RULER: u = createRuler(); break;
    case UT_BALANCE: u = createBalance(); break;
    case UT_SPRING_BALANCE: u = createSpringBalance(); break;
    case UT_GRADUATED_FLASK: u = createGraduatedFlask(); break;
    case UT_THERMOMETER: u = createThermometer(); break;
    case UT_MERCURY_BARO: u = createMercuryBaro(); break;
    case UT_LIQUID_PIEZ: u = createLiquidPiez(); break;
    case UT_STOPWATCH: u = createStopwatch(); break;
    case UT_LEVER: u = createLever(); break;
    case UT_PULLEY_GROUP: u = createPulleyGroup(); break;
    case UT_GRAPNEL: u = createGrapnel(); break;
    case UT_BEAKER: u = createBeaker(); break;
    case UT_OVERFLOW_CUP: u = createOverflowCup(); break;
    case UT_ALCOHOL_BURNER: u = createAlcoholBurner(); break;
    case UT_HOB_DAIS: u = createHobDais(); break;
    case UT_WOOD: u = createWood(); break;
    case UT_STONE: u = createStone(); break;
    case UT_MOVING_OBJECT: u = createMovingObject(); break;
    case UT_FIRE_BALLON: u = createFireBallon(); break;
    case UT_PIGBOAT: u = createPigboat(); break;
    case UT_TEMP_CARD: u = createTempCard(); break;
    case UT_NOTE: u = createNote(); break;
    case UT_PICTURE: u = createPicture(); break;
    case UT_POISE: u = createPoise(); break;
    case UT_POISE_BOX: u = createPoiseBox(); break;
    case UT_FOAM: u = createFoam(); break;
    case UT_TABLE: u = createTable(); break;
    case UT_TINSEL: u = createTinsel(); break;
    default: break;
    }
    if (u) {
        appendToUtensilList(u);
        g_pSelectedOne = u;
        return 1;
    }
    return 0;
}

VLPUtensil* VLPCanvasView::createPoise()
{
    return new VLPPoise(0, m_iCurX, m_iCurY);
}

/* Asks for the text unless the note is being read back. */
VLPUtensil* VLPCanvasView::createNote()
{
    if (VLPNote::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLPNote* note = 0;
    if (!m_bLoading) {
        vlpNoteEdit dlg(this, "");
        if (dlg.exec() != 1)
            return 0;
        note = new VLPNote(m_iCurX, m_iCurY);
        note->setTextList(dlg.getLines());
        note->setColor(dlg.getColor());
        note->attrChanged();
    } else {
        note = new VLPNote(m_iCurX, m_iCurY);
    }
    return note;
}

VLPUtensil* VLPCanvasView::createTinsel()
{
    if (VLPTinsel::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPTinsel(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createTable()
{
    if (VLPTable::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPTable(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createFoam()
{
    if (VLPFoam::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPFoam(m_iCurX, m_iCurY);
}

/* A new box comes with its six poises, hidden until they are taken out. */
VLPUtensil* VLPCanvasView::createPoiseBox()
{
    if (VLPPoiseBox::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLPPoiseBox* box = new VLPPoiseBox(m_iCurX, m_iCurY);
    if (!m_bLoading) {
        for (int i = VLPPoiseBox::POISES - 1; i >= 0; i--) {
            VLPPoise* p = new VLPPoise(box, 0, 0);
            p->setVisible(0);
            appendToUtensilList(p);
            box->setLinkPoise(i, p);
        }
    }
    return box;
}

VLPUtensil* VLPCanvasView::createPicture()
{
    if (VLPPicture::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPPicture(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createTempCard()
{
    if (VLPTempCard::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPTempCard(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createPigboat()
{
    if (VLPPigboat::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPPigboat(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createFireBallon()
{
    if (VLPFireBallon::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPFireBallon(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createMovingObject()
{
    if (VLPMovingObject::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPMovingObject(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createStone()
{
    if (VLPStone::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPStone(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createWood()
{
    if (VLPWood::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPWood(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createHobDais()
{
    if (VLPHobDais::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPHobDais(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createAlcoholBurner()
{
    if (VLPAlcoholBurner::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPAlcoholBurner(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createOverflowCup()
{
    if (VLPOverflowCup::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPOverflowCup(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createBeaker()
{
    if (VLPBeaker::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPBeaker(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createGrapnel()
{
    if (VLPGrapnel::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPGrapnel(m_iCurX, m_iCurY);
}

/* Asks for the pulleys first; cancelling creates nothing. */
VLPUtensil* VLPCanvasView::createPulleyGroup()
{
    if (VLPPulleyGroup::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLPPulleyGroup* u = new VLPPulleyGroup(m_iCurX, m_iCurY);
    if (!m_bLoading) {
        vlpHuaLun dlg(u, this, 0);
        if (dlg.exec() != 1) {
            delete u;
            return 0;
        }
        u->attrChanged();
    }
    return u;
}

VLPUtensil* VLPCanvasView::createLever()
{
    if (VLPLever::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPLever(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createStopwatch()
{
    if (VLPStopwatch::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPStopwatch(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createLiquidPiez()
{
    if (VLPLiquidPiez::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPLiquidPiez(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createMercuryBaro()
{
    if (VLPMercuryBaro::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPMercuryBaro(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createThermometer()
{
    if (VLPThermometer::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPThermometer(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createGraduatedFlask()
{
    if (VLPGraduatedFlask::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPGraduatedFlask(m_iCurX, m_iCurY);
}

VLPUtensil* VLPCanvasView::createSpringBalance()
{
    if (VLPSpringBalance::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPSpringBalance(m_iCurX, m_iCurY);
}

/* The first balance brings the poise box along, placed right of it. */
VLPUtensil* VLPCanvasView::createBalance()
{
    if (VLPBalance::s_iNum >= 1) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    VLPBalance* u = new VLPBalance(m_iCurX, m_iCurY);
    if (!m_bLoading && VLPPoiseBox::s_iNum == 0) {
        VLPUtensil* box = createPoiseBox();
        QRect r = u->getRect();
        uint x = QMIN(310u, r.right() + 2);
        int y = QMAX(10 - box->getRect().height(), r.top());
        box->setPosition(x, y);
        appendToUtensilList(box);
    }
    return u;
}

VLPUtensil* VLPCanvasView::createRuler()
{
    if (VLPRuler::s_iNum >= 10) {
        NK2MessageBox::warning(this, "", tr(s_strUsedUp.latin1()),
                               QString::null, QString::null, QString::null);
        return 0;
    }
    return new VLPRuler(m_iCurX, m_iCurY);
}

/* Removes the selected piece, a poise box with its poises. */
void VLPCanvasView::toDeleteObject()
{
    if (g_pSelectedOne->getType() == UT_POISE_BOX)
        ((VLPPoiseBox*)g_pSelectedOne)->removeLinkPoises();
    int n = g_utensilList.count();
    for (int i = 0; i < n; i++) {
        VLPUtensil* u = g_utensilList.at(i);
        if (u != g_pSelectedOne) {
            u->someUtensilWillBeRemoved(g_pSelectedOne);
            if (u->getFirst() == g_pSelectedOne)
                u->beLinkedByFirstUtensil(0);
            else if (u->getSecond() == g_pSelectedOne)
                u->beLinkedBySecondUtensil(0);
        }
    }
    m_bModified = 1;
    g_utensilList.remove(g_pSelectedOne);
    g_pSelectedOne = 0;
    redraw();
    emit mousePressed();
}

void VLPCanvasView::deleteObject(long ask)
{
    qDebug("[%s:%d]%s", "vlpcanvasview.cpp", 1259, "deleteObject");
    if (g_pSelectedOne == 0)
        return;
    if (g_pSelectedOne->getType() == UT_POISE) {
        NK2MessageBox::warning(this, "", tr("\xb2\xbb\xc4\xdc\xd6\xb1\xbd\xd3\xc9\xbe\xb3\xfd\xd5\xe2\xd6\xd6\xc6\xf7\xbc\xfe\xa3\xa1"  /* 不能直接删除这种器件！ */),
                               QString::null, QString::null, QString::null);
        return;
    }
    if (!ask) {
        toDeleteObject();
        return;
    }
    if (NK2MessageBox::query("", tr(s_strAskDelete.latin1()), tr("\xca\xc7"  /* 是 */), tr("\xb7\xf1"  /* 否 */), this, 0))
        QTimer::singleShot(50, this, SLOT(toDeleteObject()));
}

void VLPCanvasView::copy()
{
    qDebug("[%s:%d]%s", "vlpcanvasview.cpp", 1183, "copy");
    VLPUtensil* u = g_pSelectedOne;
    if (u == 0)
        return;
    m_clipList.clear();
    m_clipImages.clear();
    m_clipList.append(QString(UTENSIL_TYPE_NAME[u->getType()]));
    u->saveDataToStringList(m_clipList);
    u->saveDataToImageList(m_clipImages);
    emit copied();
}

void VLPCanvasView::cut()
{
    qDebug("[%s:%d]%s", "vlpcanvasview.cpp", 1204, "cut");
    copy();
    deleteObject(0);
}

/* Creates a copy of the clipboard piece centred at the pen, then moves
 * the paste point 5 px down and right (wrapping at the edges). A balance
 * or a poise box is created anew instead of being read back. */
void VLPCanvasView::paste()
{
    qDebug("[%s:%d]%s", "vlpcanvasview.cpp", 1212, "paste");
    if (m_clipList.count() == 0)
        return;
    int n = 0;
    int ni = 0;
    g_tCreateType = utensilNameToType(m_clipList[n++]);
    long anew = g_tCreateType == UT_BALANCE || g_tCreateType == UT_POISE_BOX;
    m_bLoading = !anew;
    long ok = createObject();
    m_bLoading = 0;
    if (!ok)
        return;
    VLPUtensil* u = g_pSelectedOne;
    if (!anew) {
        u->readDataFromStringList(m_clipList, n);
        u->readDataFromImageList(m_clipImages, ni);
        u->resetLinkPointer(1);
        u->readDataOK();
    }
    QRect r = u->getRect();
    u->moveBy(m_iCurX - (r.left() + r.right()) / 2, m_iCurY - (r.top() + r.bottom()) / 2);
    m_iCurX += 5;
    m_iCurY += 5;
    if (m_iCurX >= width())
        m_iCurX = 0;
    if (m_iCurY >= height())
        m_iCurY = 0;
    redraw();
    emit mousePressed();
}

void VLPCanvasView::lightAllBurner()
{
    int n = g_utensilList.count();
    for (int i = 0; i < n; i++) {
        VLPUtensil* u = g_utensilList.at(i);
        if (u->getType() == UT_ALCOHOL_BURNER)
            ((VLPAlcoholBurner*)u)->setBurning(true);
    }
    redraw();
}

void VLPCanvasView::blackAllBurner()
{
    int n = g_utensilList.count();
    for (int i = 0; i < n; i++) {
        VLPUtensil* u = g_utensilList.at(i);
        if (u->getType() == UT_ALCOHOL_BURNER)
            ((VLPAlcoholBurner*)u)->setBurning(false);
    }
    redraw();
}

/* The surroundings were changed: tells every piece. */
void VLPCanvasView::expSetupChanged()
{
    int n = g_utensilList.count();
    for (int i = 0; i < n; i++) {
        VLPUtensil* u = g_utensilList.at(i);
        u->envTemperatueChanged();
        u->atmPressureChanged();
        u->atmDensityChanged();
        u->gravityAccelChanged();
    }
    redraw();
}

void VLPCanvasView::procExperimentSetup()
{
    vlpLabSetDialog dlg(this, 0);
    if (dlg.exec() == 1) {
        m_bModified = 1;
        expSetupChanged();
    }
}

/* 属性: the selected piece's dialog, if it has one. */
void VLPCanvasView::procObjectAttribute()
{
    qDebug("[%s:%d]%s", "vlpcanvasview.cpp", 1084, "procObjectAttribute");
    VLPUtensil* u = g_pSelectedOne;
    if (u == 0)
        return;
    switch (u->getType()) {
    case UT_GRADUATED_FLASK: {
        vlpLiangTong dlg((VLPGraduatedFlask*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_PULLEY_GROUP: {
        vlpHuaLun dlg((VLPPulleyGroup*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_GRAPNEL: {
        vlpGouMa dlg((VLPGrapnel*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_BEAKER: {
        vlpShaoBei dlg((VLPBeaker*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_OVERFLOW_CUP: {
        vlpYiShuiBei dlg((VLPOverflowCup*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_WOOD: {
        vlpMuKuai dlg((VLPWood*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_STONE: {
        vlpShiTou dlg((VLPStone*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_MOVING_OBJECT: {
        vlpYunDong dlg((VLPMovingObject*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_FIRE_BALLON: {
        vlpReQiQiu dlg((VLPFireBallon*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_PIGBOAT: {
        vlpQianShuiTing dlg((VLPPigboat*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_TEMP_CARD: {
        vlpWenDuKa dlg((VLPTempCard*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    case UT_NOTE: {
        VLPNote* note = (VLPNote*)u;
        vlpNoteEdit dlg(note->getTextList(), note->getColor(), this, "");
        if (dlg.exec() != 1)
            return;
        note->setTextList(dlg.getLines());
        note->setColor(dlg.getColor());
        break;
    }
    case UT_PICTURE: {
        vlpTuPian dlg((VLPPicture*)u, this, 0);
        if (dlg.exec() != 1)
            return;
        break;
    }
    default:
        return;
    }
    m_bModified = 1;
    g_pSelectedOne->attrChanged();
    redraw();
}

/* Builds the popup menu for the selected piece (or the empty bench). */
void VLPCanvasView::initPopupMenu()
{
    if (m_popup == 0) {
        m_popup = new QPopupMenu(this);
        m_popup->setFont(font());
    }
    m_popup->clear();
    if (g_pSelectedOne == 0) {
        if (m_clipList.count()) {
            m_popup->insertItem(tr(s_strMenu[MENU_PASTE].latin1()), MENU_PASTE);
            m_popup->insertSeparator();
        }
        m_popup->insertItem(tr(s_strMenu[MENU_EXP_SETUP].latin1()), MENU_EXP_SETUP);
        m_popup->insertItem(tr(s_strMenu[MENU_BG_COLOR].latin1()), MENU_BG_COLOR);
        m_popup->insertItem(tr(s_strMenu[MENU_SHOW_GRID].latin1()), MENU_SHOW_GRID);
        m_popup->setItemChecked(MENU_SHOW_GRID, m_bShowGrid != 0);
        return;
    }
    switch (g_pSelectedOne->getType()) {
    case UT_RULER:
        if (((VLPRuler*)g_pSelectedOne)->getStatus() == VLPRuler::RS_LEVEL)
            m_popup->insertItem(tr(s_strMenu[MENU_UPRIGHT].latin1()), MENU_UPRIGHT);
        else
            m_popup->insertItem(tr(s_strMenu[MENU_LEVEL].latin1()), MENU_LEVEL);
        m_popup->insertSeparator();
        break;
    case UT_ALCOHOL_BURNER:
        if (((VLPAlcoholBurner*)g_pSelectedOne)->isBurning())
            m_popup->insertItem(tr(s_strMenu[MENU_BLACK].latin1()), MENU_BLACK);
        else
            m_popup->insertItem(tr(s_strMenu[MENU_LIGHT].latin1()), MENU_LIGHT);
        m_popup->insertSeparator();
        break;
    case UT_GRADUATED_FLASK:
    case UT_BEAKER:
        m_popup->insertItem(tr(s_strMenu[MENU_SLANT].latin1()), MENU_SLANT);
        m_popup->setItemChecked(MENU_SLANT, ((VLPVessel*)g_pSelectedOne)->getStatus() == VLPVessel::VS_SLANT);
        m_popup->insertSeparator();
        break;
    case UT_HOB_DAIS:
        m_popup->insertItem(tr(s_strMenu[MENU_TIE_JIA].latin1()), MENU_TIE_JIA);
        m_popup->setItemChecked(MENU_TIE_JIA, ((VLPHobDais*)g_pSelectedOne)->hasTieJia());
        m_popup->insertItem(tr(s_strMenu[MENU_TIE_QUAN].latin1()), MENU_TIE_QUAN);
        m_popup->setItemChecked(MENU_TIE_QUAN, ((VLPHobDais*)g_pSelectedOne)->hasTieQuan());
        m_popup->insertSeparator();
        break;
    case UT_LIQUID_PIEZ:
        m_popup->insertItem(tr(s_strMenu[MENU_PROBE_UP].latin1()), MENU_PROBE_UP);
        m_popup->insertItem(tr(s_strMenu[MENU_PROBE_DOWN].latin1()), MENU_PROBE_DOWN);
        m_popup->insertItem(tr(s_strMenu[MENU_PROBE_SIDE].latin1()), MENU_PROBE_SIDE);
        m_popup->insertSeparator();
        break;
    case UT_TABLE:
        if (((VLPTable*)g_pSelectedOne)->getStatus() == VLPTable::TS_UPEND)
            m_popup->insertItem(tr(s_strMenu[MENU_PUT_UPRIGHT].latin1()), MENU_PUT_UPRIGHT);
        else
            m_popup->insertItem(tr(s_strMenu[MENU_PUT_UPEND].latin1()), MENU_PUT_UPEND);
        m_popup->insertSeparator();
        break;
    case UT_TINSEL:
        if (((VLPTinsel*)g_pSelectedOne)->getStatus() == VLPTinsel::TS_FLAT)
            m_popup->insertItem(tr(s_strMenu[MENU_HOLLOW].latin1()), MENU_HOLLOW);
        else
            m_popup->insertItem(tr(s_strMenu[MENU_SOLID].latin1()), MENU_SOLID);
        m_popup->insertSeparator();
        break;
    default:
        break;
    }
    m_popup->insertItem(tr(s_strMenu[MENU_COPY].latin1()), MENU_COPY);
    m_popup->insertItem(tr(s_strMenu[MENU_CUT].latin1()), MENU_CUT);
    m_popup->insertItem(tr(s_strMenu[MENU_DELETE].latin1()), MENU_DELETE);
    switch (g_pSelectedOne->getType()) {
    case UT_GRADUATED_FLASK:
    case UT_PULLEY_GROUP:
    case UT_GRAPNEL:
    case UT_BEAKER:
    case UT_OVERFLOW_CUP:
    case UT_WOOD:
    case UT_STONE:
    case UT_MOVING_OBJECT:
    case UT_FIRE_BALLON:
    case UT_PIGBOAT:
    case UT_TEMP_CARD:
    case UT_NOTE:
    case UT_PICTURE:
        m_popup->insertSeparator();
        m_popup->insertItem(tr(s_strMenu[MENU_ATTRIBUTE].latin1()), MENU_ATTRIBUTE);
        break;
    default:
        break;
    }
}

/* The pen stayed down: the popup menu. */
void VLPCanvasView::procLongPress()
{
    m_bPressed = 0;
    m_longPressTimer->stop();
    initPopupMenu();
#ifdef NOAH_HOST_RESIZE
    /* the vendor's place is for the window's on the device */
    switch (m_popup->exec(QPoint(m_iCurX + 10, m_iCurY + 20) + noahWindowShift(this), 0)) {
#else
    switch (m_popup->exec(QPoint(m_iCurX + 10, m_iCurY + 20), 0)) {
#endif
    case MENU_SHOW_GRID:   setShowGrid(!m_bShowGrid); break;
    case MENU_EXP_SETUP:   procExperimentSetup(); break;
    case MENU_UPRIGHT:
    case MENU_LEVEL:       ((VLPRuler*)g_pSelectedOne)->changeStatus(); break;
    case MENU_BLACK:
    case MENU_LIGHT:       ((VLPAlcoholBurner*)g_pSelectedOne)->setBurning(!((VLPAlcoholBurner*)g_pSelectedOne)->isBurning()); break;
    case MENU_SLANT:
        ((VLPVessel*)g_pSelectedOne)->changeStatus();
        toLinkFirstUtensil(g_pSelectedOne);
        break;
    case MENU_COPY:        copy(); break;
    case MENU_CUT:         cut(); break;
    case MENU_PASTE:       paste(); break;
    case MENU_TIE_JIA:     ((VLPHobDais*)g_pSelectedOne)->setTieJia(!((VLPHobDais*)g_pSelectedOne)->hasTieJia()); break;
    case MENU_TIE_QUAN:    ((VLPHobDais*)g_pSelectedOne)->setTieQuan(!((VLPHobDais*)g_pSelectedOne)->hasTieQuan()); break;
    case MENU_DELETE:      deleteObject(1); goto done;
    case MENU_ATTRIBUTE:   procObjectAttribute(); break;
    case MENU_BG_COLOR:    procBackgroundColor(); break;
    case MENU_PROBE_UP:    ((VLPLiquidPiez*)g_pSelectedOne)->setProbeDirection(VLPLiquidPiez::PD_DOWN); break;
    case MENU_PROBE_DOWN:  ((VLPLiquidPiez*)g_pSelectedOne)->setProbeDirection(VLPLiquidPiez::PD_UP); break;
    case MENU_PROBE_SIDE:  ((VLPLiquidPiez*)g_pSelectedOne)->setProbeDirection(VLPLiquidPiez::PD_SIDE); break;
    case MENU_PUT_UPRIGHT: ((VLPTable*)g_pSelectedOne)->setStatus(VLPTable::TS_UPRIGHT); break;
    case MENU_PUT_UPEND:   ((VLPTable*)g_pSelectedOne)->setStatus(VLPTable::TS_UPEND); break;
    case MENU_HOLLOW:      ((VLPTinsel*)g_pSelectedOne)->setStatus(VLPTinsel::TS_ROUND); break;
    case MENU_SOLID:       ((VLPTinsel*)g_pSelectedOne)->setStatus(VLPTinsel::TS_FLAT); break;
    default: break;
    }
    redraw();
done:
    if (m_bWasPlaying)
        play();
}

/* The .vlp file: FILE_FLAG with FILE_VERSION, the save time, the
 * surroundings, the bench's settings, the number of pieces, then each
 * piece's type name and data. The pictures go to the file res. */
void VLPCanvasView::saveToFile(const QString& file, const char* res)
{
    QStringList list;
    QValueList<QImage> imgs;
    imgs.clear();
    list.clear();
    list.append(QString("%1%2").arg(QString(FILE_FLAG)).arg(QString(FILE_VERSION)));
    list.append(QDateTime::currentDateTime().toString());
    list.append(QString::number(g_dbEnvTemperatue));
    list.append(QString::number(g_dbAtmPressure));
    list.append(QString::number(g_dbAtmDensity));
    list.append(QString::number(g_dbGravityAccel));
    list.append(QString::number(m_bgColor.rgb() & 0xffffff, 10));
    list.append(QString::number(m_bPlaying, 10));
    list.append(QString::number(m_bShowGrid, 10));
    list.append(QString::number(g_utensilList.count(), 10));
    int count = g_utensilList.count();
    for (int i = 0; i < count; i++) {
        VLPUtensil* u = g_utensilList.at(i);
        list.append(QString(UTENSIL_TYPE_NAME[u->getType()]));
        u->saveDataToStringList(list);
        u->saveDataToImageList(imgs);
    }
    list.append(QString("<<END>>"));
    saveDataToFile(file, list);
    saveImageToFile(res, imgs);
    m_bModified = 0;
}

void VLPCanvasView::openFromFile(const QString& file, const char* res)
{
    newProject();
    stop();
    QValueList<QImage> imgs;
    QStringList list;
    int n = 0;
    int ni = 0;
    readImageFromFile(res, imgs);
    readDataFromFile(file, list);
    QString head = list[n++];
    if (head.find(FILE_FLAG, 0) != 0) {
        NK2MessageBox::warning(this, "", tr("\xce\xc4\xbc\xfe\xb1\xea\xd6\xbe\xb2\xbb\xd5\xfd\xc8\xb7\xa3\xac\xb2\xbb\xc4\xdc\xbd\xf8\xd0\xd0\xb4\xa6\xc0\xed\xa3\xa1"  /* 文件标志不正确，不能进行处理！ */),
                               QString::null, QString::null, QString::null);
        return;
    }
    head.remove(0, strlen(FILE_FLAG));
    if (head.compare(QString(FILE_VERSION)) > 0) {
        NK2MessageBox::warning(this, "", tr("\xb4\xcb\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xcc\xab\xb8\xdf\xa3\xac\xb2\xbb\xc4\xdc\xbd\xf8\xd0\xd0\xb4\xa6\xc0\xed\xa3\xa1"  /* 此文件版本太高，不能进行处理！ */),
                               QString::null, QString::null, QString::null);
        return;
    }
    g_strFileVersion = head;
    n++;                                /* the save time */
    g_dbEnvTemperatue = list[n++].toDouble();
    g_dbAtmPressure = list[n++].toDouble();
    g_dbAtmDensity = list[n++].toDouble();
    g_dbGravityAccel = list[n++].toDouble();
    m_bgColor = QColor(list[n++].toInt());
    m_bPlaying = list[n++].toInt();
    m_bShowGrid = list[n++].toInt();
    int count = list[n++].toInt();
    QString unused("");
    m_bLoading = 1;
    for (int i = 0; i < count; i++) {
        g_tCreateType = utensilNameToType(list[n++]);
        if (g_tCreateType == UT_NULL) {
            NK2MessageBox::warning(this, "", tr("\xce\xc4\xbc\xfe\xca\xfd\xbe\xdd\xb3\xf6\xb4\xed\xa3\xa1"  /* 文件数据出错！ */),
                                   QString::null, QString::null, QString::null);
            m_bLoading = 0;
            newProject();
            return;
        }
        if (!createObject()) {
            NK2MessageBox::warning(this, "", tr("\xb4\xb4\xbd\xa8\xc6\xf7\xbc\xfe\xb3\xf6\xb4\xed\xa3\xa1"  /* 创建器件出错！ */),
                                   QString::null, QString::null, QString::null);
            m_bLoading = 0;
            newProject();
            return;
        }
        g_pSelectedOne->readDataFromStringList(list, n);
        g_pSelectedOne->readDataFromImageList(imgs, ni);
    }
    for (int i = 0; i < count; i++)
        g_utensilList.at(i)->resetLinkPointer(0);
    for (int i = 0; i < count; i++)
        g_utensilList.at(i)->readDataOK();
    g_tCreateType = UT_NULL;
    g_pSelectedOne = 0;
    m_bLoading = 0;
    drawGrid();
    redraw();
    /* play() and stop() act only on a change */
    if (m_bPlaying) {
        m_bPlaying = 0;
        play();
    } else {
        m_bPlaying = 1;
        stop();
    }
    m_bModified = 0;
}
