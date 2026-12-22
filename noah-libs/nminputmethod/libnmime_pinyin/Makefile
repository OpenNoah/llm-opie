# libnmime_pinyin.so.1.0.0 (NP1501 QtPalmtop/lib): the pinyin and association engine
# (C). The vendor file is stripped. See ../common.mk for the targets.

TARGET   = libnmime_pinyin.so.1.0.0
SONAME   = libnmime_pinyin.so.1
OBJS     = nmime_mmapfile.o nmime_pinyin.o
LIBS     = -lqte -lstdc++ -lm -lgcc_s -lc
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/lib
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/$(TARGET)
STRIPPED = 1
# The vendor's functions and statics are in source order, which gcc 4.1 gives only
# without unit-at-a-time; that mode also has no IPA reference analysis, so the statics
# are reloaded around calls as in the vendor's code.
CFLAGS   = -O2 -fPIC -w -fno-unit-at-a-time

include ../common.mk
