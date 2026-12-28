// MLWaiting (see mlwaiting.h).

#include "mlwaiting.h"
#include <qlabel.h>
#include <qlayout.h>
#include <qmovie.h>
#include <qpe/qpeapplication.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

MLWaiting::MLWaiting(QWidget *parent, const char *name)
    : QDialog(parent, name, TRUE, WStyle_Customize), m_label(0)
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    setBackgroundMode(PaletteBase);
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parent, QRect(143, 103, 34, 34)));
#else
    setGeometry(143, 103, 34, 34);
#endif
    QHBoxLayout *layout = new QHBoxLayout(this);
    m_label = new QLabel(QString("pic"), this);
    QMovie movie(QString("/opt/QtPalmtop/pics/np1000/MultiLearning/progress.gif"));
    m_label->setMovie(movie);
    layout->addWidget(m_label);
    m_label->setAlignment(AlignCenter);
}
