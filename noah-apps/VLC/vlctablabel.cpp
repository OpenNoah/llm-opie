/* vlctablabel.cpp: vlcTabLabel and changeBlName. See vlctablabel.h. */

#include "vlctablabel.h"
#include <stdlib.h>        /* getenv */

/* The NK2 picture directory every unit with NK2 headers gets (unused here). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void vlcTabLabel::mouseReleaseEvent(QMouseEvent*)
{
    emit labelPlace(m_id);
}

vlcTabLabel::~vlcTabLabel()
{
}

vlcTabLabel::vlcTabLabel(QString text, int w, int h, int id, int size, QWidget* parent, char* name)
    : QLabel(parent, name, 0)
{
    QString s;
    QFont f(font());
    f.setPointSize(size);
    setFont(f);
    setFixedSize(w, h);
    s = " " + text;
    setText(s);
    m_id = id;
}
