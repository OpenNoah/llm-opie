/*
 * translatecanceler.h: TranslateCanceler as modernchi's display.o has it:
 * dictcommon/translatecanceler_v2.h with another debug message
 * ("********TranslateCanceler"). The entry window's event filter: a tap in
 * one text view clears the selection of the other one ("Head" vs
 * "Detail") and sets m_bReported.
 *
 * App code, not a library: everything is inline (one weak eventFilter),
 * 48 bytes. A local copy because the vendor objects differ from the
 * shared revision (the string).
 */
#ifndef TRANSLATECANCELER_H
#define TRANSLATECANCELER_H

#include <stdio.h>
#include <string.h>
#include <qobject.h>
#include <qevent.h>
#include <nmgui.h>

class TranslateCanceler : public QObject
{
public:
    TranslateCanceler(QObject *parent) : QObject(parent), m_bReported(FALSE), m_pHead(0), m_pDetail(0) {}
protected:
    bool eventFilter(QObject *o, QEvent *e)
    {
        if (e->type() == QEvent::MouseButtonPress) {
            if (o->parent()) {
                if (strcmp(o->parent()->name(), "Head") == 0) {
                    m_pHead = (NMQTextView *)o->parent();
                    if (m_pDetail)
                        m_pDetail->clearSelection();
                } else if (strcmp(o->parent()->name(), "Detail") == 0) {
                    m_pDetail = (NMQTextView *)o->parent();
                    if (m_pHead)
                        m_pHead->clearSelection();
                }
            }
            if (!m_bReported) {
                m_bReported = TRUE;
                puts("********TranslateCanceler");
            }
        }
        return FALSE;
    }
public:
    /* set by the first tap in a view (and by the windows' closeEvent);
       the windows' procTranslate() clears or tests it (ancientchi) */
    bool m_bReported;           /* +0x24 */
private:
    NMQTextView *m_pHead;       /* +0x28 */
    NMQTextView *m_pDetail;     /* +0x2c */
};

#endif
