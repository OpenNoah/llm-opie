/*
 * translatecanceler.h: TranslateCanceler, the event filter the dictionary
 * apps' entry windows (DetailWnd, SXDetailWnd, DictInfo) install on their
 * text views' viewports. A tap in one view clears the selection of the
 * other one ("Head" vs "Detail"); Left/Right/F5 key events are eaten.
 *
 * App code, not a library: everything is inline (weak copies in the
 * objects), 48 bytes. A local copy because longman's also eats F5, unlike
 * the shared revision (dictcommon/translatecanceler.h).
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
                puts("TranslateCanceler");
            }
        } else if (e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) {
            int key = ((QKeyEvent *)e)->key();
            if (key == Key_Left || key == Key_Right || key == Key_F5)
                return TRUE;
            return FALSE;
        }
        return FALSE;
    }
public:
    /* set by the first tap in a view (and by the DetailWnd closeEvent),
       never cleared: the windows' procTranslate() does nothing once it is
       set (hence the name) */
    bool m_bReported;           /* +0x24 */
private:
    NMQTextView *m_pHead;       /* +0x28 */
    NMQTextView *m_pDetail;     /* +0x2c */
};

#endif
