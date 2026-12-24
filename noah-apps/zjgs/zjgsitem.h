/*
 * zjgsitem.h: ZJGSItem, a word that moves between the two boxes.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's; member names are ours.
 */
#ifndef ZJGSITEM_H
#define ZJGSITEM_H

#include <qlabel.h>

class ZJGSItem : public QLabel
{
    Q_OBJECT
public:
    ZJGSItem(QString text, QWidget *parent, QWidget *other);
    ~ZJGSItem();

    void setSelected(const bool &on);
    bool getSelected() const;
    void setOrderIndex(const int &index);   /* the place among the shuffled words */
    int getOrderIndex() const;
    void setPosIndex(const int &index);     /* the place in the sentence */
    int getPosIndex() const;
    void setDataString(const QString &text);
    QString getDataString() const;

signals:
    void my_mouseClick(ZJGSItem *);
    void my_mouseReleaseEvent();

protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);

private:
    void drawFocusBackground();

    bool m_flag;                            /* +228 never read (vendor) */
    bool m_selected;                        /* +229 */
    QString m_data;                         /* +232 */
    QWidget *m_box;                         /* +236 never read (vendor) */
    QWidget *m_other;                       /* +240 never read (vendor) */
    int m_orderIndex;                       /* +244 */
    int m_posIndex;                         /* +248 */
    unsigned int m_clicks;                  /* +252 */
};

#endif
