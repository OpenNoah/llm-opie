// Dialog: please wait.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qapplication.h>
#include <qframe.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qtimer.h>

#include "dmsglobals.h"
#include "dmswaitingdlg.h"
#include "qpeapplication.h"

static QRect s_rect((gScreenWidth - 192) / 2, (gScreenHeight - 82) / 2, 192, 56);

void DMSWaitingDlg::paintEvent(QPaintEvent *e)
{
    if (!e)
        return;
    QFrame::paintEvent(e);
}

void DMSWaitingDlg::stop()
{
    if (m_236)
        m_236->stop();
    if (m_240)
        m_240->stop();
    qApp->removeEventFilter(this);
    hide();
}

void DMSWaitingDlg::start()
{
    if (!m_236) {
        m_236 = new QTimer(this);
        connect(m_236, SIGNAL(timeout()), this, SLOT(procOneStep()));
    }
    if (!m_240) {
        m_240 = new QTimer(this);
        connect(m_240, SIGNAL(timeout()), this, SLOT(stop()));
    }
    show();
    qApp->installEventFilter(this);
    m_236->start(50, true);
    m_240->start(180000, true);
}

void DMSWaitingDlg::procOneStep()
{
    m_232 = 3;
    m_228.append("...");
    update();
    qApp->processEvents();
}

DMSWaitingDlg::DMSWaitingDlg(const QString &text, QWidget *parent, const char *name)
    : QLabel(parent, name, WType_TopLevel | WType_Modal | WStyle_Customize | WStyle_Dialog | WRepaintNoErase),
      m_228(text), m_232(0), m_236(0), m_240(0)
{
    if (m_228.isEmpty())
        m_228 = tr("请稍候");
    setText(m_228);
    setAlignment(AlignCenter);
    setGeometry(s_rect);
    setBackgroundPixmap(QPixmap(QPEApplication::qpeDir().append("pics/np1000/systemsettings/tis_1.png"), 0));
}

DMSWaitingDlg::~DMSWaitingDlg()
{
    if (m_236)
        delete m_236;
    if (m_240)
        delete m_240;
}
