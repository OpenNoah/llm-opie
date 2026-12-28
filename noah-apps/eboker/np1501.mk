# eboker, compared with the vendor's: see ../app.mk
APP    = eboker
GROUPS = main NK2BoKe NK2BKFirstPg NK2BKDiary NK2BKAboutMe NK2BoKeEditor NK2BKAMPic NK2BKAMEdit NK2BKSelSex \
	 NK2BKSelEmotion NK2SelEmotion NK2MultiLineEditor chinesecalendar nk2recoderdialog nk2recordthread \
	 nk2recrename nk2pimrecplay nk2playthread pecombobox pelineeditdate pelineedit pewidget petextedit nkbbutton mydate
MOCGROUPS = NK2BoKe NK2BKFirstPg NK2BKDiary NK2BKAboutMe NK2BoKeEditor NK2BKAMPic NK2BKAMEdit NK2BKSelSex \
	    NK2BKSelEmotion NK2SelEmotion NK2MultiLineEditor chinesecalendar nk2recoderdialog nk2recrename \
	    nk2pimrecplay pecombobox pelineeditdate pelineedit pewidget petextedit nkbbutton
BORROW = ../datetime ../bwj ../lcgs
include ../borrow.mk
APPINC = -DCHINESECALENDAR_NO_TABLES -I. -I../bwj -I../lcgs -I../datetime -I$(ROOT)/noah-libs/libnm -I$(ROOT)/noah-libs/libDateSetup -I$(ROOT)/noah-libs/libpassword \
	 -I$(ROOT)/noah-libs/libNK2PimDo -I$(ROOT)/noah-libs/librecorder -I$(ROOT)/noah-libs/libnmui
LIBS   = -lqpe -lsqlite -lDateSetup -lopiecore2 -lnmui -lrecorder -lpthread -lpassword -lNK2PimDo -lfreetype -lqte \
	 -lstdc++ -lm -lgcc_s -lc
include ../app.mk
