/* vlmrealtimedata.cpp -- VLMRealTimeData, the live values of a moving object
 * (vendor unit @0x60eb10..0x615000). */

#include "vlmrealtimedata.h"
#include "nk2skinbutton.h"
#include "vldeps.h"        /* vlmLoadPixmap */
#include "vlmkernel.h"
#include "vlmdraw.h"
#include <math.h>
#include <stdlib.h>
#include <qbitmap.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qstringlist.h>
#include <qtextcodec.h>

VLMRealTimeData* VLMRealTimeData::s_pWindow;

/* The NK2 picture directory every unit gets, unused here (0x6deb34). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

static QRect s_speedRect(3, 71, 50, 50);    /* 0x6deb38 */
static QRect s_accelRect(3, 156, 50, 50);   /* 0x6deb48 */
static QString s_unitSpeed = "\xc3\xd7/\xc3\xeb";       /* 0x6deb58 */   /* 米/秒 */
static QString s_unitAngle = "\xb6\xc8";          /* 0x6deb5c */   /* 度 */
static QString s_square = "2";              /* 0x6deb60, the raised 2 of 米/秒2 */

void VLMRealTimeData::hideWindow()
{
    if (s_pWindow)
        s_pWindow->hide();
}

void VLMRealTimeData::destroyWindow()
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

void VLMRealTimeData::setCaption(QString& s)
{
    m_title->setText(s);
}

void VLMRealTimeData::resizeEvent(QResizeEvent* e)
{
    QWidget::resizeEvent(e);
    int w = e->size().width();
    if (m_title)
        m_title->setFixedWidth(w);
    if (m_closeButton)
        m_closeButton->move(w - 24, 1);
}

double VLMRealTimeData::calUnion(double x, double y)
{
    if (x == 0)
        return fabs(y);
    if (y == 0)
        return fabs(x);
    return sqrt(x * x + y * y);
}

double VLMRealTimeData::calAngle(double x, double y)
{
    double a = 0;
    if (x == 0) {
        if (y > 0)
            a = 90;
        else if (y < 0)
            a = -90;
    } else {
        a = atan(y / x);
        if (x < 0)
            a += M_PI;
        a = a * (180 / M_PI);
    }
    return a;
}

void VLMRealTimeData::calData()
{
    m_data[0] = s_obj[DATA_OUT].d152;
    m_data[1] = s_obj[DATA_OUT].d160;
    m_data[2] = s_obj[DATA_OUT].d168;
    m_data[3] = s_obj[DATA_OUT].d176;
    if (start_key == 0) {
        m_data[6] = s_obj[DATA_OUT].d184;
        m_data[7] = s_obj[DATA_OUT].d192;
    } else if (start_key == 1) {
        m_data[6] = (m_data[2] - s_obj[DATA_OUT].d312) / S_movin;
        m_data[7] = (m_data[3] - s_obj[DATA_OUT].d320) / S_movin;
    }
    m_data[4] = calUnion(m_data[2], m_data[3]);
    m_data[8] = calUnion(m_data[6], m_data[7]);
    m_data[5] = calAngle(m_data[2], m_data[3]);
    m_data[9] = calAngle(m_data[6], m_data[7]);
}

void VLMRealTimeData::drawDirection(const QRect& r, double angle)
{
    QPixmap pm(r.size());
    pm.fill(white);
    QPainter p(&pm);
    double a = angle * M_PI / 180;
    double dx = cos(a) * 22;
    double dy = sin(a) * 22;
    int x = r.width() / 2;
    int y = r.height() / 2;
    int x1 = (int)(x - dx);
    int y1 = (int)(y + dy);
    int x2 = (int)(x + dx);
    int y2 = (int)(y - dy);
    p.setPen(black);
    p.drawLine(x1, y1, x2, y2);
    dx = cos(a + 0.22) * 14;
    dy = sin(a + 0.22) * 14;
    p.setPen(red);
    p.drawLine((int)(x2 - dx), (int)(y2 + dy), x2, y2);
    dx = cos(a - 0.22) * 14;
    dy = sin(a - 0.22) * 14;
    p.drawLine((int)(x2 - dx), (int)(y2 + dy), x2, y2);
    p.end();
    bitBlt(this, r.x(), r.y(), &pm);
}

void VLMRealTimeData::paintEvent(QPaintEvent* e)
{
    if (e == 0)
        return;
    QWidget::paintEvent(e);
    if (m_speedDirty) {
        m_speedDirty = 0;
        drawDirection(s_speedRect, m_data[5]);
    }
    if (m_accelDirty) {
        m_accelDirty = 0;
        drawDirection(s_accelRect, m_data[9]);
    }
}

VLMRealTimeData::~VLMRealTimeData()
{
    for (int i = 0; i < 10; i++) {
        if (m_edit[i]) {
            delete m_edit[i];
            m_edit[i] = 0;
        }
    }
}

/* The title bar drags the window; the window's top edge stays inside. */
bool VLMRealTimeData::eventFilter(QObject* o, QEvent* e)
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
    return QWidget::eventFilter(o, e);
}

void VLMRealTimeData::showData()
{
    char s[100] = "";
    for (int i = 0; i < 10; i++) {
        gcvt(m_data[i], text_out_bit, s);
        m_edit[i]->setText(s);
    }
}

