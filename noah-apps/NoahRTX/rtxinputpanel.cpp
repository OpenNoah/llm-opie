#include "rtxinputpanel.h"

#include <qfont.h>
#include <qpalette.h>

#include "nk2stylebutton.h"
#include "noahrtx.h"

RTXMultiLineEdit::RTXMultiLineEdit(QWidget *parent, const char *name)
    : QMultiLineEdit(parent, name)
{
}

void RTXMultiLineEdit::keyPressEvent(QKeyEvent *e)
{
    // vendor: keys of the device
    if (e->key() == Key_Menu || e->key() == Key_F3 || e->key() == Key_F4 || e->key() == Key_F2)
        return;
#ifdef NOAH_HOST_PORT           // Return sends, with Shift or Control it is a new line
    if ((e->key() == Key_Return || e->key() == Key_Enter) && !(e->state() & (ShiftButton | ControlButton))) {
        ((RTXInputPanel *)parentWidget())->send();
        return;
    }
#endif
    QMultiLineEdit::keyPressEvent(e);
}

RTXInputPanel::RTXInputPanel(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    initUI();
}

RTXInputPanel::~RTXInputPanel()
{
}

void RTXInputPanel::initUI()
{
    setBackgroundMode(FixedPixmap);
    setBackgroundPixmap(rtxLoadPixmap("inputedit_bg"));
    m_edit = new RTXMultiLineEdit(this);
    setFocusProxy(m_edit);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setFrameStyle(0);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_edit->setDefInputMethods(29, 16);
    m_edit->setBackgroundColor(Qt::black);
    m_send = new NK2StyleButton(tr("发送"), this);
    m_send->setColor(Qt::white);
    QImage img = rtxLoadImage("button2_clk");
    m_send->setClickImage(img);
    img = rtxLoadImage("button2");
    m_send->setNormalImage(img);
    m_send->setFixedSize(img.width(), img.height());
    connect(m_send, SIGNAL(clicked()), this, SLOT(procSendClicked()));
}

void RTXInputPanel::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    m_edit->setGeometry(2, 2, width() - m_send->width() - 6, height() - 4);
    m_send->move(width() - m_send->width() - 2, height() - m_send->height() - 2);
}

// Nothing calls it, the name is ours
QString RTXInputPanel::text()
{
    return m_edit->text();
}

void RTXInputPanel::clear()
{
    m_edit->clear();
}

void RTXInputPanel::insert(QString text)
{
    m_edit->insert(text);
}

void RTXInputPanel::setFontColor(int color)
{
    QPalette pal = m_edit->palette();
    pal.setColor(QColorGroup::Text, QColor(color));
    m_edit->setPalette(pal);
}

void RTXInputPanel::setFontSize(int size)
{
    QFont f = m_edit->font();
    f.setPointSize(size);
    m_edit->setFont(f);
}

void RTXInputPanel::setFontName(QString name)
{
    if (name != "") {
        QFont f = m_edit->font();
        f.setFamily(name);
        m_edit->setFont(f);
    }
}

void RTXInputPanel::procSendClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    emit sendMSG(m_edit->text());
    m_edit->setFocus();
}
