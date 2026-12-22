/*
 * libtouch-wubi.so (NP1501): the plugin interface (wubinput.h has the input
 * method itself).
 */
#ifndef WUBINPUTIMPL_H
#define WUBINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class wubInput;
class QPixmap;

class wubInputImpl : public InputMethodInterface
{
public:
    wubInputImpl();
    virtual ~wubInputImpl();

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
    wubInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
