# GDK (高中 packages): themes and points of knowledge of school subjects, with search and favourites.
APP       = GDK
# The NK2 classes and the browser of the search are those of HandBookcase
BORROW    = ../nk2public/src ../WikiHandPublic/src
GROUPS    = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config nk2searchfiledialog \
            nk2spinbox nk2waitdialog mytoolbar nk2noh nk2readzip nk2dictmmap nk2qtextview nk2qtextbrowser qrichtext \
            wsformat wstextbrowser hbresult hbthreaddialog main gdkviewmenu gdkpropreview gdkfavorites gdkmainwindow \
            gdkviewhtml gdkparse gdkattributehtml gdksametypehtml gdkpixmap gdkfavcontent gdkviewall
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2searchfiledialog nk2spinbox \
            nk2waitdialog mytoolbar nk2qtextview nk2qtextbrowser wstextbrowser hbresult hbthreaddialog gdkviewmenu \
            gdkpropreview gdkfavorites gdkmainwindow gdkviewhtml gdkattributehtml gdksametypehtml gdkfavcontent \
            gdkviewall
# dms' revisions
vpath nk2skinbutton.cpp ../nkpublic/src
vpath nk2skinbutton.h ../nkpublic/src
include ../borrow.mk
vpath %.c ../nk2public/src
APPINC    = -DNK2_OLD_LINK_LINE=-2 -iquote . -iquote ../nkpublic/src -I. -I../nk2public/src -I../WikiHandPublic/src -I../HandBookcase -I../../noah-libs/libNMGui -I../../noah-libs/libTTS -I../../noah-libs/libCaptureWord -I../../noah-libs/libDictQueryClient -I../../noah-libs/libdictDataParser -I../../noah-libs/libDictEngine -I../../noah-libs/libnmui -I../../noah-libs/libTxtView -I../../noah-libs/libdms
LIBS      = -lqpe -lpthread -lnmui -lsciparser -ldms -lfreetype -lTTS -lmimetex -ldl -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

# The vendor's cipher library: C objects, built by gcc 3.3.1 when it is there, linked last (see HandBookcase/Makefile)
OLDCC    ?= $(wildcard ../../../build/gcc331/mipsel-linux-gcc331)
COBJS     = tqcrypt.o tqkey.o
$(COBJS): %.o: %.c
	$(if $(OLDCC),$(abspath $(OLDCC)) -O2,$(TC)gcc $(CFLAGS)) -c $< -o $@
ifneq ($(VENDORPATHS)/$(VENDORNS),1/)
$(APP): $(COBJS)
endif
MOCOBJS  += $(COBJS)
