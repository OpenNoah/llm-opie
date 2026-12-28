/*
 * fillblank.h: fillBlank, the exercise with a word left out of a sentence.
 */
#ifndef FILLBLANK_H
#define FILLBLANK_H

#include <qrect.h>
#include <qstring.h>
#include "nmqwidget.h"

class QLineEdit;

class fillBlank : public NMQWidget
{
    Q_OBJECT
public:
    fillBlank(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~fillBlank();

    bool setString(QString &);          /* the sentence; FALSE: empty */
    void setResult(QString &);          /* what is shown at the end */

    QImage GetButtonImage(WindowDecorationInterface::Button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button);
    QString GetButtonTip(WindowDecorationInterface::Button);

private slots:
    void submitAnswer();

protected:
    void keyReleaseEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);
    void closeEvent(QCloseEvent *);

private:
    bool m_submitted;
    QString m_string;
    QString m_answer;
    QString m_result;
    QLineEdit *m_edit;
    QRect m_rect;               /* of the sentence */
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
    void placeEdit(int start);  /* start: of the answer in m_string */
#endif
};

#endif
