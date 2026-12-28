#ifndef ANSWERPANEL_H
#define ANSWERPANEL_H

#include <qstring.h>
#include <qwidget.h>

// The buttons for the answer: A to D, or right and wrong
class AnswerPanel : public QWidget
{
    Q_OBJECT
public:
    enum { Single = 6, Multi = 12, Judge = 36 };
    AnswerPanel(int type, QString answer, QWidget *parent = 0, const char *name = 0);
    ~AnswerPanel();
    void setBackgroundPixmap(const QPixmap &);

signals:
    void multiselected(QString);
    void answer(QString);

public:
    QString m_answer;

private slots:
    void choiceclicked();

private:
    int m_type;
};

#endif
