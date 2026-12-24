# np1501 build of this program (qipai), compared with the vendor's: see noah-apps/app.mk
ROOT   = ../../..
TOP    = ../../../..
APP    = qipai
GROUPS = canvascard canvasshapes cardgame cardgamelayout cardpile card carddeck canvascardgame freecellcardgame chicanecardgame harpcardgame teeclubcardgame patiencecardgame canvascardwindow main helpwidget
MOCGROUPS = canvascardwindow helpwidget
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
VPATH  = ../helpwidget
APPINC = -I../helpwidget -I$(ROOT)/noah-libs/libmadplayer -I$(ROOT)/noah-libs/libpassword
LIBS   = -lqpe -lopiecore2 -lfreetype -lmadplayer -lpthread -lpassword -lqte -lstdc++ -lm -lgcc_s -lc
include $(ROOT)/noah-apps/app.mk
