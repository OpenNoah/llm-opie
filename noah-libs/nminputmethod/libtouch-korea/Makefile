# libtouch-korea.so.1.0.0 (NP1501 plugins/nminputmethod): the Korean input
# method (touch keyboard) on the libnmime_korea engine. libkeymode is
# linked for the keyWidget code, which this plugin never reaches. See ../common.mk
# for the targets.

TARGET   = libtouch-korea.so.1.0.0
SONAME   = libtouch-korea.so.1
OBJS     = korinputimpl.o korinput.o moc_korinput.o
# Our engine and libkeymode builds are linked by file name (they have no
# lib*.so link names); NEEDED comes from their SONAMEs.
DEPLIBS  = ../libnmime_korea/libnmime_korea.so.1.0.0 ../libkeymode/libkeymode.so.1.0.0
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libkeymode ../libnmime_korea
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
