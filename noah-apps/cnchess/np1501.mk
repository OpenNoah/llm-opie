# cnchess, compared with the vendor's: see ../app.mk
APP    = cnchess
GROUPS = MyMainWindow CCnchessView main Board Chess Eval Gen Graphic Move OpeningBook Search
MOCGROUPS = MyMainWindow CCnchessView
RPATH  = /home/1500/source/np1500_sdk/qt-2.3.10/lib
APPINC = -I../../noah-libs/libmadplayer -I../../noah-libs/libpassword
LIBS   = -lqpe -lfreetype -lmadplayer -lpassword -lpthread -lqte -lstdc++ -lm -lgcc_s -lc
VENDORKEYS = 1
include ../app.mk
