/*
 * nmexplainwidget.cpp: NMExplainWidget. The text view follows the widget's
 * size and font; its textSelected signal is passed on.
 */
#include "nmexplainwidget.h"

NMExplainWidget::~NMExplainWidget()
{
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
}

void NMExplainWidget::setFont(const QFont &font)
{
    QWidget::setFont(font);
    m_view->setFont(font);
}

void NMExplainWidget::setText(const QString &text)
{
    m_view->setText(text);
}

void NMExplainWidget::resizeEvent(QResizeEvent *e)
{
    if (m_view)
        m_view->resize(e->size());
}

NMExplainWidget::NMExplainWidget(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_view = new NMQTextView(this);
    m_view->setTextFormat(RichText);
    m_view->setGeometry(0, 0, width(), height());
    m_view->setFrameStyle(QFrame::NoFrame);
    connect(m_view, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)));
}
