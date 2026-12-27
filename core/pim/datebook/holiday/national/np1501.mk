# np1501 build of this plugin, compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../../../..
TOP    = ../../../../../..
APP    = libnationaldayplugin.so.1.0.0
SONAME = libnationaldayplugin.so.1
VENDOR = $(FIRMWARE)/mnt/ProgFS/QtPalmtop/plugins/holidays/$(APP)
GROUPS = nationalholiday nationalcfg nationalcfgwidget
MOCGROUPS = nationalcfgwidget
APPINC = -I..
RPATH  = /home/log/gui/np1500/source/qt-2.3.10/lib:/home/log/gui/np1500/source/opie-1.2.0/plugins/holidays
# -include: one destructor more is then the same as the vendor's (the order of the Qt headers)
OPT    = -O2 -fPIC -fno-exceptions -fno-rtti -DOPIE_NO_DEBUG -include qstring.h
LIBS   = -lqpe -lopiecore2 -lopieui2 -lopiepim2 -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
