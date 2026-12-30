#include "mstextview.h"
#include "msmultdocbutton.h"
#include "myqtextview.h"
#include "msglobal.h"
#include <qlabel.h>
#include <qpainter.h>
#include <iostream>

// Not used (vendor)
QPoint MSTextView::getEnd()
{
    return QPoint(0, m_iHeight);
}

void MSTextView::insertBtn(QString text, QString command)
{
    MSMultDocButton *button = new MSMultDocButton(text, "multbtn_bg", m_pBox, "QButton");
    QPixmap pm = getLocalImg("multbtn_bg");
    button->setBackgroundPixmap(pm);
    button->setText(text);
    button->setFixedSize(pm.width(), pm.height());
    button->move((MSGlobal::ScreenWidth - button->width() - 30) / 2, m_iHeight);
    button->LinkCommand(command);
    button->show();
    m_iHeight += button->height() + m_iSpace;
    extendDoc(m_iHeight);
}

QString MSTextView::getText()
{
    if (m_pText)
#ifdef __mips__
        m_pText->text(); // sic: the result is not returned
#else
        return m_pText->text();
#endif
    else
        return "";
}

void MSTextView::insertTitle(QString text)
{
    QLabel *label = new QLabel(m_pBox, "QLabel");
    label->setPixmap(createTitlePixmap(text));
    label->adjustSize();
    label->move(0, m_iHeight);
    label->show();
    m_iHeight += label->height() + m_iSpace;
    extendDoc(m_iHeight);
}

void MSTextView::setText(QString text)
{
    insertText(text);
}

void MSTextView::onHeightIncrease(int h)
{
    resizeContents(contentsWidth(), h);
}

void MSTextView::fullParent(bool fixed)
{
    if (parentWidget()) {
        QSize sz = parentWidget()->size();
        if (fixed)
            setFixedSize(sz);
        resizeContents(sz.width(), sz.height());
        if (m_pBox)
            m_pBox->setFixedSize(viewport()->size());
    }
}

MSTextView::MSTextView(QWidget *parent, const char *name)
    : QScrollView(parent, name)
{
    m_iSpace = 2;
    m_bMult = true;
    m_pBox = 0;
    m_pText = 0;
    m_iHeight = 0;
    setHScrollBarMode(AlwaysOff);
    initUI();
}

MSTextView::~MSTextView()
{
}

void MSTextView::initUI()
{
    if (!m_pBox) {
        m_pBox = new QWidget(viewport());
        m_pBox->move(0, 0);
        addChild(m_pBox);
        m_pBox->show();
        viewport()->setBackgroundColor(m_pBox->backgroundColor());
    }
}

void MSTextView::insertText(QString text)
{
    if (!m_pText) {
        m_pText = new MyQTextView(m_pBox, "QTextView");
        m_pText->setHScrollBarMode(AlwaysOff);
        m_pText->setTextFormat(RichText);
        m_pText->setLineWidth(1);
        m_pText->setPaper(QBrush(white));
        m_pText->setFont(QFont("", 16));
        if (m_bMult)
            m_pText->setVScrollBarMode(AlwaysOff);
    }
    if (m_bMult) {
        m_pText->setFixedSize(viewport()->size());
        m_pText->setText(text);
        m_pText->show();
        int h = m_pText->contentsHeight() + 32;
        m_pText->setFixedSize(m_pText->width() - 10, h);
        m_pText->move(0, m_iHeight);
        m_iHeight += m_pText->height() + m_iSpace;
        extendDoc(m_iHeight);
    } else {
        m_pText->setFixedSize(viewport()->width(), viewport()->height());
        m_pText->setText(text);
        m_pText->show();
        m_iHeight = m_pText->contentsHeight() + m_iSpace;
        extendDoc(m_iHeight);
    }
}

void MSTextView::resizeEvent(QResizeEvent *)
{
    if (m_pBox)
        m_pBox->setFixedSize(contentsWidth(), contentsHeight());
}

void MSTextView::appendText(QString text)
{
    if (!m_pText)
        return;
    m_pText->setText(m_pText->text() + text);
    if (!m_bMult) {
        m_pText->show();
        int h = m_pText->contentsHeight();
        m_pText->setFixedSize(m_pText->width() - 16, h + m_pText->font().pointSize() * 2);
        m_pText->move(0, 0);
        m_iHeight = h + m_iSpace;
        extendDoc(m_iHeight);
    }
}

void MSTextView::setContentSize(int w, int h)
{
    resizeContents(w, h);
    if (m_pBox)
        m_pBox->setFixedSize(w, h);
}

void MSTextView::extendDoc(int h)
{
    if (!m_pBox)
        return;
    int height = h;
    if (h <= viewport()->height())
        height = viewport()->height();
    m_pBox->setFixedSize(viewport()->width(), height);
    resizeContents(viewport()->width(), h);
}

QPixmap MSTextView::createTitlePixmap(QString text)
{
    QPixmap pm = getLocalImg("multlbl_bg");
    QPainter p;
    p.begin(&pm);
    p.setPen(QPen(white, 2));
    p.drawText(8, 20, getsectionStr(text, pm.width() - 8));
    p.end();
    return pm;
}
