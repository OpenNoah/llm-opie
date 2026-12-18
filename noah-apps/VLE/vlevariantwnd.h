#ifndef VLEVARIANTWND_H
#define VLEVARIANTWND_H

/* VLEVariantWnd: the variable manager dialog (vendor TU
 * 0x4A8A78..0x4ACDE0 plus its moc code at 0x5BBD60). NOT YET
 * RECONSTRUCTED. Only the static select() entry is declared here, and
 * it is a stub, so VLEProgramWnd can link. The real class is an
 * NK2Dialog with a (char, QWidget*, const char*) constructor, a modal
 * select(bl**, QWidget*) at 0x4AA920 (228 B) that returns exec()'s
 * result and the chosen variable, and show(QWidget*) at 0x4AAA04.
 * Notes 16 §53. */

#include "vlallbl.h"   /* bl */

class QWidget;

class VLEVariantWnd
{
public:
    static int select(bl** out, QWidget* parent);
};

#endif /* VLEVARIANTWND_H */
