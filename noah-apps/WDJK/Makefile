# WDJK (句子搜学): example sentences by keyword, with speech, exercises and lists of favourites.
APP       = WDJK
# The first state of the NK2 framework (libdesktopsearch has the same), the rest from ../nk2public/src
NK2MAIN   = ../nk2public/mainwin
NK2SRC    = ../nk2public/src
vpath %.cpp $(NK2MAIN) $(NK2SRC)
vpath %.h   $(NK2MAIN) $(NK2SRC)
vpath %.c   $(NK2SRC)
GROUPS    = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2config \
            nk2searchfiledialog nk2spinbox nk2dictmmap mytoolbar main wdjksearcherwin clistview clistmainview \
            wdjktextview wdjkwaiting wdjkdecoder cmsgforwindow wdjkdictanalyze wdjklineedit mytextview \
            myqtextview myqrichtext creadzip cmsgwindow wdjkglobal sentencesave crename cfill jzsxextmsg \
            clistviewopen wdjkanswerresult wdjkfillgrade wdjkfilldisplay wdjksortmainwidget wdjksortengine \
            wdjkitem wdjkwidget cmsgforcreatesentence wdjktip wjlabel
MOCGROUPS = nk2window nk2dialog nk2skinbutton nk2messagebox nk2lineedit nk2inputdialog nk2searchfiledialog \
            nk2spinbox mytoolbar wdjksearcherwin clistview clistmainview wdjktextview wdjkwaiting \
            cmsgforwindow wdjklineedit mytextview myqtextview cmsgwindow sentencesave crename cfill jzsxextmsg \
            dictqueryserver clistviewopen wdjkanswerresult wdjkfillgrade wdjkfilldisplay wdjksortmainwidget \
            wdjkitem wdjkwidget cmsgforcreatesentence wdjktip wjlabel
APPINC    = -I. -I../nk2public/mainwin -I../nk2public/src -I../../noah-libs/libNMGui -I../../noah-libs/libTTS -I../../noah-libs/libCaptureWord -I../../noah-libs/libDictQueryClient -I../../noah-libs/libdictDataParser -I../../noah-libs/libDictEngine -I../../noah-libs/libnmui -I../../noah-libs/libbtsoft -I../../noah-libs/libNK2PimDo
LIBS      = -lqpe -lpthread -lCaptureWord -lDictEngine -lpcre -lsqlite -lNK2PimDo -lDictQueryClient -lNMCommonWidget -ldictDataParser -lspeakword -lDictQueryServer -lSysThread -lNMGui -lnmui -lTTS -lfreetype -lmadplayer -lqte -lstdc++ -lm -lgcc_s -lc -ldl
include ../app.mk

# The title-bar pictures of nk2window.cpp, out of the vendor's program
nk2window.o: nk2pics_p.h
nk2pics_p.h: $(NK2MAIN)/nk2pics.py $(VENDOR)
	python3 -I $< $(VENDOR) $@

# The vendor's cipher library: C objects, built by gcc 3.3.1 when it is there, linked last (see HandBookcase/Makefile)
OLDCC    ?= $(wildcard ../../../build/gcc331/mipsel-linux-gcc331)
COBJS     = tqcrypt.o tqkey.o
$(COBJS): %.o: %.c
	$(if $(OLDCC),$(abspath $(OLDCC)) -O2,$(TC)gcc $(CFLAGS)) -c $< -o $@
ifneq ($(VENDORPATHS)/$(VENDORNS),1/)
$(APP): $(COBJS)
endif
MOCOBJS  += $(COBJS)
