#ifndef DSMONTHVIEW_H
#define DSMONTHVIEW_H

#include "dsdefs.h"
#include <qtable.h>
#include <qdatetime.h>

// The twelve months, 4 rows of 3.
class DSMonthView : public QTable
{
    Q_OBJECT
public:
    DSMonthView( QWidget *parent = 0, const char *name = 0 );
    DSMonthView( const QDate &date, QWidget *parent = 0, const char *name = 0 );
    ~DSMonthView();
    QDate getDate() const;
public slots:
    void decMonth();
    void incMonth();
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
    void paintCell( QPainter *, int row, int col, const QRect &cr, bool selected );
private:
    void initWidgets();
    void setGridReadOnly();
    void updateAllCell();
    void procFocusInEvent();
    void procFocusOutEvent();
    void changeSelection( INT32 row, INT32 col );
    QDate addMonths( const QDate &date, INT32 months );

    QDate m_date;
    INT32 m_row;                // the cell of the date
    INT32 m_col;
};

#endif
