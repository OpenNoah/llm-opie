/*
 * libtouch-bushou.so (NP1501): the plugin interface (businput.h has the input
 * method itself).
 */
#ifndef BUSINPUTIMPL_H
#define BUSINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class busInput;
class QPixmap;

class busInputImpl : public InputMethodInterface
{
public:
    busInputImpl();
    virtual ~busInputImpl();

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
    busInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
