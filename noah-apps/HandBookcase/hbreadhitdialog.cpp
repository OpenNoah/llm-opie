// HBReadHitDialog (see hbreadhitdialog.h).

#include "hbreadhitdialog.h"
#include <qframe.h>
#include <qlayout.h>
#include <qpushbutton.h>
#include <qlabel.h>
#include <qtimer.h>
#include "hbpublic.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

static QRect s_geometry(73, 58, 167, 90);
static QColor s_bgColor(Qt::white);

HBReadHitDialog::~HBReadHitDialog()
{
}

void HBReadHitDialog::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    NK2Dialog::keyPressEvent(e);
    switch (e->key()) {
    case Key_Left:
    case Key_Up:
    case Key_Right:
    case Key_Down:
    case Key_Prior:
    case Key_Next:
        if (m_btnBegin->isDefault())
            m_btnBookmark->setDefault(true);
        else
            m_btnBegin->setDefault(true);
        break;
    }
}

void HBReadHitDialog::initUI()
{
    s_bgColor = colorGroup().background();
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("Read Hit"));
#ifdef NOAH_HOST_RESIZE
    setGeometry(noahPopupRect(parentWidget(), s_geometry));
#else
    setGeometry(s_geometry);
#endif
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    setBackgroundColor(s_bgColor);
    QFrame *frame = new QFrame(this, 0, 0, true);
    m_frame = frame;
    setCentralWidget(frame);
    frame->setBackgroundColor(s_bgColor);
    m_layout = new QVBoxLayout(frame, 8, 8, 0);
    m_btnBegin = new QPushButton(tr("From Begin"), frame, 0);
    m_btnBegin->setFixedWidth(90);
    connect(m_btnBegin, SIGNAL(clicked()), this, SLOT(reject()));
    m_btnBegin->setDefault(true);
    m_btnBookmark = new QPushButton(tr("From Bookmark"), frame, 0);
    m_btnBookmark->setFixedWidth(90);
    connect(m_btnBookmark, SIGNAL(clicked()), this, SLOT(accept()));
    m_progress = new QLabel(QString(">"), frame, 0, 0);
    m_progress->setBackgroundColor(s_bgColor);
    m_layout->addWidget(m_btnBegin, 0, 0);
    m_layout->addWidget(m_btnBookmark, 0, 0);
    m_layout->addWidget(m_progress, 0, 0);
    m_ticks = 0;
    m_timer = new QTimer(this, 0);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(incProgress()));
    m_timer->start(1000, false);
}

void HBReadHitDialog::incProgress()
{
    m_ticks++;
    m_progress->setText(m_progress->text() += QString(">"));
    if (m_ticks > 20) {
        m_timer->stop();
        reject();
    }
}

HBReadHitDialog::HBReadHitDialog(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    initUI();
}
