/*
 * gradecanceler.h: TranslateCanceler as gradedic has it, the event filter
 * class of the entry window (GRADEDetailWnd) and the "About" window
 * (GRADEDictInfo): a tap in one text view clears the selection of the other
 * one ("Head" vs "Detail") and sets m_bReported.
 *
 * App code, not a library: reconstructed from the vendor binary, where
 * everything is inline (one weak eventFilter), 48 bytes. An older version
 * than dictcommon/translatecanceler.h (cedict, newecdic): no "Translate-
 * Canceler" message and no key filter, so gradedic keeps its own copy.
 * Neither window installs it on a view, so eventFilter is never called.
 *
 * Only gradedetailwnd.cpp includes this one. The vendor's gradedictinfo.o
 * was built with the newer header (dictcommon/translatecanceler.h): its weak
 * eventFilter copy was dropped at link time for detail's (detail.o comes
 * first), but its "TranslateCanceler" string stayed in .rodata,
 * referenced by no code, at the start of dictinfo's strings. So
 * gradedictinfo.cpp includes dictcommon/translatecanceler.h.
 */
#ifndef GRADECANCELER_H
#define GRADECANCELER_H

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
            if (!m_bReported)
                m_bReported = TRUE;
        }
        return FALSE;
    }
public:
    /* set by the first tap in a view, never cleared: the windows'
       procTranslate() does nothing once it is set */
    bool m_bReported;           /* +0x24 */
private:
    NMQTextView *m_pHead;       /* +0x28 */
    NMQTextView *m_pDetail;     /* +0x2c */
};

#endif
