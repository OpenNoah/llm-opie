/*
 * picdlg.cpp: LmddPicDlg (see picdlg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpainter.h>
#include "picdlg.h"

/* Only a picture larger than the screen moves.
   Not identical (fdiff 20 lines): block order only; the other forms of
   the tests tried gave other code. Equivalent under emu.py: 300 seeds, 0
   mismatching, coverage 100 %. */
void LmddPicDlg::mouseMoveEvent(QMouseEvent *e)
{
    QPoint pos = e->pos();
    if (pos.x() < 0 || pos.y() < 0)
        return;
    if (m_pixmap.width() > 320 || m_pixmap.height() > 214)
        movePixmap(pos);
}

void LmddPicDlg::mousePressEvent(QMouseEvent *e)
{
    *m_pPress = e->pos();
}

LmddPicDlg::LmddPicDlg(const char *data, int len, QWidget *parent, const char *name,
                       bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f, FALSE)
{
    setCaption(tr("Illustration"));
    setFixedSize(320, 240);
    clearWFlags(WStyle_ContextHelp);
    m_data = QByteArray();
    m_data.assign(data, len);
    m_pPress = new QPoint(0, 0);
    m_pOffset = new QPoint(0, 0);
    m_pixmap = QPixmap(m_data);
    showMaximized();
}

/* Centred when smaller than the window, else from the top left corner. */
void LmddPicDlg::paintEvent(QPaintEvent *)
{
    if (m_pixmap.width() == 0 || m_pixmap.height() == 0)
        return;
    QPainter p(this);
    int x;
    if (width() < m_pixmap.width())
        x = 0;
    else
        x = (width() - m_pixmap.width()) / 2;
    int y;
    if (height() < m_pixmap.height())
        y = 0;
    else
        y = (height() - m_pixmap.height()) / 2;
    m_pOffset->setX(x);
    m_pOffset->setY(y);
    p.drawPixmap(x, y, m_pixmap, 0, 0, -1, -1);
}

LmddPicDlg::~LmddPicDlg()
{
    delete m_pPress;
    m_pPress = 0;
    delete m_pOffset;
    m_pOffset = 0;
}

/* Drags the picture by the pen's way from where it went down, inside the
   screen (320x214). A picture narrower than the screen (drawn at x > 0)
   moves up and down only, a lower one (y > 0) sideways only (vendor).
   Not identical (fdiff 86 lines, most of them register names): register
   allocation only; the natural form is kept. Equivalent under emu.py: 300
   seeds, 0 mismatching, coverage 100 %. */
void LmddPicDlg::movePixmap(QPoint &pos)
{
    int y = m_pOffset->y() - (m_pPress->y() - pos.y());
    int minY = 214 - m_pixmap.height();
    int x = m_pOffset->x() - (m_pPress->x() - pos.x());
    int minX = 320 - m_pixmap.width();
    if (m_pOffset->x() > 0) {
        if (y < minY)
            y = minY;
        else if (y > 0)
            y = 0;
        m_pOffset->setY(y);
        x = m_pOffset->x();
    } else if (m_pOffset->y() > 0) {
        if (x < minX)
            x = minX;
        else if (x > 0)
            x = 0;
        m_pOffset->setX(x);
        y = m_pOffset->y();
    } else {
        if (y < minY)
            y = minY;
        else if (y > 0)
            y = 0;
        if (x < minX)
            x = minX;
        else if (x > 0)
            x = 0;
        m_pOffset->setX(x);
        m_pOffset->setY(y);
    }
    bitBlt(this, x, y, &m_pixmap, 0, 0, -1, -1, CopyROP, FALSE);
}
