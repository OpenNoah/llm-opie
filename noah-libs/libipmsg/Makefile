# libipmsg.so: messages and files in the local network. np1501/notes/60-system-programs.md
APP     = libipmsg.so
SHARED  = 1
GROUPS  = main nhipmsg nhtransfer nhcommon nhglobal
OPT     = -O2 -fno-unit-at-a-time -fPIC
RPATH   =
LINK    = $(TC)gcc
LIBS    = -lnoah_net_manager -lpthread -lc
VENDORKEYS = 1
include ../../noah-apps/app.mk
