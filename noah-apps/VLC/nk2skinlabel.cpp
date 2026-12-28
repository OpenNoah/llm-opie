#include "nk2skinlabel.h"
#include <iostream>     // not used; its start-up object stands in this unit in the vendor's file
#include <qpainter.h>
#include <qimage.h>
#include <qapplication.h>
#include <qpoint.h>
#include <qsize.h>
#include <qrect.h>
#include <qnamespace.h>

int m_iMargin;

NK2SkinLabel::NK2SkinLabel(QWidget* parent, const QPixmap& n,
                           const QPixmap& c, const QPixmap& g,
                           const QString& text, const char* name)
    : QLabel(parent, name, 0),      /* QLabel(parent, name, WFlags 0) (qlabel.h:61 — QLabel: QFrame here) */
      m_pmN(n), m_pmC(c), m_pmG(g)
{
    /* the `text` param (param 5) is DEAD — the machine never reads the
     * stack slot [entry_sp+20] (documented in the header). */

    setLineWidth(0);
    setMidLineWidth(0);
    setIndent(0);
    setMargin(0);
    setAlignment(17);
    m_state = 0;
    setPixmap(m_pmN);
    if (!m_pmN.isNull())
        setFixedSize(m_pmN.size());

    setBackgroundMode(QWidget::NoBackground);

}

NK2SkinLabel::~NK2SkinLabel()
{

}

void NK2SkinLabel::drawContents(QPainter* p)
{

    if (!p) return;                     /* the null-painter guard */

    QSize sz = size();
    QPixmap* lp = pixmap();

    if (parentWidget()) {
        /* the parent blend (the drawButton pattern — 8eN): a temp
         * pixmap of the widget size, filled from the parent at the fpos
         * offset, drawn at (0,0) */
        QPixmap bg(sz, -1, QPixmap::DefaultOptim);

        bg.fill(parentWidget(), x(),
                sizeof(void *) == 4 ? *(int*)((char*)this + 72) : y());

        p->drawPixmap(QPoint(0, 0), bg);
    }

    if (lp && !lp->isNull()) {
        QImage img;
        img = *lp;                      /* QImage + operator=(QPixmap const&) (qimage.h:90) */
        img = img.smoothScale(sz.width() - 2 * m_iMargin, sz.height() - 2 * m_iMargin);

        p->setRasterOp(Qt::OrROP);
        p->drawImage(m_iMargin, m_iMargin, img);

    }
}

void NK2SkinLabel::mouseReleaseEvent(QMouseEvent*)
{

    if (m_state == 0) {
        setPixmap(m_pmN);
        m_state = 0;
    } else {
        setPixmap(m_pmG);
        m_state = 1;
    }
    update();
    qApp->processEvents();
    emit clicked();
}

void NK2SkinLabel::mousePressEvent(QMouseEvent*)
{

    if (m_state == 0) {
        setPixmap(m_pmC);
    }
    update();
}

void NK2SkinLabel::setGray(bool gray)
{
    if (gray) {
        setPixmap(m_pmG);
        m_state = 1;
    } else {
        setPixmap(m_pmN);
        m_state = 0;
    }
    update();
}
