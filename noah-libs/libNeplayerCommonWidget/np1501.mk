# libNeplayerCommonWidget, compared with the vendor's: see noah-apps/app.mk
APP    = libNeplayerCommonWidget.so
SHARED = 1
GROUPS = nmlistbox
MOCGROUPS = nmlistbox
OPT    = -O2 -fPIC -fno-exceptions -fno-rtti
LIBS   = -lqpe -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk
