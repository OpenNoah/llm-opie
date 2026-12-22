# libtouch-handpanal.so.1.0.0 (NP1501 plugins/nminputmethod): the handwriting input method,
# on the association list of the libnmime_pinyin engine and the vendor's third-party
# recogniser libchshw.so. See ../common.mk for the targets.
#
# libchshw.so is not reconstructed and not in this repository: LIBCHSHW= names the vendor's
# copy (QtPalmtop/3rdParty/libchshw.so.mips), by default in the unpacked rootfs like VENDOR.

TARGET   = libtouch-handpanal.so.1.0.0
SONAME   = libtouch-handpanal.so.1
OBJS     = hwinput.o hwwidget.o hwinputimpl.o moc_hwinput.o moc_hwwidget.o
LIBCHSHW ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/3rdParty/libchshw.so.mips
# Linked by file name; NEEDED comes from their SONAMEs.
DEPLIBS  = ../libnmime_pinyin/libnmime_pinyin.so.1.0.0 $(LIBCHSHW)
LIBS     = -lqpe $(DEPLIBS) -lqte -lstdc++ -lm -lgcc_s -lc
EXTRAINC = ../libnmime_pinyin
RPATH    = /home/np1500/source/qt-2.3.10/lib:/home/np1500/source/opie-1.2.0/plugins/nminputmethod
VENDORQT = /home/np1500/source/qt-2.3.10
VENDOR  ?= ../../../../np1501/fullrootfs/mnt/ProgFS/QtPalmtop/plugins/nminputmethod/$(TARGET)

include ../common.mk
