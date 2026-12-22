/*
 * translatecanceler_v3.h: TranslateCanceler, the revision of newstandard
 * and prodic: the event filter of the entry
 * windows' text views without the views' pointers. A tap in a view only sets
 * m_bReported.
 *
 * App code, not a library: reconstructed from the vendor binary, where
 * everything is inline (one weak eventFilter per binary, 108 bytes), 40
 * bytes. The other revisions (translatecanceler.h, _v1.h, _v2.h) also clear
 * the other view's selection.
 *
 * Which vendor objects were built with this revision:
 *
 *   newstandard: display.o, intro.o, displaytext.o
 *   prodic: display.o, intro.o
 *
 * Never include two of the TranslateCanceler headers in one source file:
 * all of them define TranslateCanceler.
 */
#ifndef TRANSLATECANCELER_V3_H
#define TRANSLATECANCELER_V3_H

#include <stdio.h>
#include <qobject.h>
#include <qevent.h>

class TranslateCanceler : public QObject
{
public:
    TranslateCanceler(QObject *parent) : QObject(parent), m_bReported(FALSE) {}
protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::MouseButtonPress) {
            if (!m_bReported) {
                m_bReported = TRUE;
                puts("TranslateCanceler");
            }
        }
        return FALSE;
    }
public:
    /* set by the first tap in a view; the windows' procSelTextTranslate()
       clears it, procTranslate() does nothing once it is set */
    bool m_bReported;           /* +0x24 */
};

#endif
