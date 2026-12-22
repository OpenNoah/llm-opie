/*
 * mybutton.cpp: the gel_link list helpers and myButton (vendor TU
 * 0x5a87b8..0x5ac5a4).
 *
 * gel_link_node_remove, gel_link_node_insert and gel_link_free are called
 * from nowhere, so the vendor's link did not export them: their names are
 * guesses.
 */
/* The gel_link helpers come before the Qt headers: the vendor emitted them
 * ahead of every inline function from those headers (its .pdr records,
 * notes 17), which g++ does only when they are defined first. The order
 * among them is the vendor's except gel_link_free, which the vendor has
 * after gel_link_seek and g++ puts last in every order tried. */
#include <stdlib.h>

/* also in mybutton.h, which skips it when this is defined */
struct _gel_link_entry
{
    _gel_link_entry *prev;
    _gel_link_entry *next;
};
#define GEL_LINK_ENTRY_DEFINED

/* Unlink node from the list at *head. */
void gel_link_node_remove(_gel_link_entry **head, _gel_link_entry *node)
{
    if (node->prev->next == NULL) {
        *head = node->next;
        if (node->next != NULL)
            node->next->prev = node->prev;
    } else {
        node->prev->next = node->next;
        if (node->next == NULL)
            (*head)->prev = node->prev;
        else
            node->next->prev = node->prev;
    }
    node->prev = NULL;
    node->next = NULL;
}

/* Append node at the tail of the list at *head. */
void gel_link_node_append(_gel_link_entry **head, _gel_link_entry *node)
{
    if (*head == NULL) {
        *head = node;
        node->next = NULL;
        node->prev = node;
    } else {
        node->next = (*head)->prev->next;
        node->prev = (*head)->prev;
        (*head)->prev->next = node;
        (*head)->prev = node;
    }
}

/* Insert node after "after", or at the head when after is NULL. */
void gel_link_node_insert(_gel_link_entry **head, _gel_link_entry *node,
                          _gel_link_entry *after)
{
    if (*head == NULL) {
        *head = node;
        node->next = NULL;
        node->prev = node;
    } else if (after == NULL) {
        /* Vendor quirk: the new head's next is set to the old head's next
         * instead of the old head, so the old head drops out of the forward
         * chain. (Unused.) */
        node->prev = (*head)->prev;
        node->next = (*head)->next;
        (*head)->prev = node;
        *head = node;
    } else {
        node->prev = after;
        node->next = after->next;
        after->next = node;
        if (node->next == NULL)
            (*head)->prev = node;
        else
            node->next->prev = node;
    }
}

/* The n-th entry after head (NULL if the list is shorter). */
_gel_link_entry *gel_link_seek(_gel_link_entry *head, int n)
{
    _gel_link_entry *p = head;

    while (p != NULL) {
        if (n <= 0)
            break;
        p = p->next;
        n--;
    }
    return p;
}

/* free() every entry of the list at *head. */
void gel_link_free(_gel_link_entry **head)
{
    while (*head != NULL) {
        _gel_link_entry *p = *head;
        *head = (*head)->next;
        free(p);
    }
}

#include "mybutton.h"
#include "qpetsoundplayer.h"

#include <qpixmap.h>
#include <qbitmap.h>
#include <qimage.h>
#include <qpainter.h>

#include <stdio.h>
#include <stdlib.h>

void myButton::paintEvent(QPaintEvent *e)
{
    QPainter p(this);

    if (enabled) {
        if (pix_normal != NULL)
            p.drawPixmap(0, 0, *pix_normal);
    } else {
        if (pix_disable != NULL)
            p.drawPixmap(0, 0, *pix_disable);
    }
}



myButton::myButton(QWidget *parent, const char *name, const char *normal, const char *press,
                   const char *disable, bool enable, void *d)
    : QWidget(parent, name)
{
    enabled = enable;
    type = 5;
    data = d;
    pix_normal = NULL;
    pix_press = NULL;
    pix_disable = NULL;
    if (normal != NULL)
        pix_normal = new QPixmap(QString(normal));
    if (press != NULL)
        pix_press = new QPixmap(QString(press));
    if (disable != NULL)
        pix_disable = new QPixmap(QString(disable));
    if (disable != NULL) {
        if (enable)
            setBackgroundPixmap(*pix_normal);
        else
            setBackgroundPixmap(*pix_disable);
    } else {
        setBackgroundPixmap(*pix_normal);
    }
}


myButton::myButton(QWidget *parent, const char *name, const QPixmap &normal, QPixmap &press)
    : QWidget(parent, name)
{
    enabled = true;
    type = 9;
    pix_normal = NULL;
    pix_press = NULL;
    pix_disable = NULL;
    pix_normal = new QPixmap(normal);
    setBackgroundPixmap(*pix_normal);
    pix_press = new QPixmap(press);
}

