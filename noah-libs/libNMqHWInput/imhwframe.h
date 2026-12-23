/*
 * imhwframe.h: IMHWFrame of libNMqHWInput, the panel for handwriting. Only what the
 * programs of the player use; the size is the vendor's.
 */
#ifndef IMHWFRAME_H
#define IMHWFRAME_H

#include <qwidget.h>

class IMHWFrame : public QWidget
{
public:
    IMHWFrame(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    /* signal signalSendChar(WORD): a character was recognised */

private:
    char m_private[724 - sizeof(QWidget)];
};

#endif
