// The help window of four games of the np1501 (sanbeng, tantiaoqiu, taikong, qipai). By the vendor, not in Opie.
#ifndef HELPWIDGET_H
#define HELPWIDGET_H

#include "nmqdialog.h"

class QTextView;

class HelpWidget : public NMQDialog
{
    Q_OBJECT
public:
    HelpWidget(const QString &text);
    ~HelpWidget();

private:
    QTextView *view;
};

#endif
