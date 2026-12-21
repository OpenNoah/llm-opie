/*
 * captureword.h: the part of libCaptureWord that the dictionary apps use
 * (the popup that looks up a selected word). The library ships without a
 * header: the class follows the library's symbols (248 bytes from the
 * vendor's stack frames), the parameter names are ours.
 */
#ifndef CAPTUREWORD_H
#define CAPTUREWORD_H

#include <nmqdialog.h>

class CaptureWord : public NMQDialog
{
    Q_OBJECT
public:
    CaptureWord(const QString &word, const QRect &rect, const QPoint &pos,
                QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~CaptureWord();
private:
    char m_priv[248 - sizeof(NMQDialog)];
};

#endif
