// The window of libCaptureWord for programs that open this library and take the functions by name (neplayer).

#include "captureword.h"

extern "C" {

void Speakword_Final();

CaptureWord *newCaptureWord(const QString &word, const QRect &rect, const QPoint &pos, QWidget *parent)
{
    return new CaptureWord(word, rect, pos, parent, "CaptureWord", true, 0);
}

void deleteCaptureWord(CaptureWord *window)
{
    delete window;
    Speakword_Final();
}

int execCaptureWord(CaptureWord *window)
{
    return window->QDialog::exec();
}

}
