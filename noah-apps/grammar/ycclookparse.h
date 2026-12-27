// YccLookParse: a question with its explanation.

#ifndef YCCLOOKPARSE_H
#define YCCLOOKPARSE_H

#include <qstring.h>
#include <nmqdialog.h>

class QVBoxLayout;
class QTextView;

class YccLookParse : public NMQDialog
{
    Q_OBJECT
public:
    YccLookParse(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccLookParse();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void changeFontSize();
    int gerReturn();                // 1: on to the next question

private:
    QVBoxLayout *m_layout;          // +212
    QTextView *m_view;              // +216
    int m_return;                   // +220
};

#endif
