/*
 * libtouch-gupinyin.so (NP1501): the plugin interface (ancientinput.h has the input
 * method itself).
 */
#ifndef ANCIENTINPUTIMPL_H
#define ANCIENTINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class ancientInput;
class QPixmap;

class ancientInputImpl : public InputMethodInterface
{
public:
    ancientInputImpl();
    virtual ~ancientInputImpl();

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
    ancientInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
