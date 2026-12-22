/*
 * libtouch-handpanal.so (NP1501): the plugin interface (hwinput.h has the input
 * method itself).
 */
#ifndef HWINPUTIMPL_H
#define HWINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class HWinput;
class QPixmap;

class hwInputImpl : public InputMethodInterface
{
public:
    hwInputImpl();
    virtual ~hwInputImpl();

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
    HWinput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
