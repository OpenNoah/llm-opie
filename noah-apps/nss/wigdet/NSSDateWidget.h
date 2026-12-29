#ifndef NSSDATEWIDGET_H
#define NSSDATEWIDGET_H

#include <qlist.h>
#include <qscrollview.h>
#include <qstring.h>
#include <qwidget.h>

class NSSDateTabWidget;

// The days of a week, each with a tab and a scrolling view
class NSSDateWidget : public QWidget
{
    Q_OBJECT
public:
    NSSDateWidget( QWidget *parent = 0 );
    ~NSSDateWidget();

    void addScrollViewList( QString name, int type );
    void chageScrollViewList( int index, QString name, int type );
    void removeLearningList();
    void setshowPage( int index );
    QList<QScrollView> getScrollViewList();
    void setTabWidgetWidth( int w, int h );     // RE: not called, name free

signals:
    void showView( int );

public slots:
    void loadCurrItem( QWidget *page );

private:
    void initUI();

    NSSDateTabWidget  *m_pTabs;
    QWidget           *m_pCurrent;
    QList<QScrollView> m_views;
};

#endif
