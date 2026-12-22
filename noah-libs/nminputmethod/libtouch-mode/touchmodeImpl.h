/*
 * libtouch-mode.so (NP1501): the plugin interface (touchmode.h has the mode bar itself).
 */
#ifndef TOUCHMODEIMPL_H
#define TOUCHMODEIMPL_H

#include <qobject.h>
#include <qpe/inputmethodinterface.h>

class touchModeFrame;
class QPixmap;

class touchModeImpl : public QObject, public InputMethodInterface
{
public:
    touchModeImpl();
    virtual ~touchModeImpl();

#ifndef QT_NO_COMPONENT
    QRESULT queryInterface( const QUuid&, QUnknownInterface** );
    Q_REFCOUNT
#endif

    virtual QWidget *inputMethod( QWidget *parent, Qt::WFlags f );
    virtual void resetState();
    virtual QPixmap *icon();
    virtual QString name();
    virtual QString caption();
    virtual unsigned short id();
    virtual void onKeyPress( QObject *receiver, const char *slot );

private:
    touchModeFrame *frame;
    QPixmap *icn;               // never set: the plugin has no icon
};

#endif
