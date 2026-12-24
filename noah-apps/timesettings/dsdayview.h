#ifndef DSDAYVIEW_H
#define DSDAYVIEW_H

#include "dsdefs.h"
#include <qtable.h>
#include <qdatetime.h>

// From libDateSetup, an older version. The days of the month, 6 weeks from Sunday to Saturday.
class DSDayView : public QTable
{
    Q_OBJECT
public:
    DSDayView( const QDate &date, QWidget *parent = 0, const char *name = 0 );
    DSDayView( QWidget *parent = 0, const char *name = 0 );
    ~DSDayView();
    QDate getDate() const;
public slots:
    void decDay();
    void incDay();
    void setDate( const QDate & );
private slots:
    void procMousePressed( int, int, int, const QPoint & );
signals:
    void dateChanged( const QDate & );
    void focusIn();
    void someKeyPressed( INT32 );
protected:
    bool event( QEvent * );
    void resizeEvent( QResizeEvent * );
    void keyPressEvent( QKeyEvent * );
    void paintFocus( QPainter *, const QRect & );
    void paintCell( QPainter *, int row, int col, const QRect &cr, bool selected );
private:
    void initWidgets();
    void setGridReadOnly();
    void updateAllCell();
    void procFocusInEvent();
    void procFocusOutEvent();
    void changeSelection( INT32 row, INT32 col );
    INT32 getFirstWeek();
    INT32 gridToDay( INT32 row, INT32 col );

    QDate m_date;
    INT32 m_row;                // the cell of the date
    INT32 m_col;
};

#endif
