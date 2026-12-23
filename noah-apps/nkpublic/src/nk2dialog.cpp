// NK2Dialog (see nk2dialog.h).

#include "nk2dialog.h"
#include "nk2skinbutton.h"
#include "nk2common.h"
#include <qapplication.h>
#include <qlayout.h>
#include <qfontmetrics.h>
#include <qevent.h>
#include <qtimer.h>
#include <qwsmanager_qws.h>
#include <string.h>

// Vendor: a second file static that nothing uses either.
static QString s_blank("  ");

int NK2Dialog::GetButtonIntervalWidth(WindowDecorationInterface::Button b)
{
    return NMTitleButtonsInterface::GetButtonIntervalWidth(b);
}

bool NK2Dialog::taskbarIsVisible()
{
    return (m_flags & 1) == 0;
}

void NK2Dialog::setCloseForAppQuit()
{
    if (!(m_flags & 0x40))
        m_flags |= 0x40;
}

MyToolBar *NK2Dialog::customBar() const
{
    return m_customBar;
}

void NK2Dialog::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return) {
        close(FALSE);
        if (m_flags & 0x40)
            qApp->quit();
    }
    QDialog::keyPressEvent(e);
}

int NK2Dialog::buttonNo(WindowDecorationInterface::Button b) const
{
    int n = b - 4;
    if ((unsigned)n < 16) {
        if (n < m_btnBase)
            return m_btnBase - n - 1;
        return m_btnBase + GetCustomButtons() - n - 1;
    }
    return 0;
}

void NK2Dialog::repaintTitleBar()
{
    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager *mgr = topData()->qwsManager;
    QPaintEvent *ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
}

void NK2Dialog::initUI()
{
    if (m_flags & 4)
        setWFlags(WStyle_Minimize);
    else
        clearWFlags(WStyle_Minimize);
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

int NK2Dialog::exec()
{
    // Vendor: calls the base's exec(bool), not its own (no NK2 caption handling, no
    // modeless warning).
    return NMQDialog::exec(FALSE);
}

void NK2Dialog::hide()
{
    QDialog::hide();
    if (m_inLoop) {
        m_inLoop = 0;
        qApp->exit_loop();
    }
}

QImage NK2Dialog::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonImage(b, state);
    QImage img;
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        NK2SkinButton::E_STATE which;
        if (!btn->isEnabled())
            which = NK2SkinButton::ES_Disabled;
        else
            which = (NK2SkinButton::E_STATE)(state == 3);
        img = *btn->pixmap(which);
    }
    img.setAlphaBuffer(TRUE);
    return img;
}

void NK2Dialog::setCaption(const QString &c)
{
    m_caption = c;
    resetCaption();
}

NK2Dialog::NK2Dialog(QWidget *parent, const char *name, uint flags, bool modal, uint f)
    : NMQDialog(parent, name, modal, f, (flags & 1) ^ 1),
      m_flags(flags), m_centralLayout(0)
{
    m_inLoop = 0;
    initUI();
}

QString NK2Dialog::GetButtonTip(WindowDecorationInterface::Button b)
{
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonTip(b);
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString::null;
}

// QDialog::exec() with a choice of showMaximized().
int NK2Dialog::exec(bool maximized)
{
    if (!testWFlags(WType_Modal))
        qWarning("NK2Dialog::exec: Calling this function for a modeless dialog makes no sense");
    setResult(0);
    if (maximized)
        showMaximized();
    else
        show();
    if (testWFlags(WType_Modal) && !m_inLoop) {
        m_inLoop = 1;
        qApp->enter_loop();
    }
    return result();
}

int NK2Dialog::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (GetCustomButtons() <= 0)
        return NMTitleButtonsInterface::GetButtonWidth(b);
    if ((unsigned)(b - 4) >= 16)
        return NMTitleButtonsInterface::GetButtonWidth(b);
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn) {
        const QPixmap *pm = btn->pixmap(NK2SkinButton::ES_Normal);
        if (pm)
            return pm->width();
    }
    return NMTitleButtonsInterface::GetButtonWidth(b);
}

void NK2Dialog::ButtonClicked(WindowDecorationInterface::Button b)
{
    if ((unsigned)(b - 4) >= 16) {
        NMTitleButtonsInterface::ButtonClicked(b);
        return;
    }
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && btn->isEnabled())
        btn->click(QPoint(0, -1));
}

void NK2Dialog::resetCaption()
{
    QFont f = font();
    f.setPointSize(16);
    QFontMetrics fm(f);
    QString s = m_caption;
    int budget = width() - (GetCustomButtons() + 2) * 22;
    int len = s.length();
    while (fm.width(s) > budget && len > 0) {
        len--;
        s = m_caption.left(len) + "...";
    }
    QWidget::setCaption(s);
}

void NK2Dialog::setChildNo(QWidget *w, long no)
{
    m_customBar->setChildNo(w, no);
}

void NK2Dialog::closeEvent(QCloseEvent *e)
{
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    NMQDialog::closeEvent(e);
}

void NK2Dialog::setCentralWidget(QWidget *w)
{
    if (!w)
        return;
    if (!m_centralLayout)
        m_centralLayout = new QHBoxLayout(this, 0, -1, 0);
    m_centralLayout->addWidget(w, 0, 0);
}

void NK2Dialog::titleBarChildInserted(QWidget *w)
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

void NK2Dialog::titleBarChildRemoved(QWidget *w)
{
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
    resetCaption();
}

void NK2Dialog::resizeEvent(QResizeEvent *e)
{
    resetCaption();
    QDialog::resizeEvent(e);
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
