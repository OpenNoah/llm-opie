# libtouch-bihua.so.1.0.0 (NP1501 plugins/nminputmethod): the bihua (笔画, stroke
# count) input method (touch keypad, and libkeymode's bar for the hardware keys) on the
# libnmime_bihua engine. See ../common.mk for the targets.

TARGET   = libtouch-bihua.so.1.0.0
SONAME   = libtouch-bihua.so.1
OBJS     = bihinputimpl.o bihinput.o moc_bihinput.o
# Our engine and libkeymode builds are linked by file name (they have no
# lib*.so link names); NEEDED comes from their SONAMEs.
DEPLIBS  = ../libnmime_bihua/libnmime_bihua.so.1.0.0 ../libkeymode/libkeymode.so.1.0.0
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libkeymode ../libnmime_bihua
# This library was built in other trees than the rest: the RPATH names /home/np1500,
# the QValueList assert string /home/np2150.
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/np1500/source/qt-2.3.10/lib:/home/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDORQT = /home/np2150/source/qt-2.3.10
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
