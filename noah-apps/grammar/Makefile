# grammar (语法大全): points of grammar in packages (*.ssl), with examples, exercises, a mock exam, a full text
# search and a list of the wrong answers.
APP       = grammar
# The NK2 classes: nk2window, nk2messagebox and nk2searchfiledialog are own versions (here, the same as in read), the button
# is that of nkpublic, the rest that of nk2public; the browser of the search is that of WikiHandPublic
NK2SRC    = ../nk2public/src
NKPUBLIC  = ../nkpublic/src
vpath nk2skinbutton.% $(NKPUBLIC)
vpath %.cpp $(NK2SRC)
vpath %.h   $(NK2SRC)
vpath %.c   $(NK2SRC)
vpath wstextbrowser.% ../WikiHandPublic/src
GROUPS    = main hbbookselector readpublic nk2config nk2messagebox nk2searchfiledialog nk2skinbutton nk2window \
            mylabel mytoolbar readnoh rcmainwindow mytts yccdirbrowse yccfilebrowse yccanswermainform \
            yccovermassagebox ycclookparse yccfileread yccbutton yccchoiceexe yccexamplebrowse yccanswererror \
            ycctestmain ycctestanswermainform ycctestanswerending ycctestendinglookqustion ycctestafreshanswer \
            gram nk2qtextbrowser nk2qtextview qrichtext wstextbrowser yccsearchshowmain yccerrorviewmain \
            yccerrorviewanswer mylineedit mylistview mycombox yccerrorviewlist
MOCGROUPS = hbbookselector nk2messagebox nk2searchfiledialog nk2skinbutton nk2window mytoolbar mylabel \
            rcmainwindow mytts yccdirbrowse yccfilebrowse yccanswermainform yccovermassagebox ycclookparse \
            yccbutton yccchoiceexe yccexamplebrowse yccanswererror ycctestmain ycctestanswermainform \
            ycctestanswerending ycctestendinglookqustion ycctestafreshanswer nk2qtextbrowser nk2qtextview \
            wstextbrowser yccsearchshowmain yccerrorviewmain yccerrorviewanswer mylineedit mylistview mycombox \
            yccerrorviewlist
APPINC    = -DNK2_NO_SETICONSET -DNK2_OLD_LINK_LINE -I. -iquote $(NKPUBLIC) -I../nk2public/src -I../WikiHandPublic/src -I../../noah-libs/libNMGui -I../../noah-libs/libTTS -I../../noah-libs/libCaptureWord -I../../noah-libs/libDictQueryClient -I../../noah-libs/libdictDataParser -I../../noah-libs/libDictEngine -I../../noah-libs/libnmui
LIBS      = -lqpe -lpthread -lnmui -lfreetype -lNMGui -lTTS -lCaptureWord -lDictEngine -ldictDataParser -lmadplayer -lSysThread -lpcre -lspeakword -lDictQueryClient -lDictQueryServer -lNMCommonWidget -lrecorder -lqte -lstdc++ -lm -lgcc_s -lc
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
