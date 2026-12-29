#ifndef NSSDATETABWIDGET_H
#define NSSDATETABWIDGET_H

#include <qframe.h>
#include <qlabel.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>

class QHBoxLayout;
class QWidgetStack;

// The tab of a day
class NSSDateButton : public QLabel
{
    Q_OBJECT
public:
    NSSDateButton( QWidget *parent = 0, const char *name = 0 );
    ~NSSDateButton();

    void setText( QString text );
    QString tabText() const { return m_text; }
    void setSelected( bool on );
    void setType( int type ) { m_type = type; }
    bool isSelected() const { return m_bSelected; }

signals:
    void clicked();

protected:
    virtual void drawContents( QPainter *p );
    virtual void mousePressEvent( QMouseEvent *e );

private:
    QPixmap m_normal;
    QPixmap m_selected;
    bool    m_bSelected;
    QString m_text;
    int     m_length;       // in half letters
    int     m_type;         // 0: learned, 1: exam, 2: today
};

// The row of tabs
class NSSDateTabBar : public QFrame
{
    Q_OBJECT
public:
    NSSDateTabBar( QWidget *parent = 0, const char *name = 0 );
    ~NSSDateTabBar();

    NSSDateButton *addTab( const QString &text, int type );
    NSSDateButton *insertTab( const QString &text, int index, int type );
    void removeTab( NSSDateButton *button );
    void updateLayout();
    QList<NSSDateButton> buttons() const { return m_buttons; }

private:
    QList<NSSDateButton> m_buttons;
    QHBoxLayout         *m_pLayout;
};

// Pages with a tab for each day
class NSSDateTabWidget : public QFrame
{
    Q_OBJECT
public:
    NSSDateTabWidget( QWidget *parent = 0, const char *name = 0 );
    ~NSSDateTabWidget();

    void addTab( QWidget *page, const QString &text, int type );
    void changeTab( QWidget *page, const QString &text, int type );
    void removePage( QWidget *page );
    void showPage( QWidget *page );
    void setTabWidgetWidth( int w, int h );
    void updateLayout();
    // RE: not called, names free
    void insertTab( QWidget *page, const QString &text, int index, int type );
    void setCurrentPage( int index );
    QWidget *currentPage();
    int currentPageIndex();

signals:
    void currentChanged( QWidget * );
    void selected( const QString & );

private slots:
    void showTab();

private:
    QWidgetStack        *m_pStack;
    QList<NSSDateButton> m_buttons;
    QList<QWidget>       m_pages;
    NSSDateTabBar       *m_pTabBar;
};

#endif
