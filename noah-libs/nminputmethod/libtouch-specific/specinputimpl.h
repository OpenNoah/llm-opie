/*
 * libtouch-specific.so (NP1501): the plugin interface (specinput.h has the input
 * method itself).
 */
#ifndef SPECINPUTIMPL_H
#define SPECINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class specInput;
class QPixmap;

class specInputImpl : public InputMethodInterface
{
public:
    specInputImpl();
    virtual ~specInputImpl();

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
    specInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
