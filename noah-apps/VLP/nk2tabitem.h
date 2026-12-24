#ifndef NK2TABITEM_H
#define NK2TABITEM_H

/* A header of its own: the vendor has a separate moc unit for NK2TabItem. */

#include <qwidget.h>
#include <qstring.h>
#include <qpixmap.h>

/* ---- NK2TabItem ---- */

struct NK2TabItemPriv
{

    QPixmap   pxClicked;
    QPixmap   pxNormal;   /* +16 — setPixmap: nk2LoadPixmap(base)
                           *       ('nk2tabitem') */
    QWidget*  parent;
    bool      active;
    bool      pressed;
    QString   text;
    int       id;
};

class NK2TabItem : public QWidget
{
    Q_OBJECT
public:
    NK2TabItem(const QString& text, int id, const QString& base,
               const QString& clickedName, QWidget* parent = 0,
               const char* name = 0, unsigned flags = 0);

    ~NK2TabItem();

    void setActive(bool);

    void setPixmapData(const QPixmap& p1, const QPixmap& p2);
        /* pxClicked = p2; pxNormal = p1; update */
    void setPixmap(const QString& base, const QString& clickedName);
        /* pxNormal = nk2LoadPixmap(base); pxClicked = nk2LoadPixmap(clickedName); update */

    void init_param(const QString& text, int id, QWidget* parent);

    /* uncalled in VLP; names ours */
    NK2TabItem(const QString& text, int id, const QPixmap& p1,
               const QPixmap& p2, QWidget* parent, const char* name,
               unsigned flags);
    void setNormalPixmap(const QPixmap&);
    void setClickedPixmap(const QPixmap&);
    void loadNormalPixmap(const QString&);
    void loadClickedPixmap(const QString&);
    QString text() const;

signals:
    void clicked(int);

protected:
    void paintEvent(QPaintEvent*);

    void mousePressEvent(QMouseEvent*);

    void mouseReleaseEvent(QMouseEvent*);

private:
    NK2TabItemPriv* m_priv;   /* the vendor +156 */
};

#endif /* NK2TABITEM_H */
