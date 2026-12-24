# np1501 build of this program, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = quicklauncher
GROUPS = main
MOCSRC = main
OPT    = -O2 -fno-exceptions -fno-rtti -DOPIE_NO_DEBUG
RPATH  = /home/log/gui/np1500/source/qt-2.3.10/lib
LIBS   = -lqpe -lopiecore2 -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
