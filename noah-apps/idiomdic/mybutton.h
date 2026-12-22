/*
 * mybutton.h: MyButton, the picture buttons of idiomdic's (成语大辞典)
 * entry window footer: a normal, a pressed and a disabled picture from
 * /opt/QtPalmtop/pics/np1000/dict/.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 184); names are ours. No Q_OBJECT (vendor: the class has no
 * meta object of its own).
 */
#ifndef MYBUTTON_H
#define MYBUTTON_H

#include <qbutton.h>
#include <qimage.h>
#include "idiomglobal.h"

class MyButton : public QButton
{
public:
    MyButton(const QString &normal, const QString &down, const QString &disabled,
             QWidget *parent = 0, const char *name = 0);

protected:
    void drawButton(QPainter *p);

private:
    QImage m_normal;                /* +0xac */
    QImage m_down;                  /* +0xb0 */
    QImage m_disabled;              /* +0xb4 */
};

#endif
