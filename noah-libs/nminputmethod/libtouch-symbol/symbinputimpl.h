/*
 * libtouch-symbol.so (NP1501): the plugin interface (symbinput.h has the input
 * method itself).
 */
#ifndef SYMBINPUTIMPL_H
#define SYMBINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class symbInput;
class QPixmap;

class symbInputImpl : public InputMethodInterface
{
public:
    symbInputImpl();
    virtual ~symbInputImpl();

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
    symbInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
