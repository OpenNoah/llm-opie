# np1501 build of this program, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = snake
GROUPS = snake target obstacle interface main
MOCGROUPS = snake interface
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
APPINC = -I$(ROOT)/noah-libs/libmadplayer -I$(ROOT)/noah-libs/libpassword
LIBS   = -lqpe -lopiecore2 -lfreetype -lmadplayer -lpthread -lpassword -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
