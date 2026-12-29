/*
 * libengnum.so (NP1501): the plugin interface (enginput.h has the input
 * method itself).
 */
#ifndef ENGINPUTIMPL_H
#define ENGINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class engInput;
class QPixmap;

class engInputImpl : public InputMethodInterface
{
public:
    engInputImpl();
    virtual ~engInputImpl();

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
    engInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
