# libnoah_net_manager.so: the network functions. np1501/notes/60-system-programs.md
#   make                        the library of lib/
#   make -f 3rdparty.mk         the older one of 3rdParty/ (libnoah_net_manager_old.so)
APP     = libnoah_net_manager.so
SHARED  = 1
GROUPS  = noah_net_manager
OPT     = -O0 -fPIC
RPATH   =
LINK    = $(TC)gcc
LIBS    = -lc
include ../../noah-apps/app.mk
