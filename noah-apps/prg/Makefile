# prg (函数编程): programs and calculations in the language of the computer algebra system Giac
APP       = prg
# The NK2 classes: a state between nk2public/early and nk2public/src, with pictures built in. Own versions (here) of
# nk2window, nk2dialog, nk2inputdialog, nk2searchfiledialog, nk2spinbox and nk2waitdialog; the button is that of
# nkpublic, the rest that of nk2public.
NK2SRC    = ../nk2public/src
NKPUBLIC  = ../nkpublic/src
vpath nk2skinbutton.% $(NKPUBLIC)
vpath %.cpp $(NK2SRC)
vpath %.h   $(NK2SRC)
GROUPS    = nk2window nk2dialog nk2skinbutton nk2lineedit nk2inputdialog nk2config nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar ccmainwindow cctableview ccqtable ccqheader casfunction casconfigdlg main \
            casprogfundlg dmsdrawfunchelpdlg casfunctionchn
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2lineedit nk2inputdialog nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar cctableview ccmainwindow ccqtable ccqheader casfunction casconfigdlg \
            casprogfundlg dmsdrawfunchelpdlg casfunctionchn
APPINC    = -DNK2_NO_SETICONSET -I. -iquote $(NKPUBLIC) -I../nk2public/src -I../../noah-libs/libnmui
LIBS      = -lqpe -lopiecore2 -lnmui -lqtaux2 -lfreetype -lngiac -lxcas -lmpfr -lgmp -lqte -lstdc++ -lm -lgcc_s -lc -lpthread
include ../app.mk

# The pictures of the NK2 classes, read from the vendor's program
nk2embed_p.h: nk2pics.py $(VENDOR)
	python3 -I nk2pics.py $(VENDOR) $@
nk2searchfiledialog.o nk2spinbox.o nk2waitdialog.o: nk2embed_p.h
