#ifndef MSTEXTVIEW_H
#define MSTEXTVIEW_H

#include <qscrollview.h>
#include <qpixmap.h>
#include <qstring.h>

class MyQTextView;
class QResizeEvent;
class QWidget;

class MSTextView : public QScrollView
{
    Q_OBJECT
public:
    MSTextView(QWidget *parent = 0, const char *name = 0);
    ~MSTextView();
    void extendDoc(int);
    QPoint getEnd() { return QPoint(0, m_iHeight); }
    virtual void resizeEvent(QResizeEvent *);
    void initUI();
    void fullParent(bool);
    QPixmap createTitlePixmap(QString);
    void insertBtn(QString, QString);
    void insertText(QString);
    void insertTitle(QString);
    QString getText();
    void setContentSize(int, int);
    void appendText(QString);
    void setText(QString);

public slots:
    void onHeightIncrease(int);

public:
    QWidget *m_pBox;
    MyQTextView *m_pText;
    int m_iHeight;
    int m_iSpace;
    bool m_bMult;
};

#endif
