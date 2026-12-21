TEMPLATE	= app

# np1000 vendor link order (2026-12-21, from the vendor .text and .ctors
# order): after serverapp come chargewidget, screensaver, nmqshutdown,
# nmqusbmsgbox, batterymeter, batterystatus, mediumwidget, mediadlg (both
# for the sources and for the moc objects). nmqpoweroff.cpp is not a unit of
# its own: the vendor compiles it inside serverapp.cpp (see there), and
# serverapp.cpp includes moc_nmqpoweroff.cpp, which qmake then leaves out of
# the link.

CONFIG		+= qt warn_on 

DESTDIR		= $$(OPIEDIR)/bin

HEADERS		+= server.h \
	    qrr.h \
		  serverinterface.h \
		  documentlist.h \
		  appicons.h \
                  runningappbar.h \
		  applauncher.h \
		  stabmon.h \
		  shutdownimpl.h \
		  launcher.h \
		  $$(OPIEDIR)/core/apps/calibrate/calibrate.h \
		  qcopbridge.h \
		  irserver.h \
		  firstuse.h \
		  syncdialog.h \
		  serverapp.h \
		  chargewidget.h \
		  screensaver.h \
		  nmqshutdown.h \
		  nmqusbmsgbox.h \
		  directmovie.h \
		  splashscreen.h \
		  nmqpoweroff.h \
		  batterymeter.h \
		  batterystatus.h \
        $$(OPIEDIR)/noncore/settings/mediummount/mediumwidget.h \
                  mediadlg.h

SOURCES		+= server.cpp \
      qrr.cpp \
		  serverinterface.cpp \
		  documentlist.cpp \
		  appicons.cpp \
                  runningappbar.cpp \
		  applauncher.cpp \
		  stabmon.cpp \
		  shutdownimpl.cpp \
		  launcher.cpp \
		  $$(OPIEDIR)/core/apps/calibrate/calibrate.cpp \
   		  irserver.cpp \
		  qcopbridge.cpp \
		  main.cpp \
		  firstuse.cpp \
		  syncdialog.cpp \
		  serverapp.cpp \
		  chargewidget.cpp \
		  screensaver.cpp \
		  nmqshutdown.cpp \
		  nmqusbmsgbox.cpp \
		  batterymeter.cpp \
		  batterystatus.cpp \
        $$(OPIEDIR)/noncore/settings/mediummount/mediumwidget.cc \
                  mediadlg.cpp


INCLUDEPATH += $(OPIEDIR)/core/apps/calibrate
DEPENDPATH	+= $(OPIEDIR)/core/apps/calibrate

INCLUDEPATH += $(OPIEDIR)/include $(OPIEDIR)/rsync
DEPENDPATH	+= $(OPIEDIR)/rsync

INCLUDEPATH += $(OPIEDIR)/noncore/settings/mediummount
DEPENDPATH  += $(OPIEDIR)/noncore/settings/mediummount

# np1000 vendor restructure (add45): the LIBS line matches the vendor qpe's
# DT_NEEDED order EXACTLY: libqpe, libopiecore2, libnmturnon, libpthread,
# libnmdesktopbase, libnm, librecorder, libfreetype, libmadplayer (+ the
# mkspec/toolchain tail: qte, stdc++, m, gcc_s, c, dl). DROPPED vs the tree:
# -lopieui2 (OWait left wait.cpp, which leaves the build), -lopiesecurity2
# (MultiauthPassword left serverapp.cpp), -lqrsync (static, unused; the QRsync
# rdiff cases left server.cpp — and transferserver.cpp's crypt() reference is
# gone, so libcrypt drops out of DT_NEEDED like the vendor's). ADDED:
# -lnmdesktopbase -lrecorder — the vendor links them (DT_NEEDED) though it
# references no symbols from them (old-ld: every -l shared lib on the line
# gets a DT_NEEDED entry).
LIBS        += -lqpe -lopiecore2 -lnmturnon -lpthread -lnmdesktopbase -lnm -lrecorder -lfreetype -lmadplayer
TARGET       = qpe

## not ready for use yet
# DEFINES += QPE_HAVE_DIRECT_ACCESS

contains( $(CONFIG_TARGET_MACOSX), y ) {
  LIBS += -lcrypt
}

include( $(OPIEDIR)/include.pro )
