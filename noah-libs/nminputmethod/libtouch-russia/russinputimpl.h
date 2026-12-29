/*
 * libtouch-russia.so (NP1501): the plugin interface (russinput.h has the input
 * method itself).
 */
#ifndef RUSSINPUTIMPL_H
#define RUSSINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class russInput;
class QPixmap;

class russInputImpl : public InputMethodInterface
{
public:
    russInputImpl();
    virtual ~russInputImpl();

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
    russInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
