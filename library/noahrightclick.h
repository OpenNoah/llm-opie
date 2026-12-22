/* noahrightclick.h - a right click as the device's long press, for
 * host-native builds (-DNOAH_HOST_RIGHT_CLICK); see noahrightclick.cpp. */
#ifndef NOAHRIGHTCLICK_H
#define NOAHRIGHTCLICK_H

#ifdef NOAH_HOST_RIGHT_CLICK
struct QWSMouseEvent;

/* From QPEApplication::qwsEventFilter: may rewrite @me's buttons; TRUE:
 * swallow it (replayed later). */
bool noahRightClick( QWSMouseEvent *me );
#endif

#endif
