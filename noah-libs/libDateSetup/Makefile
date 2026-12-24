# libDateSetup.so: the date dialog. np1501/notes/60-system-programs.md
# QT_CLEAN_NAMESPACE: the INT32 of dstypes.h is long, that of Qt is int.
APP       = libDateSetup.so
SHARED    = 1
GROUPS    = dsdatejudge dsyearview dsmonthview dsdayview dsdatesetup datesetup
MOCGROUPS = dsyearview dsmonthview dsdayview dsdatesetup
OPT       = -O2 -fPIC -fno-exceptions -fno-rtti -DQT_CLEAN_NAMESPACE
LIBS      = -lqpe -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk
