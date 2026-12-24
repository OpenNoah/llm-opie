#include <qpainter.h>
#include <qpixmap.h>
#include "picpanelcell.h"
picPanelCell::~picPanelCell()
{
}


picPanelCell::picPanelCell(const QString &file, QWidget *parent, const char *name, WFlags f)
    : QLabel(parent, name, f)
{
    m_file = file;
    setPixmap(QPixmap(m_file));
    setScaledContents(TRUE);
    m_focus = FALSE;
    QWidget::setFocusPolicy(StrongFocus);
}

void picPanelCell::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    QWidget::keyPressEvent(e);
}

void picPanelCell::focusInEvent(QFocusEvent *e)
{
    m_focus = TRUE;
    emit selected(m_file);
    QWidget::focusInEvent(e);
}

void picPanelCell::focusOutEvent(QFocusEvent *e)
{
    m_focus = FALSE;
    QWidget::focusOutEvent(e);
}

void picPanelCell::paintEvent(QPaintEvent *e)
{
    QLabel::paintEvent(e);
    QPainter p;
    p.begin(this);
    if (!m_focus)
        p.setPen(black);
    else
        p.setPen(red);
    p.drawRect(frameRect());
    p.end();
}
