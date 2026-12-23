/*
 * ksmainwindow.cpp: see ksmainwindow.h. Reconstructed from the vendor binary.
 */
#include <string.h>
#include <qbuttongroup.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qradiobutton.h>
#include <qtextcodec.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "ksmainwindow.h"
#include "kssearchdict.h"
#include "ksselectdict.h"
#include "ksattributewnd.h"
#include "ksattrlistwnd.h"
#include "kswaiting.h"
#include "nmcommonwidget.h"

/* The picture buttons of the start window: search and settings. */
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#include <qpe/noahpage.h>
#define SEARCH_X    (227 + m_dx)
#define SET_X       (274 + m_dx)
#else
#define SEARCH_X    227
#define SET_X       274
#endif
#define BUTTON_Y    50
#define BUTTON_W    34
#define BUTTON_H    20

/* Positions of the radio buttons. */
static const struct {
    int x, y;
} s_kindPos[KS_KIND_COUNT] = {
    { 2, 82 }, { 58, 82 }, { 114, 82 }, { 170, 82 }, { 244, 82 },
};

KSMainWindow::KSMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_isWaiting(FALSE)
{
    setCaption(tr("诺亚词霸"));
    setFixedSize(320, 214);
#ifdef NOAH_HOST_RESIZE
    m_dx = 0;
    m_edit = 0;
#endif
    m_searchPressed = FALSE;
    m_setPressed = FALSE;
    m_isList = FALSE;
    m_waiting = 0;
    setBackgroundPixmap(QPixmap(Dict_qembed_findData("/pics/np1000/dict/NP_UDSTECH_BG.png")));
    gs_bHideflag = FALSE;
    m_edit = new QLineEdit(this);
    m_edit->setGeometry(24, 48, 176, 24);
    m_edit->setAlignment(AlignLeft | AlignVCenter);
    m_edit->setDefInputMethods(0x38ff, g_inputmethod);
    m_edit->setFrame(FALSE);
    m_edit->setMaxLength(30);
    setSubControlBG(m_edit);
    QButtonGroup *group = new QButtonGroup(this);
    group->setGeometry(0, 0, 320, 20);
    group->setTitle("");
    setSubControlBG(group);
    group->setButton(0);
    group->hide();
    connect(group, SIGNAL(clicked(int)), this, SLOT(procBoundGroupChange(int)));
    QString texts[KS_KIND_COUNT] = {
        QObject::tr("wordhead"), QObject::tr("sentence"), QObject::tr("phrase"),
        QObject::tr("same"), QObject::tr("reverse")
    };
    for (int i = 0; i < KS_KIND_COUNT; i++) {
        m_kind[i] = new QRadioButton(this);
        if (i == g_KS_ptGlobalVar->kind)
            m_kind[i]->setChecked(TRUE);
        else
            m_kind[i]->setChecked(FALSE);
        m_kind[i]->setGeometry((s_kindPos + i)->x, (s_kindPos + i)->y, 100, 20);
        setSubControlBG(m_kind[i]);
        m_kind[i]->setText(texts[i]);
        group->insert(m_kind[i]);
    }
    m_searchDict = 0;
    m_selectDict = 0;
    m_attributeWnd = 0;
    m_attrListWnd = 0;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    setFocusProxy(m_edit);
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this);         /* laid out in resizeEvent */
#endif
    showMaximized();
}

void KSMainWindow::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    if (m_searchPressed)
        p.drawPixmap(SEARCH_X, BUTTON_Y,
                     QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_udstech_btn_clk.png")));
    else
        p.drawPixmap(SEARCH_X, BUTTON_Y,
                     QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_udstech_btn.png")));
    if (m_setPressed)
        p.drawPixmap(SET_X, BUTTON_Y,
                     QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_set_btn_clk.png")));
    else
        p.drawPixmap(SET_X, BUTTON_Y,
                     QPixmap(Dict_qembed_findData("/pics/np1000/dict/dui_set_btn.png")));
    p.end();
}

bool KSMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (g_isMainWndFlag || !m_isList) {
            if (isVisible()) {
                QTimer::singleShot(200, this, SLOT(ShowInputMethod()));
                m_isList = FALSE;
            }
        }
    } else if (e->type() == QEvent::WindowDeactivate) {
        if (isVisible()) {
            g_inputmethod = m_edit->getCurrentInputMethod();
            Global::hideInputMethod();
            QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
            m_edit->clearFocus();
        }
    } else if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Enter:
            procReleased();
            break;
        }
    }
    return NMQWidget::event(e);
}

