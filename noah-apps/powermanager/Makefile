# powermanager: standby, switching off, battery. np1501/notes/60-system-programs.md
APP       = powermanager
GROUPS    = powermanager nmbatteryview main
MOCGROUPS = powermanager nmbatteryview
RPATH     = /home/log/gui/np1500/source/qt-2.3.10/lib
CXXFLAGS  = $(OPT) -DQWS -w -DOPIE_NO_DEBUG
APPINC    = -I../../noah-libs/libnm
LIBS      = -lqpe -lopiecore2 -lnm -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
