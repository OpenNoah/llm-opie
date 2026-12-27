# photo, compared with the vendor's: see ../app.mk
APP    = photo
GROUPS = effects tables main photowidget imageviewer imagemoreviewer imagepane nm_map moveimage photowaiting \
	 imagesetdialog cmdimageviewer filemanagercomb filemanagerbtn dirview
MOCGROUPS = photowidget imageviewer imagemoreviewer imagepane moveimage imagesetdialog cmdimageviewer photowaiting \
	    filemanagercomb dirview
APPINC = -I../../noah-libs/libnm -I../../noah-libs/libnmui
LIBS   = -lqpe -lopiecore2 -lnm -lnmui -lmadplayer -lpthread -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

tables.c: mktables.py
	python3 mktables.py
