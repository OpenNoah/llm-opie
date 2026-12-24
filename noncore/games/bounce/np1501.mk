# np1501 build of this program (tantiaoqiu), compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = tantiaoqiu
GROUPS = game kbounce main helpwidget
MOCGROUPS = game kbounce helpwidget
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
VPATH  = ../helpwidget
APPINC = -I../helpwidget -I$(ROOT)/noah-libs/libmadplayer -I$(ROOT)/noah-libs/libpassword
LIBS   = -lqpe -lopiecore2 -lfreetype -lmadplayer -lpthread -lpassword -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