void myButton::mouseReleaseEvent(QMouseEvent *e)
{
    QPainter p(this);

    switch (e->button()) {
    case LeftButton:
        switch (type) {
        case 9:
        case 11:
            if (enabled) {
                if (pix_normal != NULL)
                    p.drawPixmap(0, 0, *pix_normal);
                emit clicked(data);
                emit clicked();
            }
            break;
        case 5:
            if (enabled) {
                if (pix_normal != NULL)
                    setBackgroundPixmap(*pix_normal);
                emit clicked(data);
                emit clicked();
            }
            break;
        }
        break;
    }
}


/* Each state picture is drawn over the parent's background at (x, y), so
 * the button needs no mask. */
myButton::myButton(QWidget *parent, const char *name, int x, int y,
                   const char *normal, const char *press, const char *snd,
                   const char *disable, bool enable)
    : QWidget(parent, name)
{
    QPixmap pm;
    pm.load(QString(normal));
    int w = pm.width();
    int h = pm.height();
    QWidget::setGeometry(x, y, w, h);
    enabled = enable;
    type = 11;
    pix_normal = NULL;
    pix_press = NULL;
    pix_disable = NULL;
    pix_normal = new QPixmap();
    pix_press = new QPixmap();
    pix_disable = new QPixmap();
    pix_normal->resize(w, h);
    pix_press->resize(w, h);
    pix_disable->resize(w, h);
    QPainter p(this);
    QPixmap back;
    back.resize(w, h);
    back.fill(parent, x, y);

    pm.load(QString(normal));
    p.end();
    p.begin(pix_normal);
    p.drawPixmap(0, 0, back);
    p.drawPixmap(0, 0, pm);

    pm.load(QString(press));
    p.end();
    p.begin(pix_press);
    p.drawPixmap(0, 0, back);
    p.drawPixmap(0, 0, pm);

    pm.load(QString(disable));
    p.end();
    p.begin(pix_disable);
    p.drawPixmap(0, 0, back);
    p.drawPixmap(0, 0, pm);
    p.end();

    if (snd != NULL)
        sound.append(QString(snd));
}

/* Never called (both copies are unexported at 0x5a9dd8 / 0x5a9edc), so the
 * vendor name and parameter types are unknown: a button without pictures. */
myButton::myButton(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    enabled = true;
    type = 8;
    pix_normal = NULL;
    pix_press = NULL;
    pix_disable = NULL;
}

myButton::myButton(QWidget *parent, const char *name, int x, int y, int w, int h,
                   const char *normal, const char *press, const char *snd,
                   unsigned char a, const char *disable, bool enable)
    : QWidget(parent, name)
{
    QWidget::setGeometry(x, y, w, h);
    enabled = enable;
    type = 11;
    pix_normal = NULL;
    pix_press = NULL;
    pix_disable = NULL;
    alpha = a << 24;
    if (normal != NULL) {
        pix_normal = new QPixmap(QString(normal));
        set_mask(pix_normal);
    }
    if (press != NULL)
        pix_press = new QPixmap(QString(press));
    if (disable != NULL)
        pix_disable = new QPixmap(QString(disable));
    if (snd != NULL)
        sound.append(QString(snd));
}

myButton::~myButton()
{
    delete pix_normal;
    delete pix_press;
    delete pix_disable;
}


/* Use pix's mask as the widget mask; a picture without one gets a mask
 * built from its alpha channel (pixels with alpha below the threshold are
 * made transparent). */
void myButton::set_mask(QPixmap *pix)
{
    const QBitmap *m;

    m = pix->mask();
    if (m != NULL) {
        clearMask();
        setMask(*m);
    } else {
        puts("\n**PET**  WARNING : oiginal picture can't create mask bitmap ! ");
        QImage img;
        img = *pix;
        int x;
        int y;
        for (y = 0; y < img.height(); y++) {
            for (x = 0; x < img.width(); x++) {
                unsigned int c = img.pixel(x, y);
                if ((c & 0xff000000) < alpha)
                    c &= 0x00ffffff;
                else
                    c |= 0xff000000;
                img.setPixel(x, y, c);
            }
        }
        QPixmap tmp;
        tmp = img;
        m = tmp.mask();
        if (m != NULL) {
            clearMask();
            setMask(*m);
            puts("\n**PET**  WARNING : try create bitmap, set mask ok! ");
        }
    }
}

bool myButton::is_enable()
{
    return enabled;
}

void myButton::set_enable(bool enable)
{
    if (enable != enabled) {
        if (enable)
            setBackgroundPixmap(*pix_normal);
        else
            setBackgroundPixmap(*pix_disable);
        enabled = enable;
    }
}

void myButton::mousePressEvent(QMouseEvent *e)
{
    QPainter p(this);

    switch (e->button()) {
    case LeftButton:
        switch (type) {
        case 9:
        case 11:
            if (enabled) {
                if (!sound.isNull())
                    QPetSoundPlayer::PlaySound(sound, true);
                if (pix_press != NULL)
                    p.drawPixmap(0, 0, *pix_press);
            }
            break;
        case 5:
            if (enabled && pix_press != NULL)
                p.drawPixmap(0, 0, *pix_press);
            break;
        case 8:
            emit clicked(data);
            emit clicked();
            break;
        }
        break;
    }
}
