/*
 * NMMessageDialog private block (vendor: an 80-byte block at +168, created in the
 * constructor, fields read back from every vendor function; decoded 2026-12-18).
 * Shared with NMPopupInputDialog, which derives from NMMessageDialog.
 */
#ifndef NM_MESSAGE_DIALOG_P_H
#define NM_MESSAGE_DIALOG_P_H

#include <qpixmap.h>

class QTimer;
class QLabel;
class QWidget;
class QSignal;
class NMMsgButton;

struct NMMessageDialogPrivate
{
    NMMessageDialogPrivate()
    {
        timer = 0;
        icon = 0;
        extra = 0;
        text = 0;
        image = 0;
        for ( int i = 0; i < 3; i++ ) {
            button[ i ] = 0;
            signal[ i ] = 0;
        }
        timeout = -1;
        buttonCount = 0;
        autoDelete = FALSE;
        pressed = FALSE;
    }

    QTimer *timer;              // +0   created by show() when timeout >= 0
    QLabel *icon;               // +4   "icon label" (setIconImage)
    QWidget *extra;             // +8   deleted by the destructor; NMMessageDialog never creates it
    QLabel *text;               // +12  the message text (setText)
    QLabel *image;              // +16  "image label" (setImage)
    NMMsgButton *button[ 3 ];   // +20  "msg button" (setButton)
    QSignal *signal[ 3 ];       // +32  per-button receiver signal (setButton)
    int timeout;                // +44  -1 = none, else 2500 ms (setTimer)
    int buttonCount;            // +48
    bool autoDelete;            // +52
    int iconType;               // +56  set to 4 by setIconImage; never initialised (as in the vendor)
    QPixmap buttonBg;           // +60  the button strip, painted by adjustForm
    bool pressed;               // +76  mouse pressed inside a button-less dialog
};

#endif // NM_MESSAGE_DIALOG_P_H
