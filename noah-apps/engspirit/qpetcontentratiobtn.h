/*
 * qpetcontentratiobtn.h: a pair of up/down arrow buttons that page through
 * a list (vendor TU 0x61f010..0x61fd08; moc TU at 0x6b2ca0).
 */
#ifndef QPETCONTENTRATIOBTN_H
#define QPETCONTENTRATIOBTN_H

#include <qwidget.h>

class myButton;

/* size 176 */
class QPetContentRatioBtn : public QWidget
{
    Q_OBJECT
public:
    QPetContentRatioBtn(QWidget *parent, const char *name);
    ~QPetContentRatioBtn();
    int GetCurPos();
    int GetPageLen();
    /* enables the up arrow if cur_pos > 0, the down arrow if a further page
     * exists */
    void UpdateUI();
    void SetPageLen(int len);
    void SetLength(int len);
    void SetCurPos(int pos);
protected slots:
    void paintEvent(QPaintEvent *e);
    void DownArrowClicked();
    void UpArrowClicked();
signals:
    void Changed(int pos);
private:
    int length;                     /* +0x9c number of items */
    int cur_pos;                    /* +0xa0 first item shown */
    int page_len;                   /* +0xa4 items per page */
    myButton *up_btn;               /* +0xa8 */
    myButton *down_btn;             /* +0xac */
};

#endif
