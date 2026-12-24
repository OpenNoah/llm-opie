#include "nk2window.h"
#include "nk2skinbutton.h"
#include "mytoolbar.h"

#include <qapplication.h>
#include <qlayout.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>   /* QTLWExtra::qwsManager */

#include <string.h>   /* strcmp */

static QString s_nk2sep = "  ";   /* unused, as in nk2dialog.cpp */

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

/* Nobody calls it. */
NK2Window::NK2Window(QWidget *parent, const char *name, uint flags, uint f)
    : NMQWidget(parent, name, f | WType_TopLevel | WStyle_Dialog,
                (flags ^ 1) & 1),
      m_flags(flags),            /* +200 */
      m_centralLayout(0)         /* +212 */
{
    initUI();
}

NK2Window::~NK2Window()
{

    if (m_customBar) {
        delete m_customBar;
        m_customBar = 0;
    }
    if (m_centralLayout) {
        delete m_centralLayout;
        m_centralLayout = 0;
    }
}

/* ------------------------------------------------------------------ */

/* ------------------------------------------------------------------ */

void NK2Window::initUI()
{
    m_execResult = 0;                                /* +224 */

    /* wFlags shaping (widget_flags@+60 raw; WType_Popup=0x4 /
     * WType_Desktop=0x8 exactly): */
    if (m_flags & WType_Popup)                    /* bit 2 */
        setWFlags(WStyle_Minimize);
    else
        clearWFlags(WStyle_Minimize);                    /* &= ~512 (li -513) */
    if (m_flags & WType_Desktop)                  /* bit 3 */
        setWFlags(WStyle_ContextHelp);            /* 16384 */
    else
        clearWFlags(WStyle_ContextHelp);                  /* &= ~16384 (li -16385) */

    m_inLoop = 0;                                /* +216 */

    m_btnBase = 0;                                /* +204 — stored in the
                                                     connect's delay slot */

    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));

    QFont f = font();                             /* vendor: raw +104 copy */
    f.setPointSize(12);
    setFont(f);

    m_customBar = new MyToolBar(0, 0);
    m_customBar->hide();
    connect(m_customBar, SIGNAL(widgetChildInserted(QWidget *)),
            this, SLOT(titleBarChildInserted(QWidget *)));
    connect(m_customBar, SIGNAL(widgetChildRemoved(QWidget *)),
            this, SLOT(titleBarChildRemoved(QWidget *)));
    m_customBar->setCanAddCustom(0);
    QTimer::singleShot(50, this, SLOT(repaintTitleBar()));
}

/* ------------------------------------------------------------------ */

/* ------------------------------------------------------------------ */

void NK2Window::setCaption(const QString &c)
{

    m_caption = c;
    resetCaption();
}

void NK2Window::resetCaption()
{

    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;   /* 22 px per title button */
    int len = s.length();
    while (budget < fm.width(s, -1) && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }

    QWidget::setCaption(s);
}

void NK2Window::repaintTitleBar()
{

    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager* mgr = topData()->qwsManager;
    QPaintEvent* ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
}

/* ------------------------------------------------------------------ */
/* titlebar child tracking (connect targets — the vendor's moc slots) */
/* ------------------------------------------------------------------ */

void NK2Window::titleBarChildInserted(QWidget *w)
{

    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0) {
        ((NK2SkinButton *)w)->setCaptionButton(true);
        connect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    }
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

void NK2Window::titleBarChildRemoved(QWidget *w)
{

    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

/* ------------------------------------------------------------------ */
/* WindowDecorationInterface button plumbing (NK2Widget's bodies) */
/* ------------------------------------------------------------------ */

int NK2Window::buttonNo(WindowDecorationInterface::Button b) const
{

    int n = b - 4;          /* kept in a register (vendor s1) */
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Window::GetButtonImage(WindowDecorationInterface::Button b,
                                 int state) const
{

    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonImage(b, state);   /* base call laid out first */
    QImage img;          /* constructed before the lookup */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        NK2SkinButton::E_STATE which =
            btn->testWState(WState_Disabled)
                ? NK2SkinButton::ES_State2
                : ((state ^ 3) == 0 ? NK2SkinButton::ES_State1
                                    : NK2SkinButton::ES_State0);
        QPixmap* pm = btn->pixmap(which);
        if (pm && !pm->isNull())                /* vendor: pixmap() twice */
            img = *btn->pixmap(which);
    }
    img.setAlphaBuffer(true);
    return img;
}

void NK2Window::ButtonClicked(WindowDecorationInterface::Button b)
{

    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && !btn->testWState(WState_Disabled))
        btn->click(QPoint(0, -1));
}

int NK2Window::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (GetCustomButtons() <= 0)
        return NMTitleButtonsInterface::GetButtonWidth(b);
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonWidth(b);
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        QPixmap* pm = btn->pixmap(NK2SkinButton::ES_State0);
        if (pm)
            return pm->width();
    }
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

int NK2Window::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{

    (void)b;
    return 2;
}

QString NK2Window::GetButtonTip(WindowDecorationInterface::Button b)
{

    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);   /* base call laid out first */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString::null;
}

/* ------------------------------------------------------------------ */
/* the dialog protocol, re-implemented on the widget base */
/* ------------------------------------------------------------------ */

void NK2Window::done(int r)
{

    hide();
    m_execResult = r;
    if (qApp->mainWidget() == this)
        qApp->quit();
    if (getWFlags() & WDestructiveClose)
        delete this;
}

void NK2Window::accept()
{

    done(1);
}

void NK2Window::reject()
{

    done(0);
}

/* ------------------------------------------------------------------ */
/* events */
/* ------------------------------------------------------------------ */

void NK2Window::keyPressEvent(QKeyEvent *e)
{

    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100) {
        close(false);
        if (m_flags & 0x40)
            qApp->quit();
    }
    NMQWidget::keyPressEvent(e);
}

void NK2Window::resizeEvent(QResizeEvent *e)
{

    resetCaption();
    NMQWidget::resizeEvent(e);
}

void NK2Window::closeEvent(QCloseEvent *e)
{

    qDebug("NK2Window::closeEvent(QCloseEvent *ev)");
    NMQWidget::closeEvent(e);
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

void NK2Window::hide()
{

    NMQWidget::hide();
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

/* ------------------------------------------------------------------ */
/* misc */
/* ------------------------------------------------------------------ */

bool NK2Window::taskbarIsVisible()
{

    return (m_flags & 1) == 0;
}

void NK2Window::setCentralWidget(QWidget *w)
{

    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

MyToolBar *NK2Window::customBar() const
{

    return m_customBar;
}

/* Nobody calls it; the name is ours. */
void NK2Window::setQuitOnEsc()
{
    if (!(m_flags & 0x40))
        m_flags |= 0x40;
}

/* Forwards to the title bar's MyToolBar. */
void NK2Window::setChildNo(QObject* o, int no)
{
    m_customBar->setChildNo(o, no);
}

/* Shows the window (maximized if asked), runs a local event loop once,
 * and returns what done() stored. */
int NK2Window::exec(bool maximized)
{
    if (maximized)
        showMaximized();
    else
        show();
    if (!m_inLoop) {
        m_inLoop = 1;
        qApp->enter_loop();
    }
    return m_execResult;
}