void KSMainWindow::mouseReleaseEvent(QMouseEvent *e)
{
    if (e->x() >= SEARCH_X && e->x() < SEARCH_X + 35 && e->y() >= BUTTON_Y && e->y() < BUTTON_Y + 21) {
        m_searchPressed = FALSE;
        repaint(SEARCH_X, BUTTON_Y, BUTTON_W, BUTTON_H);
        procReleased();
    }
    if (e->x() >= SET_X && e->x() < SET_X + 35 && e->y() >= BUTTON_Y && e->y() < BUTTON_Y + 21) {
        m_setPressed = FALSE;
        repaint(SET_X, BUTTON_Y, BUTTON_W, BUTTON_H);
        procSetBtnReleased();
    }
    NMQWidget::mouseReleaseEvent(e);
}

/* Searches the word typed. Vendor quirk: a word in Japanese, Korean or Russian
   keeps its language, which only the multi-language dictionary knows. */
void KSMainWindow::procReleased()
{
    g_KS_ptGlobalVar->word = QString(QTextCodec::codecForName("gbk")->fromUnicode(m_edit->text()));
    g_KS_ptGlobalVar->text = m_edit->text();
    if (g_KS_ptGlobalVar->word.isEmpty() || g_KS_ptGlobalVar->word.isNull())
        return;
    const QChar *p = g_KS_ptGlobalVar->word.unicode();
    g_KS_ptGlobalVar->language = KS_NMwcLan(g_KS_ptGlobalVar->text.at(0).unicode());
    if (g_KS_ptGlobalVar->language < KS_JAPANESE) {
        if (p->unicode() < 0x80)
            g_KS_ptGlobalVar->language = KS_ENGLISH;
        else
            g_KS_ptGlobalVar->language = KS_CHINESE;
    }
    switch (g_KS_ptGlobalVar->kind) {
    case KS_WORD:
        procSearchByWord();
        break;
    case KS_SENTENCE:
        m_isList = FALSE;
        procEnterAttributeWnd();
        break;
    case KS_PHRASE:
    case KS_SAME:
    case KS_REVERSE:
        m_isList = TRUE;
        procEnterAttrListWnd();
        break;
    }
}

void KSMainWindow::procSearchByWord()
{
    if (m_searchDict) {
        delete m_searchDict;
        m_searchDict = 0;
    }
    m_searchDict = new KSSearchDict(this, "searchall-SearchResult", WType_TopLevel | WStyle_Dialog);
    procSearchWating();
    m_searchDict->init();
    procSearchFinish();
    m_searchDict->raise();
}

void KSMainWindow::procSearchFinish()
{
    if (m_isWaiting) {
        m_isWaiting = FALSE;
        m_waiting->close();
        if (m_waiting) {
            delete m_waiting;
            m_waiting = 0;
        }
    }
}

void KSMainWindow::mousePressEvent(QMouseEvent *e)
{
    if (e->x() >= SEARCH_X && e->x() < SEARCH_X + 35 && e->y() >= BUTTON_Y && e->y() < BUTTON_Y + 21) {
        m_searchPressed = TRUE;
        repaint(SEARCH_X, BUTTON_Y, BUTTON_W, BUTTON_H);
    }
    if (e->x() >= SET_X && e->x() < SET_X + 35 && e->y() >= BUTTON_Y && e->y() < BUTTON_Y + 21) {
        m_setPressed = TRUE;
        repaint(SET_X, BUTTON_Y, BUTTON_W, BUTTON_H);
    }
    NMQWidget::mousePressEvent(e);
}

/* Vendor quirk: m_searchDict and m_selectDict are left to Qt. */
KSMainWindow::~KSMainWindow()
{
    if (m_attributeWnd)
        delete m_attributeWnd;
    m_attributeWnd = 0;
    if (m_attrListWnd)
        delete m_attrListWnd;
    m_attrListWnd = 0;
}

