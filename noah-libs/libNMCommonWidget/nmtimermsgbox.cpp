/*
 * nmtimermsgbox.cpp: NMTimerMsgBox. information() creates and shows a box
 * and keeps it in m_spMesssageBox; the timer closes it (without deleting).
 */
#include "nmtimermsgbox.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "nmcommondefs.h"

#include <qtimer.h>
#include <qpixmap.h>
#include <qpainter.h>

NMTimerMsgBox *NMTimerMsgBox::m_spMesssageBox;

void NMTimerMsgBox::procTimeout()
{
    m_timer->stop();
    close();
}

NMTimerMsgBox::NMTimerMsgBox(QString background, QString icon, QString caption, QString text,
                             QWidget *parent, const char *name, bool, WFlags, bool)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    m_icon = icon;
    m_text = text;
    setCaption(caption);
    setGeometry(64, 26, 188, 92);
    setFixedSize(188, 92);
#ifdef NOAH_HOST_RESIZE
    move(noahPopupPos(parent, 64, 26));
#endif
    if (!background.isNull() && !background.isEmpty())
        setBackgroundPixmap(QPixmap(Dict_qembed_findData(background.latin1())));
    m_timer = new QTimer(this);
    m_timer->start(2000);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeout()));
}

NMTimerMsgBox::~NMTimerMsgBox()
{
}

int NMTimerMsgBox::information(QString background, QString icon, QString caption, QString text)
{
    m_spMesssageBox = new NMTimerMsgBox(background, icon, caption, text);
    m_spMesssageBox->show();
    return 0;
}

void NMTimerMsgBox::paintEvent(QPaintEvent *)
{
    QPainter p;
    p.begin(this);
    QFontMetrics fm(p.font());
    short x = (188 - fm.width(m_text)) >> 1;
    short y = (fm.height() + 92) >> 1;
    if (!m_icon.isNull() && !m_icon.isEmpty()) {
        p.drawPixmap(10, 10, QPixmap(Dict_qembed_findData(m_icon.latin1())));
        p.drawText(x, y, m_text);
    } else
        p.drawText(x, y, m_text);
    p.end();
}
