/*
 * libtouch-pinyin.so (NP1501): the plugin interface (pinyinput.h has the input
 * method itself).
 */
#ifndef PINYINPUTIMPL_H
#define PINYINPUTIMPL_H

#include <qpe/inputmethodinterface.h>

class pinyInput;
class QPixmap;

class pinyInputImpl : public InputMethodInterface
{
public:
    pinyInputImpl();
    virtual ~pinyInputImpl();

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
    pinyInput *input;
    QPixmap *icn;               // never set: the plugin has no icon
    ulong ref;                  // never used
};

#endif
