#ifndef DSYEARVIEW_H
#define DSYEARVIEW_H

#include <qspinbox.h>
#include <qdatetime.h>
#include "dstypes.h"

// The year: a spin box that keeps the whole date.
class DSYearView : public QSpinBox
{
    Q_OBJECT
public:
    DSYearView( QWidget *parent = 0, const char *name = 0 );
    DSYearView( const QDate &date, QWidget *parent = 0, const char *name = 0 );
    ~DSYearView();
    QDate getDate() const;
public slots:
    void decYear();
    void incYear();
    void setDate( const QDate & );
signals:
    void dateChanged( const QDate & );
    void focusIn();
protected:
    void valueChange();
    void focusInEvent( QFocusEvent * );
private:
    void initWidgets();
    QDate addYears( const QDate &date, INT32 years );

    QDate m_date;
};

#endif
