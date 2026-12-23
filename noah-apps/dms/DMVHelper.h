// DMVHelper: the help window, a text file of help/zh_CN/html/ shown as rich text.
#ifndef DMVHELPER_H
#define DMVHELPER_H

#include "nmqdialog.h"
#include <qstring.h>

class QTextView;

class DMVHelper : public NMQDialog
{
    Q_OBJECT
public:
    DMVHelper(QString fileName, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DMVHelper();

private:
    QTextView *m_textView;
};

#endif
