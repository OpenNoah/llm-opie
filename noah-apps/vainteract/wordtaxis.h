/*
 * wordtaxis.h: wordTaxis, the exercise with words to put in order.
 */
#ifndef WORDTAXIS_H
#define WORDTAXIS_H

#include <qcolor.h>
#include <qpixmap.h>
#include <qstring.h>
#include "nmqwidget.h"

class QLabel;

#define WT_WORDS 30

class wordTaxis : public NMQWidget
{
    Q_OBJECT
public:
    wordTaxis(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~wordTaxis();

    /* The sentence; FALSE: empty. vendor: more than 30 words are written past the end */
    bool setString(QString &);
    void setResult(QString &);          /* what is shown at the end */

    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonTip(WindowDecorationInterface::Button);

protected:
    bool eventFilter(QObject *, QEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);
    void closeEvent(QCloseEvent *);

private:
    void submitAnswer();

    QString m_result;
    QString m_string;
    int m_count;
    QColor m_color;
    bool m_submitted;
    QPixmap m_frame;
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
    QPixmap m_vendorFrame;              /* m_frame has the window's size */
#endif
    QLabel *m_word[WT_WORDS];           /* those left; name(): the place in this table */
    QLabel *m_chosen[WT_WORDS];         /* those chosen, in order */
};

#endif
