// NK2Window (see nk2window.h). Vendor object 1 (0x420bc0..0x422380).

#include "nk2window.h"
#include "nk2skinbutton.h"
#include <qapplication.h>
#include <qlayout.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>
#include <qpe/global.h>
#include <string.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qlistview.h>
#include <qobjectlist.h>
#endif

// Vendor: a file static that nothing uses (six spaces).
static QString s_blank("  ");

void NK2Window::repaintTitleBar()
{
    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager *mgr = topData()->qwsManager;
    QPaintEvent *ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
}

int NK2Window::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

void NK2Window::setCloseForAppQuit()
{
    if (!(m_flags & 0x40))
        m_flags |= 0x40;
}

MyToolBar *NK2Window::customBar() const
{
    return m_customBar;
}

void NK2Window::initUI()
{
    if (m_flags & 4)
        setWFlags(WStyle_Minimize);
    else
        clearWFlags(WStyle_Minimize);
    m_inLoop = 0;
    m_btnBase = 0;
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    QFont f = font();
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
    return 0;
}

void NK2Window::ButtonClicked(WindowDecorationInterface::Button b)
{
    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    // A press is taken once; the flag is held for at most 5 s.
    if (!m_btnClicked) {
        m_btnClicked = TRUE;
        if (m_btnTimer->isActive())
            m_btnTimer->stop();
        m_btnTimer->start(5000, TRUE);
        NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
        if (btn && btn->isEnabled())
            btn->click(QPoint(0, -1));
        m_btnClicked = FALSE;
        if (m_btnTimer->isActive())
            m_btnTimer->stop();
    }
}

void NK2Window::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return) {
        close(FALSE);
        if (m_flags & 0x40)
            qApp->quit();
    }
    NMQWidget::keyPressEvent(e);
}

int NK2Window::buttonNo(WindowDecorationInterface::Button b) const
{
    int n = b - 4;
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

QImage NK2Window::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    QImage img;
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        NK2SkinButton::E_STATE which;
        if (!btn->isEnabled())
            which = NK2SkinButton::ES_Disabled;
        else if (state == 3)
            which = (NK2SkinButton::E_STATE)(m_btnClicked == FALSE);
        else
            which = NK2SkinButton::ES_Normal;
        img = *btn->pixmap(which);
    }
    return img;
}

void NK2Window::setCaption(const QString &c)
{
    m_caption = c;
    resetCaption();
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
    if (m_btnTimer) {
        delete m_btnTimer;
        m_btnTimer = 0;
    }
}

NK2Window::NK2Window(QWidget *parent, const char *name, ulong flags, uint f)
    : NMQWidget(parent, name, f | WType_TopLevel | WStyle_Dialog, (flags & 1) ^ 1),
      m_flags(flags), m_centralLayout(0)
{
    initUI();
    m_btnClicked = FALSE;
    m_btnTimer = new QTimer(this);
    connect(m_btnTimer, SIGNAL(timeout()), this, SLOT(resetTitleBtnClicked()));
#ifdef NOAH_HOST_RESIZE
    m_page = new NoahPage(this);
#endif
}

QString NK2Window::GetButtonTip(WindowDecorationInterface::Button b)
{
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString::null;
}

void NK2Window::resetCaption()
{
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 28;
    int len = s.length();
    while (fm.width(s) > budget && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }
    QWidget::setCaption(s);
}

void NK2Window::setChildNo(QWidget *w, long no)
{
    m_customBar->setChildNo(w, no);
}

void NK2Window::closeEvent(QCloseEvent *e)
{
    Global::hideInputMethod();
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
    QWidget::closeEvent(e);
}

void NK2Window::setCentralWidget(QWidget *w)
{
    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

void NK2Window::titleBarChildInserted(QWidget *w)
{
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0) {
        ((NK2SkinButton *)w)->setCaptionButton(TRUE);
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

void NK2Window::resizeEvent(QResizeEvent *e)
{
    resetCaption();
#ifdef NOAH_HOST_RESIZE
    // The lists with a hidden second column: the first one is as wide as the window.
    QObjectList *lists = queryList("QListView");
    QObjectListIt it(*lists);
    for (; it.current(); ++it) {
        QListView *list = (QListView *)it.current();
        if (list->columns() > 1)
            list->setColumnWidth(0, width());
    }
    delete lists;
#endif
    NMQWidget::resizeEvent(e);
}

void NK2Window::resetTitleBtnClicked()
{
    m_btnTimer->stop();
    m_btnClicked = FALSE;
}
