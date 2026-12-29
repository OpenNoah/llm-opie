# libtouch-specific.so.1.0.0 (NP1501 plugins/nminputmethod): the emoticon keyboard. See
# ../common.mk for the targets.

TARGET   = libtouch-specific.so.1.0.0
SONAME   = libtouch-specific.so.1
OBJS     = specinput.o specinputimpl.o moc_specinput.o
LIBS     = -lqpe -lqte -lstdc++ -lm -lgcc_s -lc
RPATH    = /opt/QtPalmtop/plugins/inputmethods:/home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
