#include "helpwidget.h"

#include <qtextview.h>

HelpWidget::HelpWidget(const QString &text)
{
    setFixedSize(320, 240);
    clearWFlags(WStyle_ContextHelp);
    view = new QTextView(this);
    view->setGeometry(0, 0, 320, 214);
    view->setHScrollBarMode(QScrollView::AlwaysOff);
    view->setFrameStyle(0);
    QFont font;
    font.setPointSize(16);
    view->setFont(font);
    view->setText(text);
}

HelpWidget::~HelpWidget()
{
}
