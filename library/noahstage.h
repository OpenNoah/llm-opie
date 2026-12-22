/* noahstage.h - apps that are a sequence of pictures of the device's
 * screen (engspirit), in host-native builds (noah-qws; compiled with
 * -DNOAH_HOST_RESIZE).
 *
 * In noah-qws's rootless mode such an app's windows share one host window
 * of any size, the stage (the host libqte's qwsrootless_qws.h, whose
 * declarations these are): its pages keep the original size, in its
 * middle.  Windows marked NOAH_VIEW_ACTUAL may show more of a content
 * larger than the screen, those marked NOAH_VIEW_SCALED (videos) are
 * scaled to fit, and those marked NOAH_VIEW_BELOW (dialogs over a picture
 * of the window below) are shown as that window.
 *
 * In the device build the macros are what the vendor code had. */
#ifndef NOAHSTAGE_H
#define NOAHSTAGE_H

#ifdef NOAH_HOST_RESIZE
#include <qwidget.h>

enum NoahView { NoahViewScaled, NoahViewActual, NoahViewBelow };
void noah_qws_set_stage( const QSize &max );
void noah_qws_set_view( QWidget *tlw, NoahView view, const QSize &content = QSize() );
void noah_qws_set_title( QWidget *tlw, const QRect &area );

/* Statements (with their semicolon). */
#define NOAH_STAGE(w, h) noah_qws_set_stage( QSize( w, h ) );
#define NOAH_VIEW_ACTUAL(widget, size) noah_qws_set_view( widget, NoahViewActual, size );
#define NOAH_VIEW_SCALED(widget) noah_qws_set_view( widget, NoahViewScaled );
#define NOAH_VIEW_BELOW(widget) noah_qws_set_view( widget, NoahViewBelow );
/* Where the screen's top-left is in a window (0, 0 on the device). */
#define NOAH_SCREEN_X(widget) ( -(widget)->mapToGlobal( QPoint( 0, 0 ) ).x() )
#define NOAH_SCREEN_Y(widget) ( -(widget)->mapToGlobal( QPoint( 0, 0 ) ).y() )
/* Window flags of a dialog marked NOAH_VIEW_BELOW that has none: without
 * the title bar, which is off the device's screen but not off the stage. */
#define NOAH_BELOW_FLAGS WStyle_Customize
#else
#define NOAH_STAGE(w, h)
#define NOAH_VIEW_ACTUAL(widget, size)
#define NOAH_VIEW_SCALED(widget)
#define NOAH_VIEW_BELOW(widget)
#define NOAH_SCREEN_X(widget) 0
#define NOAH_SCREEN_Y(widget) 0
#define NOAH_BELOW_FLAGS 0
#endif

#endif
