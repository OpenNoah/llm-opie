# libtouch-bushou.so.1.0.0 (NP1501 plugins/nminputmethod): the bushou (radical) input method
# (touch keyboard, and libkeymode's bar for the hardware keys) on the libnmime_bushou
# engine. See ../common.mk for the targets.

TARGET   = libtouch-bushou.so.1.0.0
SONAME   = libtouch-bushou.so.1
OBJS     = businputimpl.o businput.o moc_businput.o
# Our engine and libkeymode builds are linked by file name (they have no
# lib*.so link names); NEEDED comes from their SONAMEs.
DEPLIBS  = ../libnmime_bushou/libnmime_bushou.so.1.0.0 ../libkeymode/libkeymode.so.1.0.0
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libkeymode ../libnmime_bushou
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
