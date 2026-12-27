// YccLookParse: the explanation of a question.

#ifndef YCCLOOKPARSE_H
#define YCCLOOKPARSE_H

#include <qstring.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QVBoxLayout;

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
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

private:
    QVBoxLayout *m_layout;          // +212
    int m_unused;                   // +216
    NMQTextView *m_view;            // +220
};

#endif
