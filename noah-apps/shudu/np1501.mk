# shudu, compared with the vendor's: see ../app.mk
APP    = shudu
GROUPS = sudokuwidget main sudgen helpwidget
MOCGROUPS = sudokuwidget helpwidget
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
VPATH  = ../../noncore/games/helpwidget
APPINC = -I../../noncore/games/helpwidget -I../../noah-libs/libmadplayer -I../../noah-libs/libpassword
LIBS   = -lqpe -lfreetype -lmadplayer -lpthread -lpassword -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
