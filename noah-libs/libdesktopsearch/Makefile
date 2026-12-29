# libdesktopsearch.so: the file types of the desktop search and the NSLD_Search_* calls. np1501/notes/60-system-programs.md
APP       = libdesktopsearch.so
SHARED    = 1
NK2MAIN   = ../../noah-apps/nk2public/mainwin
NK2SRC    = ../../noah-apps/nk2public/src
vpath %.cpp $(NK2MAIN) $(NK2SRC)
vpath %.h   $(NK2MAIN) $(NK2SRC)
GROUPS    = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config \
            nk2searchfiledialog nk2spinbox nk2dictmmap mytoolbar dstypemanager dsfilemanager dsnewtype \
            dschangetype dsdisplayinfo dsdisplayprogress dssortscan listsometype nsldsearch dstip dslistview
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2searchfiledialog \
            nk2spinbox mytoolbar dstypemanager dsfilemanager dsnewtype dschangetype dsdisplayinfo \
            dsdisplayprogress dssortscan listsometype dstip dslistview
# NK2Window::titleBarPixmap() is the vendor's name of the function that the shared source calls backPixmap()
# Without -fPIC, as the vendor built it (MIPS code is position independent anyway): with it GCC inlines small functions
# into the large ones only in its second pass and allows them more
OPT       = -O2 -fno-exceptions -fno-rtti -DbackPixmap=titleBarPixmap
APPINC    = -I$(NK2MAIN) -I$(NK2SRC) -I../libnmui -I../libSearchEngine
LIBS      = -lqpe -lSearchEngine -lqte -lstdc++ -lm -lgcc_s -lc
include ../../noah-apps/app.mk

nk2window.o: nk2pics_p.h
nk2pics_p.h: $(NK2MAIN)/nk2pics.py $(VENDOR)
	python3 -I $< $(VENDOR) $@
