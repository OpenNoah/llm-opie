# libHWRPanel.so: spelling with the pen, for pocketeng. np1501/notes/60-system-programs.md
APP     = libHWRPanel.so
SHARED  = 1
GROUPS  = spellword hwpanel hwrwrapper
MOCGROUPS = spellword hwpanel hwrwrapper
APPINC  = -I../nminputmethod/libtouch-handpanal
OPT     = -O2 -fPIC -fno-exceptions -fno-rtti
LIBCHSHW ?= -L$(FIRMWARE)/mnt/ProgFS/QtPalmtop/3rdParty -lchshw
LIBS    = -lqpe $(LIBCHSHW) -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk
