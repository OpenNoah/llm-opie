#ifndef NSSTAGSWIDGET_H
#define NSSTAGSWIDGET_H

#include <qlist.h>
#include <qscrollview.h>
#include <qstring.h>
#include <qwidget.h>

class NSSMyTabWidget;

// The pages of a unit, each with a tab and a scrolling view
class NSSTagsWidget : public QWidget
{
    Q_OBJECT
public:
    NSSTagsWidget( QWidget *parent = 0 );
    ~NSSTagsWidget();

    void addScrollViewList( QString name );
    QList<QScrollView> getScrollViewList();
    // RE: not called, names free
    void setTabWidgetWidth( int w, int h );
    void removeAllPages();

signals:
    void showView( int );

public slots:
    void loadCurrItem( QWidget *page );

private:
    void initUI();

    NSSMyTabWidget    *m_pTabs;
    int                m_reserved;
    QList<QScrollView> m_views;
    QList<QWidget>     m_pages;
};

#endif
