# serveset, compared with the vendor's: see ../app.mk
APP    = serveset
GROUPS = servicesetting main
MOCGROUPS = servicesetting
RPATH  = /home/log/gui/np1500/source/qt-2.3.10/lib
APPINC = -I../../noah-libs/libnm
LIBS   = -lqpe -lopiecore2 -lnm -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
