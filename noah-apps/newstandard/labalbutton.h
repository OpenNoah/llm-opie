/*
 * labalbutton.h: NKBLabalButton ("Labal": vendor), an answer in the test
 * window of newstandard (新课标): a picture button and a text.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0xac); names are ours.
 */
#ifndef LABALBUTTON_H
#define LABALBUTTON_H

#include <qwidget.h>
#include <qpixmap.h>

class QTextView;
class NKBButton;

class NKBLabalButton : public QWidget
{
    Q_OBJECT
public:
    NKBLabalButton(QString label, const QPixmap &normal, const QPixmap &down, const QPixmap &disable,
                   QString caption, QWidget *parent = 0, const char *name = 0);
    /* Never called: the picture paths. The vendor binary does not export the
       name (the types are from the code). */
    NKBLabalButton(QString label, const QString &normal, const QString &down, const QString &disable,
                   QString caption, QWidget *parent = 0, const char *name = 0);
    ~NKBLabalButton();

    /* Never called; the vendor binary does not export its name (ours). */
    int getButtonWidth();
    int getButtonHeight();
    void setLabelCaption(QString text);
    void setButtonCaption(QString text);
    void doChangeHeight();

protected:
    void paintEvent(QPaintEvent *e);

signals:
    void buttonClick_signals();

private:
    NKBButton *m_pButton;           /* +0x9c */
    QTextView *m_pLabel;            /* +0xa0 */
    QString m_caption;              /* +0xa4 the button's caption */
    QString m_text;                 /* +0xa8 the text (GBK in Latin-1 characters) */
};

#endif
