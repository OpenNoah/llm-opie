# libcas.so (代数演算 V1.0): the algebra program as a widget, for exercises in a film (../libimport_casdms).
# np1501/notes/62-tools.md
APP       = libcas.so
SHARED    = 1
# The NK2 classes, the table with its header and the lists of functions are those of prg in their first state.
NK2SRC    = ../../noah-apps/nk2public/src
NKPUBLIC  = ../../noah-apps/nkpublic/src
BORROW    = ../../noah-apps/prg
vpath nk2skinbutton.% $(NKPUBLIC)
GROUPS    = nk2window nk2dialog nk2skinbutton nk2lineedit nk2inputdialog nk2config nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar ccmainwindow cctableview ccqtable ccqheader casfunction casfunctiondlg \
            dmsdrawfunchelpdlg cas
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2lineedit nk2inputdialog nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar ccmainwindow cctableview ccqtable ccqheader casfunction casfunctiondlg \
            dmsdrawfunchelpdlg cas
OPT       = -O2 -fno-exceptions -fno-rtti
APPINC    = -DNK2_NO_SETICONSET -DNK2_CAS -DNK2_LIBCAS -DCCQ_LINE_EDIT -DCCQ_V1 -DCASFUNCTION_V1 -DCASHELP_V1 -I. -iquote $(BORROW) \
            -iquote $(NKPUBLIC) -I$(NK2SRC) -I../libnmui
LIBS      = -lqpe -lopieui2 -lopiemm2 -lopiecore2 -lnmui -lqtaux2 -lgiac -lmpfr -lgmp -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/borrow.mk
vpath %.cpp $(NK2SRC)
vpath %.h   $(NK2SRC)
include ../../noah-apps/app.mk

# This state of the table has another slot in the place of editorTextChanged(); moc does not look at #ifdef
moc_ccqtable.cpp: ccqtable.h
	sed 's/virtual void editorTextChanged()/void keykey( QKeyEvent * )/' $< | $(MOC) -fccqtable.h -o $@

# The pictures of the NK2 classes, read from the vendor's library
nk2embed_p.h: $(BORROW)/nk2pics.py $(VENDOR)
	python3 -I $(BORROW)/nk2pics.py $(VENDOR) $@
nk2searchfiledialog.o nk2spinbox.o nk2waitdialog.o: nk2embed_p.h
