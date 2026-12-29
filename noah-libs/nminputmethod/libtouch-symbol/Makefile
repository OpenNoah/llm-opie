# libtouch-symbol.so.1.0.0 (NP1501 plugins/nminputmethod): the symbol keyboard. See
# ../common.mk for the targets.

TARGET   = libtouch-symbol.so.1.0.0
SONAME   = libtouch-symbol.so.1
OBJS     = symbinput.o symbinputimpl.o moc_symbinput.o
DEPLIBS  = ../libkeymode/libkeymode.so.1.0.0
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libkeymode
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
