# cinema, compared with the vendor's: see ../app.mk
APP    = cinema
GROUPS = qbtnbar main mainwnd playerprogress playlist mplayer msgcluedlg
MOCGROUPS = qbtnbar mainwnd playerprogress playlist msgcluedlg
APPINC = -I../../noah-libs/libnmui
LIBS   = -lpthread -lnmui -lqpe -lopiecore2 -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
