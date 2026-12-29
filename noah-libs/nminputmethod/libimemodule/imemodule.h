/*
 * libimemodule.so.1 (NP1501): the input-method manager qpe loads.
 *
 * Launcher::createIMEGUI() dlopens plugins/nminputmethod/<qpe.conf [Appearance]
 * NMIME, default libimemodule.so> and calls its createIME(). The manager is an
 * invisible widget; 10 ms after construction it loads the input-method plugins of
 * plugins/nminputmethod whose file name contains "-mode" (libtouch-mode.so, the
 * input-mode frame, which loads the other input methods itself).
 */
#ifndef IMEMODULE_H
#define IMEMODULE_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qstringlist.h>
#include <qvaluelist.h>
#include <qpe/qlibrary.h>
#include <qpe/inputmethodinterface.h>

// The record per loaded plugin: the launcher's InputMethod (core/launcher/
// inputmethods.h), inline helpers included (unloadInputMode uses releaseInterface()).
struct InputMethod
{
#ifndef QT_NO_COMPONENT
    QLibrary *library;
#endif
    QWidget *widget;
    QString libName;
    bool newIM;                         // never set by the vendor's code
#ifndef __mips__
    InputMethod() : newIM( FALSE ) {}
#endif
    union {
	InputMethodInterface *interface;
	ExtInputMethodInterface *extInterface;
    };

    inline void releaseInterface() {
        newIM ? (void)extInterface->release() : (void)interface->release();
        library->unload();
        delete library; library = 0l;
    }
    inline QString name() const { return newIM ? extInterface->name() : interface->name(); }
    inline QPixmap *icon() const { return newIM ? extInterface->icon() : interface->icon(); }
    inline QUnknownInterface *iface() { return newIM ? (QUnknownInterface *)extInterface : (QUnknownInterface *)interface; }
    inline void resetState() { if ( !newIM ) interface->resetState(); }

    int operator <(const InputMethod& o) const;
    int operator >(const InputMethod& o) const;
    int operator <=(const InputMethod& o) const;
};

class imeInputModeManager : public QWidget
{
    Q_OBJECT
public:
    imeInputModeManager( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~imeInputModeManager();

    QStringList inputModeLibary();
    void unloadInputMode();

private slots:
    void loadInputMode( QString libName );
    void loadInputMode();

private:
    QValueList<InputMethod> inputModeList;
    InputMethod *curInputMode;
};

#endif
