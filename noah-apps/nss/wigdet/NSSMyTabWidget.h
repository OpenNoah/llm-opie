#ifndef NSSMYTABWIDGET_H
#define NSSMYTABWIDGET_H

#include <qframe.h>
#include <qlabel.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>

class QHBoxLayout;
class QWidgetStack;

// A tab
class NSSMyButton : public QLabel
{
    Q_OBJECT
public:
    NSSMyButton( QWidget *parent = 0, const char *name = 0 );
    ~NSSMyButton();

    void setText( QString text );
    QString tabText() const { return m_text; }
    void setSelected( bool on );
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
};

// The row of tabs
class NSSMyTabBar : public QFrame
{
    Q_OBJECT
public:
    NSSMyTabBar( QWidget *parent = 0, const char *name = 0 );
    ~NSSMyTabBar();

    NSSMyButton *addTab( const QString &text );
    NSSMyButton *insertTab( const QString &text, int index );
    void removeTab( NSSMyButton *button );
    void updateLayout();
    QList<NSSMyButton> buttons() const { return m_buttons; }

private:
    QList<NSSMyButton> m_buttons;
    QHBoxLayout       *m_pLayout;
};

// Pages with tabs of pictures
class NSSMyTabWidget : public QFrame
{
    Q_OBJECT
public:
    NSSMyTabWidget( QWidget *parent = 0, const char *name = 0 );
    ~NSSMyTabWidget();

    void addTab( QWidget *page, const QString &text );
    void removePage( QWidget *page );
    void showPage( QWidget *page );
    void setCurrentPage( int index );
    void setTabWidgetWidth( int, int );
    void updateLayout();
    // RE: not called, names free
    void insertTab( QWidget *page, const QString &text, int index );
    void setTabLabel( QWidget *page, const QString &text );
    QWidget *currentPage();
    int currentPageIndex();

signals:
    void currentChanged( QWidget * );
    void selected( const QString & );

private slots:
    void showTab();

private:
    QWidgetStack      *m_pStack;
    QList<NSSMyButton> m_buttons;
    QList<QWidget>     m_pages;
    NSSMyTabBar       *m_pTabBar;
};

#endif
