/*
 * translatecanceler_v2.h: TranslateCanceler, the vendor revision of the
 * second dictionary family (ancientchi, newtech, oxforddict, ...). The
 * event filter of the entry windows: a tap in one text view clears the
 * selection of the other one ("Head" vs "Detail") and sets m_bReported.
 *
 * App code, not a library: reconstructed from the vendor binaries, where
 * everything is inline (one weak eventFilter per binary, 336 bytes), 48
 * bytes. Between the other two revisions: the "TranslateCanceler" debug
 * message of translatecanceler.h, but not its Left/Right key filter
 * (translatecanceler_v1.h has neither). The eventFilter copies of
 * ancientchi, newtech, oxforddict, idiomdic and lmdd_dict are identical
 * (strict compare, normalised addresses); modernchi's differs only in its
 * debug string ("********TranslateCanceler").
 *
 * Which vendor objects were built with this revision:
 *
 *   ancientchi: display.o, attrdisplay.o, dictinfo.o
 *   abbrevdic: nm_wnd_ee_detail.o
 *
 * Never include two of the TranslateCanceler headers in one source file:
 * all of them define TranslateCanceler.
 */
#ifndef TRANSLATECANCELER_V2_H
#define TRANSLATECANCELER_V2_H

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
                puts("TranslateCanceler");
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
