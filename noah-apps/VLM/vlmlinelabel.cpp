/* vlmlinelabel.cpp: vlmLineLabel: a plain coloured bar used as a separator, see vlmlinelabel.h. */

#include "vlmlinelabel.h"
#include <qcolor.h>
#include <qlabel.h>

/* @0x493b58 */
vlmLineLabel::~vlmLineLabel()
{
}

/* @0x493ba8 */
vlmLineLabel::vlmLineLabel(int w, int h, QWidget* parent, char* name, int color)
    : QLabel(parent, name)
{
    setFixedSize(w, h);
    if (color == 0) {
        setBackgroundColor(foregroundColor());
        return;
    }
    setBackgroundColor(QColor(color));
}
