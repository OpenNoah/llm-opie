/*
 * libtouch-japan.so (NP1501): the plugin interface (japaninput.h has the input
 * method itself).
 */
#ifndef JAPANINPUTIMPL_H
#define JAPANINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class japanInput;
class QPixmap;

class japanInputImpl : public InputMethodInterface
{
public:
    japanInputImpl();
    virtual ~japanInputImpl();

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
    japanInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
