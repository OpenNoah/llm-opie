/*
 * nminputwidget.h: the dictionary input line (caption plus NMLineEdit on a
 * background picture), 164 bytes.
 */
#ifndef NMINPUTWIDGET_H
#define NMINPUTWIDGET_H

#include <qwidget.h>

class QPainter;
class NMLineEdit;
struct NMInputWidgetPrivate;

class NMInputWidget : public QWidget
{
    Q_OBJECT
public:
    NMInputWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMInputWidget();
    void setText(const QString &text);
    void setMaxLength(int len);
    void setLabelText(const QString &text);
    unsigned short getCursorPosition();
    unsigned short getCurrentInputMethod();
    void setDefInputMethods(unsigned short methods, unsigned short current);
    QString text();
    void clear();

public slots:
    void setCommonText();
    void resetCommonText();

signals:
    void textChanged(const QString &);
    void pressFunKey(int);

protected:
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    NMLineEdit *m_edit;                 /* +0x9c */
    NMInputWidgetPrivate *d;            /* +0xa0 */
    static QString commonText;          /* text shared by all input widgets */
};

#endif
