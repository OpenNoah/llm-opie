# np1501 build of this program, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = qcop
GROUPS = main qcopimpl
MOCGROUPS = qcopimpl
RPATH  = /home/log/gui/np1500/source/qt-2.3.10/lib
LIBS   = -lqpe -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
