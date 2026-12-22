# libtouch-japan.so.1.0.0 (NP1501 plugins/nminputmethod): the Japanese (romaji to
# kana) input method (touch keyboard) on the libnmime_japan engine. libkeymode is
# linked for the keyWidget code, which this plugin never reaches. See ../common.mk
# for the targets.

TARGET   = libtouch-japan.so.1.0.0
SONAME   = libtouch-japan.so.1
OBJS     = japaninputimpl.o japaninput.o moc_japaninput.o
# Our engine and libkeymode builds are linked by file name (they have no
# lib*.so link names); NEEDED comes from their SONAMEs.
DEPLIBS  = ../libnmime_japan/libnmime_japan.so.1.0.0 ../libkeymode/libkeymode.so.1.0.0
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libkeymode ../libnmime_japan
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
