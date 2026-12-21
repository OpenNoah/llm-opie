/*
 * gradeitembtn.h: GRADEItembtn, one level button of the gradedic start
 * window (GRADEEntryWnd): a 63x25 picture button with a label, normal and
 * active pictures (dir + file name each); emits clicked(id) on release.
 *
 * Reconstructed from the vendor binary (sizeof 160); names are ours.
 */
#ifndef GRADEITEMBTN_H
#define GRADEITEMBTN_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>

/* Private data (new'd by init_param, 48 bytes). */
struct GRADEItembtnPrivate
{
    QPixmap active;                 /* +0 drawn while active */
    QPixmap normal;                 /* +0x10 drawn otherwise */
    QWidget *parent;                /* +0x20 set, never read */
    bool bPixmap;                   /* +0x24 draw a picture (always TRUE) */
    bool bActive;                   /* +0x25 */
    bool b26;                       /* +0x26 set TRUE, never read */
    bool bPressed;                  /* +0x27 pressed, not yet released */
    QString text;                   /* +0x28 the label */
    int id;                         /* +0x2c emitted by clicked() */
};

class GRADEItembtn : public QWidget
{
    Q_OBJECT
public:
    GRADEItembtn(const QString &text, int id, const QString &dir, const QString &normal,
                 const QString &active, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    GRADEItembtn(const QString &text, int id, const QPixmap &normal, const QPixmap &active,
                 QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~GRADEItembtn();

    void init_param(const QString &text, int id, QWidget *parent);
    void setPixmapPath(const QString &dir, const QString &normal, const QString &active);
    void setPixmapData(const QPixmap &normal, const QPixmap &active);
    void setActive(bool active);
    /* never called (vendor): */
    void setPixmapShown(bool shown);
    bool pixmapShown() const;
    void setNormalPixmap(const QPixmap &pixmap);
    void setActivePixmap(const QPixmap &pixmap);
    void setNormalPixmapPath(const QString &path);
    void setActivePixmapPath(const QString &path);
    QString text() const;

signals:
    void clicked(int id);

protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);

private:
    GRADEItembtnPrivate *d;         /* +0x9c */
};

#endif
