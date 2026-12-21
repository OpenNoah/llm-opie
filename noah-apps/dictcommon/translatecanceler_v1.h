/*
 * translatecanceler_v1.h: TranslateCanceler, older vendor revision. The
 * event filter class of the dictionary apps' entry windows: a tap in one
 * text view clears the selection of the other one ("Head" vs "Detail") and
 * sets m_bReported.
 *
 * App code, not a library: reconstructed from the vendor binaries, where
 * everything is inline (one weak eventFilter per binary), 48 bytes. Compared
 * with the newer revision (translatecanceler.h): no "TranslateCanceler"
 * debug message and no Left/Right key filter. The eventFilter copies in
 * gradedic and standingdic are identical (strict compare, normalised
 * addresses).
 *
 * Which vendor objects were built with which revision:
 *
 *   revision                 objects
 *   translatecanceler_v1.h   gradedic: gradedetailwnd.o
 *                            standingdic: cbdetailwnd.o
 *   translatecanceler.h      cedict: hydcddetailwnd.o, hydcdsxdetailwnd.o,
 *                                    hydcddictinfo.o
 *                            newecdic: necdetailwnd.o, necsxdetailwnd.o,
 *                                      necdictinfo.o
 *                            gradedic: gradedictinfo.o
 *                            standingdic: cbdictinfo.o
 *
 * In gradedic and standingdic the dictinfo object uses the newer header:
 * its weak eventFilter copy was dropped at link time for detail's (detail.o
 * comes first), but its "TranslateCanceler" string stayed in .rodata,
 * referenced by no code, at the start of dictinfo's strings. Neither window
 * of those two apps installs the filter on a view, so eventFilter is never
 * called there.
 *
 * Never include both headers in one source file: both define
 * TranslateCanceler.
 */
#ifndef TRANSLATECANCELER_V1_H
#define TRANSLATECANCELER_V1_H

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
