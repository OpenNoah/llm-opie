#ifndef NK2SKINLABEL_H
#define NK2SKINLABEL_H

#include <qlabel.h>
#include <qpixmap.h>
#include <qstring.h>

class QPainter;
class QMouseEvent;

class NK2SkinLabel : public QLabel
{
    Q_OBJECT
public:
    NK2SkinLabel(QWidget* parent, const QPixmap& n, const QPixmap& c,
                 const QPixmap& g, const QString& text, const char* name = 0);
    ~NK2SkinLabel();

    void setGray(bool gray);   /* uncalled in VLP, name ours */

signals:
    void clicked();

protected:
    virtual void drawContents(QPainter*);
    virtual void mousePressEvent(QMouseEvent*);
    virtual void mouseReleaseEvent(QMouseEvent*);

private:
    QPixmap       m_pmN;     /* +228 — the normal-state pixmap */
    QPixmap       m_pmC;     /* +244 — the clicked-state pixmap */
    QPixmap       m_pmG;     /* +260 — the gray-state pixmap */
    unsigned char m_state;   /* +276 — vestigial state byte (always 0) */
};

#endif /* NK2SKINLABEL_H */