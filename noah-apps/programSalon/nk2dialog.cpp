#include "nk2pub.h"
#include "nk2dialog.h"
#include "nk2skinbutton.h"
#include "mytoolbar.h"

#include <qapplication.h>
#include <qlayout.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>   /* QTLWExtra::qwsManager */

#include <string.h>   /* strcmp */
#include <stdlib.h>   /* getenv */

static QString s_nk2sep = "  ";

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

NK2Dialog::NK2Dialog(QWidget *parent, const char *name,
                     uint flags, bool modal, uint f)
    : NMQDialog(parent, name, modal, f, (flags ^ 1) & 1),
      m_flags(flags),            /* +212 */
      m_centralLayout(0)         /* +224 */
{
    m_inLoop = 0;
    initUI();
}

NK2Dialog::~NK2Dialog()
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

void NK2Dialog::initUI()
{
    setBackgroundPixmap(QPixmap(QString(getenv("OPIEDIR")) + "/pics/np1000/systemsettings/bg.png"));
    /* wFlags shaping (vendor manipulates widget_flags@+60 raw; setWFlags
     * is |= and clearWFlags &= ~ in this Qt — exact equivalents): */
    if (m_flags & WType_Popup)                    /* bit 2 */
        setWFlags(WStyle_Minimize);
    else
        clearWFlags(WStyle_Minimize);                    /* &= ~512 (li -513) */
    if (m_flags & WType_Desktop)                  /* bit 3 */
        setWFlags(WStyle_ContextHelp);            /* 16384 */
    else
        clearWFlags(WStyle_ContextHelp);                  /* &= ~16384 (li -16385) */

    m_btnBase = 0;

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
/* caption machinery */
/* ------------------------------------------------------------------ */

void NK2Dialog::setCaption(const QString &c)
{
    m_caption = c;
    resetCaption();
}

void NK2Dialog::resetCaption()
{
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;   /* 22 px per title button */
    int len = s.length();                 /* vendor: QStringData::len @+12 */
    while (budget < fm.width(s, -1) && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }
    QWidget::setCaption(s);
}

void NK2Dialog::repaintTitleBar()
{
    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager* mgr = topData()->qwsManager;
    QPaintEvent* ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
}

/* ------------------------------------------------------------------ */
/* titlebar child tracking (connect targets — vendor moc slots) */
/* ------------------------------------------------------------------ */

void NK2Dialog::titleBarChildInserted(QWidget *w)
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

void NK2Dialog::titleBarChildRemoved(QWidget *w)
{
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

/* ------------------------------------------------------------------ */
/* WindowDecorationInterface button plumbing */
/* ------------------------------------------------------------------ */

int NK2Dialog::buttonNo(WindowDecorationInterface::Button b) const
{
    int n = b - 4;          /* kept in a register (vendor s1) */
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Dialog::GetButtonImage(WindowDecorationInterface::Button b,
                                 int state) const
{
    if ((unsigned)(b - 4) >= 16)    /* the base call first (layout) */
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    QImage img;
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        NK2SkinButton::E_STATE which =
            btn->testWState(WState_Disabled)
                ? NK2SkinButton::ES_State2
                : ((state ^ 3) == 0 ? NK2SkinButton::ES_State1
                                    : NK2SkinButton::ES_State0);
        img = *btn->pixmap(which);
    }
    img.setAlphaBuffer(true);
    return img;
}

void NK2Dialog::ButtonClicked(WindowDecorationInterface::Button b)
{
    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && !btn->testWState(WState_Disabled))
        btn->click(QPoint(0, -1));
}

int NK2Dialog::GetButtonWidth(WindowDecorationInterface::Button b)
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

int NK2Dialog::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
}

QString NK2Dialog::GetButtonTip(WindowDecorationInterface::Button b)
{
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);   /* base call laid out first */
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString::null;
}

/* ------------------------------------------------------------------ */
/* events */
/* ------------------------------------------------------------------ */

void NK2Dialog::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == 4096 || e->key() == 4100) {
        close(false);
        if (m_flags & 0x40)
            qApp->quit();
    }
    QDialog::keyPressEvent(e);
}

void NK2Dialog::resizeEvent(QResizeEvent *e)
{
    resetCaption();
    NMQDialog::resizeEvent(e);
}

void NK2Dialog::closeEvent(QCloseEvent *e)
{
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    NMQDialog::closeEvent(e);
}

void NK2Dialog::hide()
{
    NMQDialog::hide();
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

/* ------------------------------------------------------------------ */
/* exec */
/* ------------------------------------------------------------------ */

int NK2Dialog::exec()
{
    return NMQDialog::exec(false);
}

int NK2Dialog::exec(bool b)
{
    if (!(getWFlags() & WType_Modal))
        qWarning("NK2Dialog::exec: Calling this function for a modeless "
                 "dialog makes no sense");
    setResult(0);
    if (b)
        showMaximized();
    else
        show();
    if ((getWFlags() & WType_Modal) && !m_inLoop) {
        m_inLoop = 1;
        qApp->enter_loop();
    }
    return result();               /* QDialog::rescode */
}

/* ------------------------------------------------------------------ */
/* misc */
/* ------------------------------------------------------------------ */

void NK2Dialog::setCentralWidget(QWidget *w)
{
    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

bool NK2Dialog::taskbarIsVisible()
{
    return (m_flags & 1) == 0;
}

MyToolBar *NK2Dialog::customBar() const
{
    return m_customBar;
}

/* Nobody calls it; the name is ours. */
void NK2Dialog::setQuitOnEsc()
{
    if (!(m_flags & 0x40))
        m_flags |= 0x40;
}

/* Forwards to the title bar's MyToolBar. */
void NK2Dialog::setChildNo(QObject* o, int no)
{
    m_customBar->setChildNo(o, no);
}
