# productinfo: serial number, versions and free space. np1501/notes/60-system-programs.md
APP       = productinfo
GROUPS    = productinfo nmsysteminfo nmstorageinfo main
MOCGROUPS = productinfo nmsysteminfo nmstorageinfo
RPATH     = /home/np1500/source/qt-2.3.10/lib
CXXFLAGS  = $(OPT) -DQWS -w -DOPIE_NO_DEBUG
APPINC    = -I../../noah-libs/libnm
LIBS      = -lqpe -lopiecore2 -lnm -lfreetype -lserialnum -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
