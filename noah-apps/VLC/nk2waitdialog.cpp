#include "nk2waitdialog.h"
#include <qpalette.h>
#include <qapplication.h>
#include <qpixmap.h>
#include <stdlib.h>

extern QPixmap nk2LoadPixmap(const QString&);

static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
static QRect   s_nk2Rect( 64, 79, 192, 56 );

NK2WaitDialog::NK2WaitDialog(const QString& text, QWidget* parent,
                             const char* name)
    : QLabel(parent, name, WRepaintNoErase | WStyle_Dialog | WStyle_Customize |
                           WType_Modal | WType_TopLevel),
      m_text(text),
      m_step232(0),
      m_timer50(0),
      m_timer180s(0)
{
    QPalette pal = palette();
    pal.setColor(QColorGroup::Foreground, Qt::white);
    setPalette(pal);
    if (m_text.isEmpty())
        m_text = tr("Waiting please");
    setText(m_text);
    setAlignment(Qt::AlignCenter);
    setGeometry(s_nk2Rect);
    setBackgroundMode(QWidget::NoBackground);
}

void NK2WaitDialog::start()
{
    if (!m_timer50) {
        m_timer50 = new QTimer(this, 0);
        connect(m_timer50, SIGNAL(timeout()), this, SLOT(procOneStep()));
    }
    if (!m_timer180s) {
        m_timer180s = new QTimer(this, 0);
        connect(m_timer180s, SIGNAL(timeout()), this, SLOT(stop()));
    }
    setBackgroundPixmap(nk2LoadPixmap(QString("bg_popup_small")));
    show();
    qApp->installEventFilter(this);
    m_timer50->start(50, TRUE);
    m_timer180s->start(180000, TRUE);
}

void NK2WaitDialog::procOneStep()
{
    m_step232 = 3;
    m_text += QString("...");
    update();
    qApp->processEvents();
}

void NK2WaitDialog::stop()
{
    if (m_timer50)
        m_timer50->stop();
    if (m_timer180s)
        m_timer180s->stop();
    qApp->removeEventFilter(this);
    hide();
}

void NK2WaitDialog::paintEvent(QPaintEvent* e)
{
    if (e)
        QFrame::paintEvent(e);
}

NK2WaitDialog::~NK2WaitDialog()
{
    if (m_timer50) {
        delete m_timer50;
        m_timer50 = 0;
    }
    if (m_timer180s) {
        delete m_timer180s;
        m_timer180s = 0;
    }
}

