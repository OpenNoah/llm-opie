#ifndef NSSMAINWINDOW_H
#define NSSMAINWINDOW_H

#include <qlist.h>
#include "NSSOverlapButton.h"
#include "NSSQDialog.h"

// The books of the nine subjects on a shelf, the error book and the favourites.
class NSSMainWindow : public NSSQDialog
{
    Q_OBJECT
public:
    NSSMainWindow( QWidget *parent = 0, const char *name = 0 );
    ~NSSMainWindow();

    void setPassFile( const char *file );
    static void RefreshCount();

protected:
    virtual void customEvent( QCustomEvent *e );
    void refresh();
    virtual bool eventFilter( QObject *o, QEvent *e );

private slots:
    void clickedId( int id );
    void closewindow();

private:
    enum { BOOKCOUNT = 9 };

    void initUI();
    NSSOverlapButton *CreateBt( int id, const QRect &rect, const QPixmap &back, int right );
    QWidget *getPre( QWidget *widget );
    QWidget *getNext( QWidget *widget );

    NSSOverlapButton       *m_pBooks[BOOKCOUNT];
    QList<NSSOverlapButton> m_order;
};

#endif
