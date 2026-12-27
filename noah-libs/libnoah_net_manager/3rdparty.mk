# The older state of libnoah_net_manager.so that the firmware has in 3rdParty/: see Makefile
FIRMWARE = ../../../np1501/fullrootfs
VENDOR   = $(FIRMWARE)/mnt/ProgFS/QtPalmtop/3rdParty/libnoah_net_manager.so
APP      = libnoah_net_manager_old.so
SHARED   = 1
GROUPS   = noah_net_manager_old
OPT      = -O0 -fPIC
RPATH    =
LINK     = $(TC)gcc
LIBS     = -lc
include ../../noah-apps/app.mk
