// STWaitDialog: a message while something is done (libtutorship.so).
#include "stwaitdialog.h"

#include <qapplication.h>
#include <qpixmap.h>

#include "qview.h"

static QRect place(64, 92, 192, 56);

STWaitDialog::~STWaitDialog()
{
    delete stepTimer;
    stepTimer = NULL;
    delete stopTimer;
    stopTimer = NULL;
}

STWaitDialog::STWaitDialog(const QString &t, QWidget *parent, const char *name)
    : QLabel(parent, name, WType_TopLevel | WType_Modal | WStyle_Customize | WStyle_Dialog | WRepaintNoErase), text(t)
{
    step = 0;
    stepTimer = NULL;
    stopTimer = NULL;
    if (text.isEmpty())
        text = tr("请稍候");
    setText(text);
    setAlignment(AlignCenter);
    QPalette p(palette());
    p.setColor(QColorGroup::Foreground, white);
    setPalette(p);
    setGeometry(place);
#ifdef NOAH_HOST_RESIZE
    qvCentre(this);
#endif
    setBackgroundPixmap(QPixmap(nk2_qembed_findData("POPUP_BG.png")));
}

void STWaitDialog::procOneStep()
{
    step = 3;
    text += QString("...");
    update();
    qApp->processEvents();
}

void STWaitDialog::start()
{
    if (!stepTimer) {
        stepTimer = new QTimer(this);
        connect(stepTimer, SIGNAL(timeout()), this, SLOT(procOneStep()));
    }
    if (!stopTimer) {
        stopTimer = new QTimer(this);
        connect(stopTimer, SIGNAL(timeout()), this, SLOT(stop()));
    }
    show();
    qApp->installEventFilter(this);
    stepTimer->start(50, true);
    stopTimer->start(180000, true);
}

void STWaitDialog::stop()
{
    if (stepTimer)
        stepTimer->stop();
    if (stopTimer)
        stopTimer->stop();
    qApp->removeEventFilter(this);
    hide();
}

void STWaitDialog::paintEvent(QPaintEvent *e)
{
    if (e)
        QFrame::paintEvent(e);
}
