# ttssettings: voice and speed of the speech output. np1501/notes/60-system-programs.md
APP       = ttssettings
GROUPS    = powermanager nmbatteryview main
MOCGROUPS = powermanager nmbatteryview
RPATH     = /home/np1500/source/qt-2.3.10/lib
CXXFLAGS  = $(OPT) -DQWS -w -DOPIE_NO_DEBUG
APPINC    = -I../../noah-libs/libnm -I../../noah-libs/libTTS
LIBS      = -lqpe -lopiecore2 -lnm -lTTS -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
