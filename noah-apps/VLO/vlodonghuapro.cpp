/* vlodonghuapro.cpp -- VLODongHuaPro, the floating animation properties
 * window (vendor TU 0x50ED20..0x5107B0, static initialiser 0x50F550).
 * See vlodonghuapro.h. Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlodonghuapro.h"
#include "dhpwidget.h"
#include "vldeps.h"         /* vloLoadPixmap */
#include "nk2skinbutton.h"
#include <qlabel.h>
#include <qpainter.h>
#include <stdlib.h>

extern QString PICS_PATH;   /* vlfree.cpp */

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

VLOUtensil* VLODongHuaPro::getUtensil()
{
    return m_utensil;
}

void VLODongHuaPro::closeWidget()
{
    close();
}

/* m_btnClose is left for createWidget. */
void VLODongHuaPro::initUI()
{
    m_dhp = 0;
    m_btnClose = 0;
    m_title = 0;
}

void VLODongHuaPro::closeEvent(QCloseEvent* e)
{
    emit closeDHWidget();
    QWidget::closeEvent(e);
}

void VLODongHuaPro::setTSText(QString& s)
{
    m_dhp->setTSText(s);
}

void VLODongHuaPro::setRotateQiJian(QString& s)
{
    m_dhp->setRotateQiJian(s);
}

void VLODongHuaPro::setAlongQiJian(QString& s)
{
    m_dhp->setAlongQiJian(s);
}

void VLODongHuaPro::setMovePartQiJian(QString& s)
{
    m_dhp->setMovePartQiJian(s);
}

void VLODongHuaPro::setMoveQiJian(QString& s)
{
    m_dhp->setMoveQiJian(s);
}

int VLODongHuaPro::getTabIndex()
{
    return m_dhp->getTabIndex();
}

void VLODongHuaPro::setPoint(QPoint pt)
{
    m_dhp->setPoint(pt);
}

QString VLODongHuaPro::getTSText()
{
    return m_dhp->getTSText();
}

int VLODongHuaPro::getSpeedRotate()
{
    return m_dhp->getSpeedRotate();
}

double VLODongHuaPro::getEndAngle()
{
    return m_dhp->getEndAngle();
}

double VLODongHuaPro::getStartAngle()
{
    return m_dhp->getStartAngle();
}

int VLODongHuaPro::getWaytoRotate()
{
    return m_dhp->getWaytoRotate();
}

QString VLODongHuaPro::getRotateQiJian()
{
    return m_dhp->getRotateQiJian();
}

int VLODongHuaPro::getSpeedMove()
{
    return m_dhp->getSpeedMove();
}

int VLODongHuaPro::getWaytoMove()
{
    return m_dhp->getWaytoMove();
}

QString VLODongHuaPro::getAlongQiJian()
{
    return m_dhp->getAlongQiJian();
}

QString VLODongHuaPro::getMovePartQiJian()
{
    return m_dhp->getMovePartQiJian();
}

QString VLODongHuaPro::getMoveQiJian()
{
    return m_dhp->getMoveQiJian();
}

QString VLODongHuaPro::getWenZiText()
{
    return m_dhp->getWenZiText();
}

VLODongHuaPro::~VLODongHuaPro()
{
    if (m_btnClose) {
        delete m_btnClose;
        m_btnClose = 0;
    }
    if (m_title) {
        delete m_title;
        m_title = 0;
    }
    if (m_dhp) {
        delete m_dhp;
        m_dhp = 0;
    }
}

/* Drags on the title strip move the window; as VLOWhiteScreenWidget. */
bool VLODongHuaPro::eventFilter(QObject* o, QEvent* e)
{
    if (m_title && o == m_title) {
        int t = e->type();
        if (t == QEvent::MouseButtonPress) {
            m_pressPos = ((QMouseEvent*)e)->pos();
            return true;
        } else if (t == QEvent::MouseButtonRelease) {
            if (y() < 0)
                move(x(), 0);
            return true;
        } else if (t == QEvent::MouseMove) {
            move(x() + ((QMouseEvent*)e)->x() - m_pressPos.x(),
                 y() + ((QMouseEvent*)e)->y() - m_pressPos.y());
            return true;
        } else {
            return o->eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}

/* The title strip background: title.png tiled every 2 pixels. */
QPixmap VLODongHuaPro::combinePixmap()
{
    QPixmap tile(PICS_PATH + "title.png");
    QPixmap pm(250, 26);
    QPainter p(&pm);
    int i;
    for (i = 0; i < 250; i += 2)
        p.drawPixmap(i, 0, tile);
    p.drawPixmap(i, 0, tile);
    p.end();
    return pm;
}

void VLODongHuaPro::createWidget()
{
    setFixedSize(250, 193);

    m_title = new QLabel(this);
    m_title->setText(tr(" \xb6\xaf\xbb\xad" /* GBK " 动画" */));
    m_title->installEventFilter(this);
    m_title->setFixedSize(250, 26);
    m_title->move(0, 0);
    QPixmap pm = combinePixmap();
    m_title->setBackgroundPixmap(pm);

    QString name("close");
    m_btnClose = new NK2SkinButton(m_title, vloLoadPixmap(name),
                                   vloLoadPixmap(name + "_clk"),
                                   vloLoadPixmap(name + "_gry"),
                                   tr("\xb9\xd8\xb1\xd5" /* GBK "关闭" */));
    m_btnClose->move(227, 0);
    connect(m_btnClose, SIGNAL(clicked()), this, SLOT(close()));

    m_dhp = new DHPWidget(m_utensil, this, "dhpwidget");
    connect(m_dhp, SIGNAL(createButton()), this, SIGNAL(createButton()));
    connect(m_dhp, SIGNAL(closeWidget()), this, SLOT(closeWidget()));
    connect(m_dhp, SIGNAL(adjustPro()), this, SIGNAL(adjustPro()));
}

VLODongHuaPro::VLODongHuaPro(VLOUtensil* u, QWidget* parent, const char* name)
    : QWidget(parent, name)
{
    m_utensil = u;
    initUI();
    createWidget();
}

#include "vlodonghuapro.moc"
