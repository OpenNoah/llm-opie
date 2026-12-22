/*
 * libtouch-korea.so (NP1501): the plugin interface (korinput.h has the input
 * method itself).
 */
#ifndef KORINPUTIMPL_H
#define KORINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class korInput;
class QPixmap;

class korInputImpl : public InputMethodInterface
{
public:
    korInputImpl();
    virtual ~korInputImpl();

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
    korInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
