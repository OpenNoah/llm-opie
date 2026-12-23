/* vlodotlamphousewidget.cpp -- VLODotLampHouseWidget, the floating
 * candle image window (vendor TU 0x51DE20..0x51F940, static initialiser
 * 0x51E72C). See vlodotlamphousewidget.h. Functions are in the vendor's
 * address order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlodotlamphousewidget.h"
#include "vldeps.h"         /* vloLoadPixmap */
#include "nk2skinbutton.h"
#include <qlabel.h>
#include <qpainter.h>
#include <qwmatrix.h>
#include <stdlib.h>

extern QString PICS_PATH;   /* vlfree.cpp */

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLODotLampHouseWidget::setDotHeightRate(double r)
{
    m_dDotHeightRate = r;
}

void VLODotLampHouseWidget::initUI()
{
    m_title = 0;
    m_btnClose = 0;
    m_imageLabel = 0;
    m_dDotHeightRate = 1.0;
}

void VLODotLampHouseWidget::showEvent(QShowEvent* e)
{
    update();
    QWidget::showEvent(e);
}

VLODotLampHouseWidget::~VLODotLampHouseWidget()
{
    if (m_btnClose) {
        delete m_btnClose;
        m_btnClose = 0;
    }
    if (m_title) {
        delete m_title;
        m_title = 0;
    }
    if (m_imageLabel) {
        delete m_imageLabel;
        m_imageLabel = 0;
    }
}

/* Drags on the title strip move the window; as VLOWhiteScreenWidget. */
bool VLODotLampHouseWidget::eventFilter(QObject* o, QEvent* e)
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
            move(((QMouseEvent*)e)->x() + x() - m_pressPos.x(),
                 y() + ((QMouseEvent*)e)->y() - m_pressPos.y());
            return true;
        } else {
            return o->eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}

/* Reloads and rescales the image on every paint (vendor code). */
void VLODotLampHouseWidget::paintEvent(QPaintEvent* e)
{
    QPixmap src(PICS_PATH + "1.png");
    QWMatrix m;
    m.reset();
    m.scale(m_dDotHeightRate, m_dDotHeightRate);
    QPixmap pm;
    pm = src.xForm(m);
    m_imageLabel->setPixmap(pm);
    QWidget::paintEvent(e);
}

/* The title strip background: title.png tiled every 2 pixels. */
QPixmap VLODotLampHouseWidget::combinePixmap()
{
    QPixmap tile(PICS_PATH + "title.png");
    QPixmap pm(52, 26);
    QPainter p(&pm);
    int i;
    for (i = 0; i < 52; i += 2)
        p.drawPixmap(i, 0, tile);
    p.drawPixmap(i, 0, tile);
    p.end();
    return pm;
}

void VLODotLampHouseWidget::createWidget()
{
    setFixedSize(52, 126);

    m_title = new QLabel(this);
    m_title->setText(tr(" \xc0\xaf\xd6\xf2" /* GBK " 蜡烛" */));
    m_title->installEventFilter(this);
    m_title->setFixedSize(52, 26);
    m_title->move(0, 0);
    QPixmap pm = combinePixmap();
    m_title->setBackgroundPixmap(pm);

    QString name("close");
    m_btnClose = new NK2SkinButton(m_title, vloLoadPixmap(name),
                                   vloLoadPixmap(name + "_clk"),
                                   vloLoadPixmap(name + "_gry"),
                                   tr("\xb9\xd8\xb1\xd5" /* GBK "关闭" */));
    m_btnClose->move(29, 0);
    connect(m_btnClose, SIGNAL(clicked()), this, SLOT(close()));

    m_imageLabel = new QLabel(this);
    m_imageLabel->setGeometry(0, 26, 52, 100);
    m_imageLabel->setAlignment(AlignCenter);
}

VLODotLampHouseWidget::VLODotLampHouseWidget(QWidget* parent, const char* name)
    : QWidget(parent, name)
{
    initUI();
    createWidget();
}

#include "vlodotlamphousewidget.moc"
