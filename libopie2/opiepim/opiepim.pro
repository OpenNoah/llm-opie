TEMPLATE    = lib
CONFIG      += qt warn_on 
DESTDIR     = $(OPIEDIR)/lib

INTERFACES  =
TARGET      = opiepim2
VERSION     = 1.8.6
INCLUDEPATH += $(OPIEDIR)/include
DEPENDPATH  += $(OPIEDIR)/include
LIBS        += -lopiecore2

include( $(OPIEDIR)/gen.pro )
include( core/core.pro )
include( backend/backends.pro )
include( ui/ui.pro )
include( private/private.pro )

PRECOMPILED_HEADER = stable_pch.h

!contains( platform, x11 ) {
  include( $(OPIEDIR)/include.pro )
}

contains( platform, x11 ) {
  LIBS        = -L$(OPIEDIR)/lib -Wl,-rpath,$(OPIEDIR)/lib 
}

# np1501 vendor: declarations in qwidget.h that stand in for ones the vendor's
# header has and ours does not. They change no class, vtable or export, only the
# numbers gcc 4.1 gives to declarations, and with them the registers it chooses:
# nearer to the vendor's code. Only for building this library: users of it and
# libqpe must not set it (libqpe gets worse).
DEFINES     += QT_NO_QWS_SNAP
