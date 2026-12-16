/* CTextEdit — skeleton bodies (round 8l). The vendor map is in the
 * header; the bodies land with the CRichText-cluster round. */

#include "ctextedit.h"
#include <qmime.h>

CTextEdit::CTextEdit(QWidget* parent, const char* name)
    : QScrollView(parent, name, 0)
{
    /* vendor C1 @0x4e6564 (156 B): the QScrollView(parent, name, 0)
     * base via the [0x6460C4] stub (verified) + the vtable stores
     * (incl. the +568 secondary — MI pattern) PENDING. */
}

CTextEdit::~CTextEdit()
{
}

void CTextEdit::setText(const QString&)
{
}

void CTextEdit::setTextFormat(int)
{
}

void CTextEdit::setPaper(const QBrush&)
{
}

QMimeSourceFactory* CTextEdit::mimeSourceFactory() const
{
    return 0;
}

void CTextEdit::setMimeSourceFactory(QMimeSourceFactory*)
{
}