void VLMRealTimeData::updateData()
{
    calData();
    showData();
    if (m_data[4] != 0) {
        m_speedDirty = 1;
        update(s_speedRect.x(), s_speedRect.y(), s_speedRect.width(), s_speedRect.height());
    }
    if (m_data[8] != 0) {
        m_accelDirty = 1;
        update(s_accelRect.x(), s_accelRect.y(), s_accelRect.width(), s_accelRect.height());
    }
}

void VLMRealTimeData::updateWindow()
{
    if (DATA_OUT >= 0 && s_pWindow)
        s_pWindow->updateData();
}

void VLMRealTimeData::initTitleWidgets()
{
    m_title = new QLabel(this);
    m_title->setText(tr(" \xca\xb5\xca\xb1\xca\xfd\xbe\xdd"));   /*  实时数据 */
    m_title->installEventFilter(this);
    m_title->setFixedHeight(26);
    m_title->move(0, 0);
    QString s("titlebar_bg");
    m_title->setBackgroundPixmap(vlmLoadPixmap(s));

    s = "close";
    m_closeButton = new NK2SkinButton(m_title, vlmLoadPixmap(s), vlmLoadPixmap(s + "_clk"),
                                      vlmLoadPixmap(s + "_gry"), tr("\xb9\xd8\xb1\xd5"));   /* 关闭 */
    connect(m_closeButton, SIGNAL(clicked()), this, SLOT(close()));
}

void VLMRealTimeData::initBg()
{
    initTitleWidgets();
    QFontMetrics fm(font());
    int h = fm.height();
    int y = h + 26;
    int dy = h + h / 3;
    QString s("        ");
    QPixmap pm(320, 240);
    pm.fill(this, 0, 0);
    QPainter p(&pm);
    p.setFont(font());
    QString str;
    str = tr("\xce\xbb\xd2\xc6") + "X:";   /* 位移 */
    p.drawText(3, y, str);
    int x = 3 + fm.width(str);
    m_edit[0]->move(x, 27);
    x += 48;
    p.drawText(x, y, "Y:");
    x += fm.width("Y:");
    m_edit[1]->move(x, 27);
    p.drawLine(0, s_speedRect.top() - 5 - dy, 320, s_speedRect.top() - 5 - dy);
    p.drawText(s_speedRect.left(), s_speedRect.top() - 5, tr("\xcb\xd9\xb6\xc8\xb7\xbd\xcf\xf2"));   /* 速度方向 */
    p.drawLine(0, s_accelRect.top() - 5 - dy, 320, s_accelRect.top() - 5 - dy);
    p.drawText(1, s_accelRect.top() - 5, tr("\xbc\xd3\xcb\xd9\xb6\xc8\xb7\xbd\xcf\xf2"));   /* 加速度方向 */
    QStringList list;
    list.clear();
    list.append("");
    list.append("");
    list.append(QString("vx:") + s + tr(s_unitSpeed));
    list.append(QString("vy:") + s + tr(s_unitSpeed));
    list.append(QString("|v|:") + s + tr(s_unitSpeed));
    list.append(QTextCodec::codecForName("GBK")->toUnicode(" \xa6\xc8:") + s + tr(s_unitAngle));   /*  θ: */
    list.append(QString("ax:") + s + tr(s_unitSpeed));
    list.append(QString("ay:") + s + tr(s_unitSpeed));
    list.append(QString("|a|:") + s + tr(s_unitSpeed));
    list.append(QTextCodec::codecForName("GBK")->toUnicode(" \xa6\xc8:") + s + tr(s_unitAngle));   /*  θ: */
    y = s_speedRect.top() - 5;
    x = s_speedRect.right() + 11;
    int x1 = x + fm.width("vx:");
    int y1 = y - h;
    for (int i = 2; i < 10; i++) {
        p.drawText(x, y, list[i]);
        m_edit[i]->move(x1, y1);
        y += dy;
        y1 += dy;
        if (i == 5) {
            y += 3;
            y1 += 3;
        }
    }
    QFont f = p.font();
    f.setPointSize(12);
    p.setFont(f);
    p.drawText(158, 142, s_square);
    p.drawText(158, 162, s_square);
    p.drawText(158, 182, s_square);
    p.setPen(blue);
    x = s_speedRect.left() - 1;
    y = s_speedRect.top() - 1;
    p.drawRect(x, y, s_speedRect.right() - x + 2, s_speedRect.bottom() - y + 2);
    x = s_accelRect.left() - 1;
    y = s_accelRect.top() - 1;
    p.drawRect(x, y, s_accelRect.right() - x + 2, s_accelRect.bottom() - y + 2);
    p.end();
    setBackgroundPixmap(pm);
}

VLMRealTimeData::VLMRealTimeData(QWidget* parent)
    : QWidget(parent, "VLMRealTimeData", 0)
{
    m_speedDirty = 0;
    m_accelDirty = 0;
    m_pressPos.setX(0);
    m_pressPos.setY(0);
    setFixedSize(170, 216);
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    for (int i = 0; i < 10; i++) {
        m_edit[i] = new QLineEdit(this);
        m_edit[i]->setReadOnly(true);
        m_edit[i]->setFixedSize(46, 16);
    }
    initBg();
}

void VLMRealTimeData::showWindow(QWidget* parent)
{
    if (s_pWindow == 0) {
        s_pWindow = new VLMRealTimeData(parent);
        s_pWindow->move(0, 0);
    }
    QString s = tr("\xca\xb5\xca\xb1\xca\xfd\xbe\xdd");   /* 实时数据 */
    if (DATA_OUT >= 0)
        s += "-" + s_obj[DATA_OUT].s480;
    s_pWindow->setCaption(s);
    s_pWindow->show();
}
