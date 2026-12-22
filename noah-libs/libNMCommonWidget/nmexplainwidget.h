/*
 * nmexplainwidget.h: a widget filled by an NMQTextView (libNMGui) showing
 * rich text, 160 bytes.
 */
#ifndef NMEXPLAINWIDGET_H
#define NMEXPLAINWIDGET_H

#include <qwidget.h>
#include <nmqtextview.h>

class NMExplainWidget : public QWidget
{
    Q_OBJECT
public:
    NMExplainWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMExplainWidget();
    void setText(const QString &text);
    void setFont(const QFont &font);

signals:
    void textSelected(const QString &, const QRect &, const QPoint &,
                      NMQTextView::TextSelectionMethod);

protected:
    void resizeEvent(QResizeEvent *e);

private:
    NMQTextView *m_view;                /* +0x9c */
};

#endif
