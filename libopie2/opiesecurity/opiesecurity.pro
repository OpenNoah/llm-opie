TEMPLATE    = lib
CONFIG      += qt warn_on
DESTDIR     = $(OPIEDIR)/lib
HEADERS     = multiauthcommon.h \
              multiauthmainwindow.h \
              multiauthconfigwidget.h \
              multiauthplugininterface.h \
	      multiauthpassword.h
SOURCES     = multiauthcommon.cpp \
              multiauthmainwindow.cpp \
              multiauthpassword.cpp
TARGET      = opiesecurity2
VERSION     = 0.0.2
INCLUDEPATH += $(OPIEDIR)/include
DEPENDPATH  += $(OPIEDIR)/include
LIBS        += -lopiepim2

include( $(OPIEDIR)/include.pro )

# np1501 vendor: declarations in qwidget.h that stand in for ones the vendor's
# header has and ours does not. They change no class, vtable or export, only the
# numbers gcc 4.1 gives to declarations, and with them the registers it chooses:
# nearer to the vendor's code. Only for building this library: users of it and
# libqpe must not set it (libqpe gets worse).
DEFINES     += QT_NO_QWS_SNAP
