// KPointAsk: search by the name of a knowledge point and how hard the questions are.

#ifndef KPOINTASK_H
#define KPOINTASK_H

#include "editbase.h"

class MyLineEdit;
class QComboBox;
class QLabel;

class KPointAsk : public EditBase
{
    Q_OBJECT
public:
    KPointAsk(QWidget *parent = 0, char *name = 0);
    ~KPointAsk();

    int HardNum();                  // 0: all

public slots:
    virtual void setFocus();

protected slots:
    virtual void delete_clk();

private slots:
    virtual void StartSearch();
    void clear();

protected:
    void paintEvent(QPaintEvent *e);

private:
    QLabel *m_wordLabel;
    MyLineEdit *m_word;
    QLabel *m_hardLabel;
    QComboBox *m_hard;
};

#endif
