# np1501 build of this library, compared with the vendor's: see noah-apps/app.mk
ROOT   = ..
TOP    = ../..
APP    = libqtaux2.so.1.0.0
SONAME = libqtaux2.so.1
GROUPS = qcolordialog qsplitter qinputdialog ocolorpopupmenu ocolorbutton oticker
MOCGROUPS = $(GROUPS)
MOCSRC = qcolordialog
RPATH  = /home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/lib
OPT    = -O2 -fPIC -fno-exceptions -fno-rtti -DOPIE_NO_DEBUG
LIBS   = -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
