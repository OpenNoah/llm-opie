# read (英语阅读): reading texts with questions in packages (*.ssl), exercises and a mock exam.
APP       = read
# The NK2 classes: nk2window, nk2messagebox and nk2searchfiledialog are read's own versions (here), the button
# is that of nkpublic, the rest that of nk2public
NK2SRC    = ../nk2public/src
NKPUBLIC  = ../nkpublic/src
vpath nk2skinbutton.% $(NKPUBLIC)
vpath %.cpp $(NK2SRC)
vpath %.h   $(NK2SRC)
vpath %.c   $(NK2SRC)
GROUPS    = main hbbookselector readpublic nk2config nk2messagebox nk2searchfiledialog nk2skinbutton nk2window \
            mylabel mytoolbar readnoh rcmainwindow mytts yccdirbrowse yccfilebrowse yccanswermainform \
            ycclookfiledataform yccovermassagebox yccanswerending yccendinglookqustion yccafreshanswer \
            ycclookparse ycctestmain ycctestfilebrowse yccfileread yccbutton ycctishimassagebox yccjtjqfilebrowse
MOCGROUPS = hbbookselector nk2messagebox nk2searchfiledialog nk2skinbutton nk2window mytoolbar mylabel \
            rcmainwindow mytts yccdirbrowse yccfilebrowse yccanswermainform ycclookfiledataform \
            yccovermassagebox yccanswerending yccendinglookqustion yccafreshanswer ycclookparse ycctestmain \
            ycctestfilebrowse yccbutton ycctishimassagebox yccjtjqfilebrowse
APPINC    = -DNK2_NO_SETICONSET -I. -iquote $(NKPUBLIC) -I../nk2public/src -I../../noah-libs/libNMGui -I../../noah-libs/libTTS -I../../noah-libs/libCaptureWord -I../../noah-libs/libDictQueryClient -I../../noah-libs/libdictDataParser -I../../noah-libs/libDictEngine -I../../noah-libs/libnmui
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