void KSMainWindow::setSubControlBG(QWidget *w)
{
    if (w->parentWidget()->backgroundPixmap()) {
        w->setBackgroundPixmap(*w->parentWidget()->backgroundPixmap());
        w->setBackgroundOrigin(ParentOrigin);
    }
}

void KSMainWindow::closeEvent(QCloseEvent *e)
{
    NMQWidget::closeEvent(e);
}

void KSMainWindow::procEnterAttributeWnd()
{
    char word[256];
    memset(word, 0, sizeof(word));
    strcpy(word, g_KS_ptGlobalVar->word.ascii());
    unsigned int index = Lmec_GetEntryIndexByHeadword(word, 0);
    if (m_attributeWnd) {
        delete m_attributeWnd;
        m_attributeWnd = 0;
    }
    m_attributeWnd = new KSAttributeWnd(this, "searchall-attrexample", WType_TopLevel | WStyle_Dialog);
    m_attributeWnd->init(index);
    m_attributeWnd->raise();
}

void KSMainWindow::setFocusWnd()
{
    if (m_attrListWnd) {
        setFocusProxy(m_attrListWnd);
        m_attrListWnd->raise();
        qApp->processEvents();
    }
    g_isMainWndFlag = TRUE;
}

void KSMainWindow::procEnterAttrListWnd()
{
    if (m_attributeWnd == 0)
        m_attributeWnd = new KSAttributeWnd(this, "searchall-attrexample",
                                            WType_TopLevel | WStyle_Dialog);
    if (m_attrListWnd == 0)
        m_attrListWnd = new KSAttrListWnd(this, "searchall-attrword", WType_TopLevel | WStyle_Dialog);
    m_attrListWnd->init();
    m_attrListWnd->m_attributeWnd = m_attributeWnd;
    m_attrListWnd->raise();
}

void KSMainWindow::procSetBtnReleased()
{
    if (m_selectDict) {
        delete m_selectDict;
        m_selectDict = 0;
    }
    m_selectDict = new KSSelectDict(this, "Customize", WType_TopLevel | WStyle_Dialog);
    m_selectDict->showMaximized();
}

void KSMainWindow::ShowInputMethod()
{
    if (!gs_bHideflag) {
        m_edit->setFocus();
        QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
        Global::showInputMethod();
    } else {
        gs_bHideflag = FALSE;
    }
}

void KSMainWindow::procSearchWating()
{
    gs_bHideflag = TRUE;
    m_isWaiting = TRUE;
    m_waiting = new KSWaiting(this, "Ks-Waitingwin");
    m_waiting->show();
    qApp->processEvents();
}

void KSMainWindow::procBoundGroupChange(int id)
{
    if (id < KS_KIND_COUNT)
        g_KS_ptGlobalVar->kind = id;
}

#ifdef NOAH_HOST_RESIZE
/* The content keeps its size, centred at the top; the stripes of the
   background, 10 pixels each, go on around it. */
void KSMainWindow::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (!m_edit)
        return;
    const QImage bg = QImage(Dict_qembed_findData("/pics/np1000/dict/NP_UDSTECH_BG.png")).convertDepth(32);
    if (bg.isNull())
        return;
    const int dx = QMAX((width() - bg.width()) / 20, 0) * 10;
    if (dx == m_dx && width() == 320 && height() == 214)
        return;
    m_dx = dx;
    QImage img(width(), height(), 32);
    for (int y = 0; y < img.height(); y++) {
        const QRgb *from = (const QRgb *)bg.scanLine(QMIN(y, bg.height() - 1));
        QRgb *to = (QRgb *)img.scanLine(y);
        for (int x = 0; x < img.width(); x++) {
            const int sx = x - dx;
            to[x] = from[sx < 0 ? x % 10 : sx < bg.width() ? sx : bg.width() - 10 + sx % 10];
        }
    }
    QPixmap pm;
    pm.convertFromImage(img);
    setBackgroundPixmap(pm);
    m_edit->move(24 + dx, 48);
    setSubControlBG(m_edit);
    for (int i = 0; i < KS_KIND_COUNT; i++) {
        m_kind[i]->move(s_kindPos[i].x + dx, s_kindPos[i].y);
        setSubControlBG(m_kind[i]);
    }
}
#endif
