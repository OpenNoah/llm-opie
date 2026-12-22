/*
 * labalbutton.cpp: NKBLabalButton, an answer in the test window (see
 * labalbutton.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextview.h>
#include <qtextcodec.h>
#include "nkbglobal.h"
#include "labalbutton.h"
#include "button.h"

int NKBLabalButton::getButtonWidth()
{
    return width();
}

int NKBLabalButton::getButtonHeight()
{
    return height();
}

/* The widget gets as high as its text. */
void NKBLabalButton::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    m_pLabel->adjustSize();
    int b = m_pButton->height();
    int l = m_pLabel->height();
    if (b >= l)
        setFixedHeight(b);
    else
        setFixedHeight(l - 8);
}

NKBLabalButton::~NKBLabalButton()
{
    if (m_pButton) {
        delete m_pButton;
        m_pButton = 0;
    }
    if (m_pLabel) {
        delete m_pLabel;
        m_pLabel = 0;
    }
}

void NKBLabalButton::setButtonCaption(QString text)
{
    m_caption = text;
    m_pButton->setCaption(text);
    doChangeHeight();
}

void NKBLabalButton::setLabelCaption(QString text)
{
    m_text = text.stripWhiteSpace();
    m_pLabel->setText(QString("<font color=#0000FF>")
                      += QTextCodec::codecForName("gbk")->toUnicode(m_text.latin1()));
    doChangeHeight();
}

NKBLabalButton::NKBLabalButton(QString label, const QString &normal, const QString &down,
                               const QString &disable, QString caption, QWidget *parent,
                               const char *name)
    : QWidget(parent, name, 0)
{
    m_pButton = new NKBButton(normal, down, disable, this, m_caption.latin1());
    m_pButton->setGeometry(8, 8, 19, 19);
    m_pButton->setFlat(TRUE);
    m_pButton->drawButtonBackground();
    connect(m_pButton, SIGNAL(clicked()), this, SIGNAL(buttonClick_signals()));
    m_pLabel = new QTextView(this, 0);
    m_pLabel->setFrameStyle(QFrame::NoFrame);
    m_pLabel->setGeometry(27, 0, 311, 19);
    m_pLabel->setTextFormat(Qt::RichText);
    m_pLabel->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pLabel->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pLabel->setFrameStyle(QFrame::NoFrame);
    m_pLabel->setFixedWidth(311);
    setFixedWidth(300);
    setLabelCaption(label);
    setButtonCaption(caption);
    repaint();
}

void NKBLabalButton::doChangeHeight()
{
    repaint();
}

NKBLabalButton::NKBLabalButton(QString label, const QPixmap &normal, const QPixmap &down,
                               const QPixmap &disable, QString caption, QWidget *parent,
                               const char *name)
    : QWidget(parent, name, 0)
{
    m_pButton = new NKBButton(normal, down, disable, this, m_caption.latin1());
    m_pButton->setGeometry(8, 8, 19, 19);
    m_pButton->setFlat(TRUE);
    m_pButton->drawButtonBackground();
    connect(m_pButton, SIGNAL(clicked()), this, SIGNAL(buttonClick_signals()));
    m_pLabel = new QTextView(this, 0);
    m_pLabel->setFrameStyle(QFrame::NoFrame);
    m_pLabel->setGeometry(27, 0, 311, 19);
    m_pLabel->setTextFormat(Qt::RichText);
    m_pLabel->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pLabel->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pLabel->setFrameStyle(QFrame::NoFrame);
    m_pLabel->setFixedWidth(311);
    setFixedWidth(300);
    setLabelCaption(label);
    setButtonCaption(caption);
    doChangeHeight();
}
