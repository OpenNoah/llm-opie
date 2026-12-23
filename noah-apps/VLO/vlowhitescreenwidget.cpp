/* vlowhitescreenwidget.cpp -- VLOWhiteScreenWidget, the floating white
 * screen image window (vendor TU 0x50D180..0x50ED20, static initialiser
 * 0x50E9D4). See vlowhitescreenwidget.h. Functions are in the vendor's
 * address order.
 *
 * Verification: checked against the disassembly only (first pass). */

#include "vlowhitescreenwidget.h"
#include "vldeps.h"         /* vloLoadPixmap */
#include "nk2skinbutton.h"
#include <qlabel.h>
#include <qpainter.h>
#include <qwmatrix.h>
#include <stdlib.h>

extern QString PICS_PATH;   /* vlfree.cpp */

static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLOWhiteScreenWidget::setDotHeightRate(double r)
{
    m_dDotHeightRate = r;
}

/* m_btnClose and m_imageArea are left for createWidget. */
void VLOWhiteScreenWidget::initUI()
{
    m_dDotHeightRate = 1.0;
    m_title = 0;
    m_iWidth = 0;
    m_iUnused = 0;
    m_imageLabel = 0;
    m_strImagePath = "";
    m_iImagePosY = 0;
}

/* Reloads and rescales the image on every paint (vendor code). */
void VLOWhiteScreenWidget::paintEvent(QPaintEvent* e)
{
    QPixmap src(m_strImagePath);
    QWMatrix m;
    m.reset();
    m.scale(m_dDotHeightRate, m_dDotHeightRate);
    QPixmap pm;
    pm = src.xForm(m);
    m_imageLabel->setPixmap(pm);
    QWidget::paintEvent(e);
}

void VLOWhiteScreenWidget::showEvent(QShowEvent* e)
{
    update();
    QWidget::showEvent(e);
}

void VLOWhiteScreenWidget::setImagePath(QString& path)
{
    m_strImagePath = path;
}

void VLOWhiteScreenWidget::setImagePosY(int y)
{
    m_iImagePosY = y;
    m_imageLabel->move(m_imageLabel->x(), y);
}

/* Drags on the title strip move the window. Other events on the strip
 * go to the strip's own eventFilter with itself as the watched object
 * (vendor code, as in VLE's VLECurveWnd). */
bool VLOWhiteScreenWidget::eventFilter(QObject* o, QEvent* e)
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
                 ((QMouseEvent*)e)->y() + y() - m_pressPos.y());
            return true;
        } else {
            return o->eventFilter(o, e);
        }
    }
    return QObject::eventFilter(o, e);
}

VLOWhiteScreenWidget::~VLOWhiteScreenWidget()
{
}

/* The title strip background: title.png tiled every 2 pixels. */
QPixmap VLOWhiteScreenWidget::combinePixmap()
{
    QPixmap tile(PICS_PATH + "title.png");
    QPixmap pm(m_iWidth, 26);
    QPainter p(&pm);
    int n = m_iWidth / 2;
    int x = 0;
    for (int i = 0; i < n; i++) {
        p.drawPixmap(x, 0, tile);
        x += 2;
    }
    p.drawPixmap(x, 0, tile);
    p.end();
    return pm;
}

void VLOWhiteScreenWidget::createWidget()
{
    m_iWidth = (int)(m_iHeight * (2.0f / 3.0f));
    if (m_iWidth == 0)
        m_iWidth = 1;
    setFixedSize(m_iWidth, m_iHeight + 26);

    m_title = new QLabel(this);
    m_title->setText(tr(" \xb0\xd7\xc6\xc1" /* GBK " 白屏" */));
    m_title->installEventFilter(this);
    m_title->setFixedSize(m_iWidth, 26);
    m_title->move(0, 0);
    QPixmap pm = combinePixmap();
    m_title->setBackgroundPixmap(pm);

    QString name("close");
    m_btnClose = new NK2SkinButton(m_title, vloLoadPixmap(name),
                                   vloLoadPixmap(name + "_clk"),
                                   vloLoadPixmap(name + "_gry"),
                                   tr("\xb9\xd8\xb1\xd5" /* GBK "关闭" */));
    m_btnClose->move(m_iWidth - 23, 0);
    connect(m_btnClose, SIGNAL(clicked()), this, SLOT(close()));

    m_imageArea = new QWidget(this);
    m_imageArea->setGeometry(0, 26, (int)(m_iHeight * (2.0f / 3.0f)), m_iHeight);
    m_imageLabel = new QLabel(m_imageArea);
    m_imageLabel->setGeometry(0, 0, (int)(m_iHeight * (2.0f / 3.0f)), m_iHeight);
    m_imageLabel->setAlignment(AlignCenter);
}

VLOWhiteScreenWidget::VLOWhiteScreenWidget(long height, QWidget* parent, const char* name)
    : QWidget(parent, name)
{
    m_iHeight = height;
    initUI();
    createWidget();
}

#include "vlowhitescreenwidget.moc"
