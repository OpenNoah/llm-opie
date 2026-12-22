/*
 * libtouch-bihua.so (NP1501): the plugin interface (bihinput.h has the input
 * method itself).
 */
#ifndef BIHINPUTIMPL_H
#define BIHINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class bihInput;
class QPixmap;

class bihInputImpl : public InputMethodInterface
{
public:
    bihInputImpl();
    virtual ~bihInputImpl();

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
    bihInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
