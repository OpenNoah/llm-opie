/*
 * nmmessagedialog.cpp: NMMessageDialog. The text is painted at (35, 35) on
 * the frame picture; keys are ignored; the timer closes and deletes the
 * dialog.
 */
#include "nmmessagedialog.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "nmcommondefs.h"

#include <qlabel.h>
#include <qlayout.h>
#include <qtimer.h>
#include <qpainter.h>

void NMMessageDialog::keyPressEvent(QKeyEvent *)
{
}

void NMMessageDialog::keyReleaseEvent(QKeyEvent *)
{
}

void NMMessageDialog::information(QWidget *parent, const QString &text, int msec, int w, int h)
{
    NMMessageDialog *dlg = new NMMessageDialog(parent, "", TRUE);
    dlg->m_label->setFixedSize(w, h);
    dlg->m_label->setAlignment(AlignCenter);
    dlg->m_label->setFrameStyle(QFrame::StyledPanel);
    dlg->setFixedSize(w, h);
    dlg->m_text = text;
    QImage img(Dict_qembed_findData("/pics/np1000/dict/deco_messageframe.png"));
    img = img.smoothScale(w, h);
    dlg->m_frame = img;
    dlg->m_frameHeight = dlg->m_frame.height();
    dlg->m_frameWidth = dlg->m_frame.width();
#ifdef NOAH_HOST_RESIZE
    dlg->move(noahPopupPos(parent, (320 - w) / 2, (240 - h) / 2 - 27));
#else
    dlg->move((320 - w) / 2, (240 - h) / 2 - 27);
#endif
    dlg->m_timer->start(msec, TRUE);
    dlg->show();
}

NMMessageDialog::~NMMessageDialog()
{
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_label) {
        delete m_label;
        m_label = 0;
    }
}

/* Vendor quirk: modal and f are not used; the dialog is always modal with
   WStyle_Customize. */
NMMessageDialog::NMMessageDialog(QWidget *parent, const char *name, bool, WFlags)
    : QDialog(parent, name, TRUE, WStyle_Customize)
{
    m_layout = new QHBoxLayout(this);
    m_layout->setAutoAdd(TRUE);
    m_label = new QLabel(this);
    m_label->setBackgroundMode(NoBackground);
    QPalette pal;
    pal.setColor(QColorGroup::Foreground, white);
    m_label->setPalette(pal);
    m_layout->activate();
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procTimeout()));
}

void NMMessageDialog::timerEvent(QTimerEvent *)
{
    repaint();
}

void NMMessageDialog::paintEvent(QPaintEvent *)
{
    QPainter p(m_label);
    p.drawImage(0, 0, m_frame, 0, 0, m_frameWidth, m_frameHeight);
    p.drawText(35, 35, m_text);
}

void NMMessageDialog::hide()
{
    killTimers();
    m_timer->stop();
    QDialog::hide();
}

void NMMessageDialog::procTimeout()
{
    killTimers();
    m_timer->stop();
    close();
    delete this;
}
