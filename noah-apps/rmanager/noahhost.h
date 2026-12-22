/* noahhost.h - host-native builds (noah-qws, NOAH_HOST_ROOTFS): the popup
 * for what they do not do: installing packages (ipkg, install.sh; both
 * work on the device's own system), programs without a native build. */
#ifndef RMANAGER_NOAHHOST_H
#define RMANAGER_NOAHHOST_H

#ifdef NOAH_HOST_ROOTFS
#include <qmessagebox.h>
#include "gbkstring.h"

inline void noahNotSupported( QWidget * parent )
{
    QMessageBox::warning( parent,
        gbkString( "\xcc\xe1\xca\xbe\xd0\xc5\xcf\xa2" ),   // 提示信息
        gbkString( "\xc4\xbf\xc7\xb0\xd4\xdd\xb2\xbb\xd6\xa7\xb3\xd6\xb4\xcb\xb9\xa6\xc4\xdc\x21" ), // 目前暂不支持此功能!
        gbkString( "\xc8\xb7\xb6\xa8" ) );                 // 确定
}
#endif

#endif
