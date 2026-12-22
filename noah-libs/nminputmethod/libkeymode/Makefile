# libkeymode.so.1.0.0 (NP1501 QtPalmtop/lib): keyWidget, the candidate bar of the
# keyboard input methods. The vendor file is stripped. See ../common.mk for the targets.

TARGET   = libkeymode.so.1.0.0
SONAME   = libkeymode.so.1
OBJS     = keywidget.o moc_keywidget.o
LIBS     = -lqpe -lqte -lstdc++ -lm -lgcc_s -lc
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/lib
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/lib/$(TARGET)
STRIPPED = 1

include ../common.mk
