# np1501 build of this program (sanbeng), compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = sanbeng
GROUPS = main interface man cannon base bullet helicopter helpwidget
MOCGROUPS = interface cannon bullet helpwidget
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
VPATH  = ../helpwidget
APPINC = -I../helpwidget -I$(ROOT)/noah-libs/librecorder -I$(ROOT)/noah-libs/libpassword
LIBS   = -lqpe -lopiecore2 -lfreetype -lrecorder -lpthread -lpassword -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
