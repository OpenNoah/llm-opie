#include "msmainwindow.h"
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include <iostream>

#ifdef NOAH_HOST_PORT
extern bool noahReturnIsEnter;          // libqpe: Return is the device's OK key
#endif

#ifdef NOAH_HOST_RESIZE
#include <qpe/noahstage.h>

// Every page has the size of the device's screen: they share one window of
// any size and scale with it.  Its small dialogs lie over the page.
class PageScaler : public QObject
{
public:
    PageScaler(QObject *parent) : QObject(parent) {}

protected:
    bool eventFilter(QObject *o, QEvent *e)
    {
        if (e->type() == QEvent::Show && o->isWidgetType()) {
            QWidget *w = (QWidget *)o;
            if (w->isTopLevel() && !w->isPopup() && w->inherits("NMQDialog") && w->maximumWidth() >= 320)
                NOAH_VIEW_SCALED(w)
        }
        return false;
    }
};
#endif

int main(int argc, char **argv)
{
    QPEApplication a(argc, argv);
#ifdef NOAH_HOST_RESIZE
    NOAH_STAGE(320, 240)
    a.installEventFilter(new PageScaler(&a));
#endif
#ifdef NOAH_HOST_PORT
    noahReturnIsEnter = true;
#endif
    a.setDefaultCodec(QTextCodec::codecForName("GBK"));
    MSMainWindow w(0, "MSMainWindow");
    a.setMainWidget(&w);
    w.hide();
    if (argc > 1)
#ifdef NOAH_HOST_PORT           // the launcher's encoding; as Latin-1 no Chinese name is found
        w.m_strFile = QString::fromLocal8Bit(argv[1]);
#else
        w.m_strFile = QString(argv[1]);
#endif
    return a.exec();
}
