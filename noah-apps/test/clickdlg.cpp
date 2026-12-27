// The touch panel: eleven crosses, one after the other.
#include "clickdlg.h"
#include <qpainter.h>
#include <qmessagebox.h>
#include <qtimer.h>

static const struct {
    int x;
    int y;
} s_points[11] = {
    { 20, 20 }, { 110, 20 }, { 210, 20 }, { 300, 20 }, { 300, 120 }, { 300, 220 },
    { 210, 220 }, { 110, 220 }, { 20, 220 }, { 20, 120 }, { 160, 120 }
};

#ifdef NOAH_HOST_PORT                   // the crosses go with the size of the window
#define POINT_X (s_points[m_point].x * width() / 320)
#define POINT_Y (s_points[m_point].y * height() / 240)
#else
#define POINT_X s_points[m_point].x
#define POINT_Y s_points[m_point].y
#endif

ClickDlg::ClickDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    setBackgroundMode(PaletteBase);
    m_point = 0;
    showMaximized();
#ifdef NOAH_HOST_PORT                   // all of the menu's window, which may be larger
    if (parent)
        setGeometry(parent->topLevelWidget()->frameGeometry());
#endif
}

ClickDlg::~ClickDlg()
{
}

#ifdef NOAH_HOST_PORT                   // a message box between press and release loses the next tap
void ClickDlg::mouseReleaseEvent(QMouseEvent *e)
#else
void ClickDlg::mousePressEvent(QMouseEvent *e)
#endif
{
    if (e) {
        int dx = e->x() - POINT_X;
        int dy = e->y() - POINT_Y;
        if (dx * dx + dy * dy < 122) {
            m_point++;
            if (m_point == 11) {
                QString text = tr("测试完成");
                QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
                QTimer::singleShot(1000, &box, SLOT(reject()));
                box.exec();
                accept();
#ifdef NOAH_HOST_PORT
                return;
#endif
            }
            update();           // vendor: after the last point there is no cross 11, it draws what is behind the table
        } else {
            QString text = tr("测试中出错");
            QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
            QTimer::singleShot(1000, &box, SLOT(reject()));
            box.exec();
            accept();
        }
    }
}

void ClickDlg::paintEvent(QPaintEvent *e)
{
#ifdef NOAH_HOST_PORT
    if (m_point >= 11)                  // the last message uncovers the window
        return;
#endif
    QPainter p(this);
#ifndef __mips__
    if (m_point >= 11)
        return;
#endif
    p.drawEllipse(POINT_X - 10, POINT_Y - 10, 20, 20);
    p.drawLine(POINT_X - 15, POINT_Y, POINT_X + 15, POINT_Y);
    p.drawLine(POINT_X, POINT_Y - 15, POINT_X, POINT_Y + 15);
    QWidget::paintEvent(e);
}
