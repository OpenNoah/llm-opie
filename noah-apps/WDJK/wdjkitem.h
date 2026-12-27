// A word of the sorting exercise.

#ifndef WDJKITEM_H
#define WDJKITEM_H

#include <qlabel.h>

class WDJKItem : public QLabel
{
    Q_OBJECT
public:
    WDJKItem(QString text, QWidget *parent, QWidget *other);
    ~WDJKItem();

    void setSelected(const bool &on);
    bool getSelected() const;
    void setOrderIndex(const int &index);   // the place among the shuffled words
    int getOrderIndex() const;
    void setPosIndex(const int &index);   // the place in the sentence
    int getPosIndex() const;
    void setDataString(const QString &text);
    QString getDataString() const;

signals:
    void my_mouseClick(WDJKItem *);
    void my_mouseReleaseEvent();

protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);

private:
    void drawFocusBackground();

    bool m_flag; // never read (vendor)
    bool m_selected;
    QString m_data;
    QWidget *m_box; // never read (vendor)
    QWidget *m_other; // never read (vendor)
    int m_orderIndex;
    int m_posIndex;
    unsigned int m_clicks;
};

#endif
