# libimemodule.so.1.0.0 (NP1501 plugins/nminputmethod): the input-method manager qpe
# loads (createIME). See ../common.mk for the targets.

TARGET   = libimemodule.so.1.0.0
SONAME   = libimemodule.so.1
OBJS     = imemodule.o moc_imemodule.o
LIBS     = -lqpe -lqte -lstdc++ -lm -lgcc_s -lc
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
