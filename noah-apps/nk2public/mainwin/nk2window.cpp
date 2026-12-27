// NK2Window (see nk2window.h).

#include "nk2window.h"
#include "nk2skinbutton.h"
#include <qcstring.h>
#include <qdict.h>
#include <qapplication.h>
#include <qiconset.h>
#include <qimage.h>
#include <qevent.h>
#include <qwsmanager_qws.h>
#include <qpe/qcopenvelope_qws.h>
#include <string.h>

// The pictures, built in with Qt's qembed: read from the firmware when the program is built.
#include "nk2pics_p.h"

static const struct Embed {
    unsigned int         size;
    const unsigned char *data;
    const char          *name;
} embed_vec[] = {
    { 1254, fullscreen_bmp_data, "fullscreen.bmp" },
    { 1254, fullscreen_clk_bmp_data, "fullscreen_clk.bmp" },
    { 25014, titlebar_bg_bmp_data, "titlebar_bg.bmp" },
    { 1254, up_bmp_data, "up.bmp" },
    { 1254, up_clk_bmp_data, "up_clk.bmp" },
    { 1478, up_gry_bmp_data, "up_gry.bmp" },
    { 0, 0, 0 }
};

// As qembed writes it.
inline static const QByteArray &qembed_findData(const char *name)
{
    static QDict<QByteArray> dict;
    QByteArray *ba = dict.find(name);
    if (!ba) {
        for (int i = 0; embed_vec[i].data; i++) {
            if (0 == strcmp(embed_vec[i].name, name)) {
                ba = new QByteArray;
                ba->setRawData((char *)embed_vec[i].data, embed_vec[i].size);
                dict.insert(name, ba);
                break;
            }
        }
        if (!ba) {
            static QByteArray dummy;
            return dummy;
        }
    }
    return *ba;
}

// A picture file below path, or the built-in one of that name.
static QPixmap nk2Pixmap(const QString &name, const QString &path)
{
    QString dir = path;
    QString file = name;
    if (dir.right(1) != "/")
        dir += QString("/");
    if (file.right(4) != ".bmp")
        file += QString(".bmp");
    QPixmap pm(path + file);
    if (pm.isNull())
        pm.loadFromData(qembed_findData(file.ascii()));
    return pm;
}

inline QIconSet nk2IconSet(const QString &name, const QString &path)
{
    QIconSet icons;
    QString base = name;
    if (base.right(4) == ".bmp")
        base = base.left(base.length() - 4);
    icons.setPixmap(nk2Pixmap(base + ".bmp", path), QIconSet::Automatic, QIconSet::Normal);
    icons.setPixmap(nk2Pixmap(base + "_clk.bmp", path), QIconSet::Automatic, QIconSet::Active);
    icons.setPixmap(nk2Pixmap(base + "_gry.bmp", path), QIconSet::Automatic, QIconSet::Disabled);
    return icons;
}

// Vendor: a file static that nothing uses (six spaces).
static QString s_blank("  ");

NK2Window::NK2Window(QWidget *parent, const char *name, ulong flags, uint f)
    : NMQMainWindow(parent, name, f, (flags & 1) ^ 1), m_flags(flags)
{
    initUI();
}

NK2Window::~NK2Window()
{
    if (m_upButton) {
        delete m_upButton;
        m_upButton = 0;
    }
    if (m_customBar) {
        delete m_customBar;
        m_customBar = 0;
    }
}

void NK2Window::initUI()
{
    if (m_flags & 4)
        setWFlags(WStyle_Minimize);
    else
        clearWFlags(WStyle_Minimize);
    m_fixed = FALSE;
    m_upButton = 0;
    m_btnBase = 0;
    connect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    QPixmap bg = nk2Pixmap("titlebar_bg", "");
    m_customBar = new MyToolBar(this, 0);
    m_customBar->hide();
    m_customBar->setBackgroundPixmap(bg);
    connect(m_customBar, SIGNAL(widgetChildInserted(QWidget *)),
            this, SLOT(titleBarChildInserted(QWidget *)));
    connect(m_customBar, SIGNAL(widgetChildRemoved(QWidget *)),
            this, SLOT(titleBarChildRemoved(QWidget *)));
    initLastButtons();
}

