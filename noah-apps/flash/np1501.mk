# flash, compared with the vendor's: see ../app.mk
APP    = flash
GROUPS = main mainlistwindow nm_map player
MOCGROUPS = mainlistwindow player
APPINC = -I../../noah-libs/libNeplayerCommonWidget -I../../noah-libs/libnmui
LIBS   = -lqpe -lopiecore2 -lnmui -lqte -ljpeg -lz -lmadplayer -lpthread -lNeplayerCommonWidget -lplayer -lfreetype -lstdc++ -lm -lgcc_s -lc
include ../app.mk
