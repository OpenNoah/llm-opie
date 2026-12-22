# libtouch-gupinyin.so.1.0.0 (NP1501 plugins/nminputmethod): the classical-Chinese (古汉语) pinyin input method
# (touch keyboard, and libkeymode's bar for the hardware keys) on the libnmime_gupinyin
# engine. See ../common.mk for the targets.

TARGET   = libtouch-gupinyin.so.1.0.0
SONAME   = libtouch-gupinyin.so.1
OBJS     = ancientinputimpl.o ancientinput.o moc_ancientinput.o
# Our engine and libkeymode builds are linked by file name (they have no
# lib*.so link names); NEEDED comes from their SONAMEs.
DEPLIBS  = ../libnmime_gupinyin/libnmime_gupinyin.so.1.0.0 ../libkeymode/libkeymode.so.1.0.0
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libkeymode ../libnmime_gupinyin
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
