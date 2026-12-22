/*
 * mybutton.h: myButton, the picture button used by most engspirit windows,
 * and the gel_link list helpers defined in the same file. Vendor TU
 * 0x5a87b8..0x5ac5a4, moc TU 0x6a33d0..0x6a3df0.
 */
#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qwidget.h>
#include <qstring.h>

class QPixmap;

/* Circular-prev / linear-next list: the head's prev points at the tail, the
 * tail's next is NULL. */
#ifndef GEL_LINK_ENTRY_DEFINED   /* mybutton.cpp defines it before this header */
struct _gel_link_entry
{
    _gel_link_entry *prev;
    _gel_link_entry *next;
};
#endif

/* names of remove, insert and free are guesses (never called, so not
 * exported by the vendor's link) */
void gel_link_node_remove(_gel_link_entry **head, _gel_link_entry *node);
void gel_link_node_append(_gel_link_entry **head, _gel_link_entry *node);
void gel_link_node_insert(_gel_link_entry **head, _gel_link_entry *node,
                          _gel_link_entry *after);
_gel_link_entry *gel_link_seek(_gel_link_entry *head, int n);
void gel_link_free(_gel_link_entry **head);

/*
 * Button types (the +0x9c field), set by the constructor used:
 *   5   pop-up menu item: press draws the pressed picture; release sets the
 *       normal picture as background and emits clicked(data), clicked()
 *   8   emits on press (no constructor sets it)
 *   9   pixmap button: press plays the sound and draws the pressed picture,
 *       release draws the normal one and emits
 *   11  file button (as 9)
 */
/* size 184 */
class myButton : public QWidget
{
    Q_OBJECT
public:
    myButton(QWidget *parent, const char *name, int x, int y, int w, int h,
             const char *normal, const char *press, const char *sound,
             unsigned char alpha, const char *disable, bool enable);
    myButton(QWidget *parent, const char *name, int x, int y,
             const char *normal, const char *press, const char *sound,
             const char *disable, bool enable);
    myButton(QWidget *parent, const char *name, const QPixmap &normal, QPixmap &press);
    myButton(QWidget *parent, const char *name, const char *normal, const char *press,
             const char *disable, bool enable, void *data);
    myButton(QWidget *parent, const char *name);  /* never called; signature a guess */
    ~myButton();
    bool is_enable();
    void set_enable(bool enable);
    void set_mask(QPixmap *pix);
protected:
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
signals:
    void clicked(void *data);
    void clicked();
private:
    bool enabled;                   /* +0x99 */
    int type;                       /* +0x9c see above */
    void *data;                     /* +0xa0 passed by clicked(void *) */
    QPixmap *pix_normal;            /* +0xa4 */
    QPixmap *pix_press;             /* +0xa8 */
    QPixmap *pix_disable;           /* +0xac */
    QString sound;                  /* +0xb0 played on press (types 9, 11) */
    unsigned int alpha;             /* +0xb4 mask threshold << 24 (set_mask) */
};

#endif