void NK2Window::initLastButtons()
{
    m_btnBase = 0;
    if ((m_flags & 2) && !m_upButton) {
        m_upButton = new NK2SkinButton(m_customBar, nk2IconSet("up", ""), tr("Up"), FALSE, "up");
        connect(m_upButton, SIGNAL(clicked()), this, SLOT(close()));
        m_btnBase++;
    }
    m_customBar->setCanAddCustom(0);
}

void NK2Window::slotFullScreen()
{
    QCopEnvelope("QPE/Application/qpe", "fullscreen()");
}

void NK2Window::slotMinimized()
{
    QCopEnvelope("QPE/Application/qpe", "raise()");
}

void NK2Window::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    QWidget::keyPressEvent(e);
    if (e->key() == Key_Escape || e->key() == Key_Return) {
        if (!m_fixed) {
            if (m_flags & 2)
                close(FALSE);
            else if (m_flags & 0x40) {
                close(FALSE);
                qApp->quit();
            } else
                close(FALSE);
        }
    }
}

void NK2Window::ButtonClicked(WindowDecorationInterface::Button b)
{
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn && btn->isEnabled())
        btn->click();
}

void NK2Window::mousePressEvent(QMouseEvent *e)
{
    if (!e)
        return;
    QWidget::mousePressEvent(e);
    m_lastPos = e->globalPos();
}

void NK2Window::mouseMoveEvent(QMouseEvent *e)
{
    if (!e)
        return;
    QWidget::mouseMoveEvent(e);
    if (!m_fixed && !isMaximized())
        move(e->globalX() - m_lastPos.x() + x(), e->globalY() - m_lastPos.y() + y());
    m_lastPos = e->globalPos();
}

QPixmap NK2Window::backPixmap() const
{
    if (m_customBar->backgroundPixmap())
        return *m_customBar->backgroundPixmap();
    return QPixmap();
}

QImage NK2Window::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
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
    return img;
}

QString NK2Window::GetButtonTip(WindowDecorationInterface::Button b)
{
    NK2SkinButton *btn = m_customBar->childButton(buttonNo(b));
    if (btn)
        return btn->text();
    return QString::null;
}

int NK2Window::buttonNo(WindowDecorationInterface::Button b) const
{
    int n = b - 4;
    if (n < m_btnBase)
        return m_btnBase - n - 1;
    return m_btnBase + GetCustomButtons() - n - 1;
}

void NK2Window::setChildNo(QWidget *w, long no)
{
    m_customBar->setChildNo(w, no);
}

void NK2Window::repaintTitleBar()
{
    SetCustomButtons(m_customBar->buttonChildNum());
    QWSManager *mgr = topData()->qwsManager;
    QPaintEvent *ev = new QPaintEvent(QRect(0, -24, width(), 24), FALSE);
    QApplication::postEvent(mgr, ev);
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
}

void NK2Window::titleBarChildRemoved(QWidget *w)
{
    if (!w)
        return;
    if (strcmp("NK2SkinButton", w->className()) == 0)
        disconnect(w, SIGNAL(repaintTitleBar()), this, SLOT(repaintTitleBar()));
    SetCustomButtons(m_customBar->buttonChildNum());
}

bool NK2Window::event(QEvent *e)
{
    if (!e)
        return FALSE;
    return NMQMainWindow::event(e);
}

void NK2Window::closeEvent(QCloseEvent *e)
{
    disconnect(qApp, SIGNAL(aboutToQuit()), this, SLOT(close()));
    QWidget::closeEvent(e);
}

MyToolBar *NK2Window::customBar() const
{
    return m_customBar;
}

void NK2Window::setCloseForAppQuit()
{
    if (!(m_flags & 0x40))
        m_flags |= 0x40;
}

int NK2Window::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}
