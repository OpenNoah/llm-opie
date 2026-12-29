#ifndef NSSZHIHONGITEM_H
#define NSSZHIHONGITEM_H

#include <qpoint.h>
#include <qrect.h>
#include <qstring.h>
#include <qwidget.h>

class NSSEXOutline;
class NSSZhihongCtrl;

// RE: not used. A page below a head line that shows and hides it.
class NSSZhihongItem : public QWidget
{
    Q_OBJECT
public:
    NSSZhihongItem( QWidget *parent, const char *name = 0, WFlags f = 0 );
    ~NSSZhihongItem();

    void setTitle( const QString &title );
    void setText( const QString &text );
    void setOpen( bool on );
    void setStates( int states );

signals:
    void textSelected( const QString &, const QRect &, const QPoint & );

protected:
    virtual void resizeEvent( QResizeEvent *e );

private slots:
    void DowithSelected( const QString &text, const QRect &rect, const QPoint &pos );

private:
    void initUI();

    NSSEXOutline   *m_pOutline;
    NSSZhihongCtrl *m_pCtrl;
};

#endif
