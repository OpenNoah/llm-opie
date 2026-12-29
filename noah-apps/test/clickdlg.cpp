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

ClickDlg::ClickDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    setBackgroundMode(PaletteBase);
    m_point = 0;
    showMaximized();
}

ClickDlg::~ClickDlg()
{
}

void ClickDlg::mousePressEvent(QMouseEvent *e)
{
    if (e) {
        int dx = e->x() - s_points[m_point].x;
        int dy = e->y() - s_points[m_point].y;
        if (dx * dx + dy * dy < 122) {
            m_point++;
            if (m_point == 11) {
                QString text = tr("测试完成");
                QMessageBox box(tr("提示"), text, QMessageBox::Information, 0, 0, 0, this, 0, TRUE, WStyle_DialogBorder);
                QTimer::singleShot(1000, &box, SLOT(reject()));
                box.exec();
                accept();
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
    QPainter p(this);
#ifndef __mips__
    if (m_point >= 11)
        return;
#endif
    p.drawEllipse(s_points[m_point].x - 10, s_points[m_point].y - 10, 20, 20);
    p.drawLine(s_points[m_point].x - 15, s_points[m_point].y, s_points[m_point].x + 15, s_points[m_point].y);
    p.drawLine(s_points[m_point].x, s_points[m_point].y - 15, s_points[m_point].x, s_points[m_point].y + 15);
    QWidget::paintEvent(e);
}
