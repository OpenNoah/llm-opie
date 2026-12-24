# acsync (会话疯狂说, 疯狂听, 情景会话): reading, listening and speaking with texts that have sound.
APP       = acsync
SHAREDSRC = ../studypublic
NLIBS     = ../../noah-libs
ENGINE    = $(NLIBS)/libNeplayerEngine
GROUPS    = crazywidget listenwidget dialogwidget main commonfuncs button3state nflash nflashlist nmwaiter
MOCGROUPS = crazywidget listenwidget dialogwidget nflash nmwaiter nflashlist button3state
APPINC    = -I. -I$(SHAREDSRC) -I$(NLIBS)/libnmui -I$(NLIBS)/libAbstractLayer -I$(ENGINE) \
            -I$(NLIBS)/libSysThread -I$(NLIBS)/libCaptureWord -I$(NLIBS)/libspeakword -I$(NLIBS)/libNMCommonWidget
LIBS      = -lqpe -lopiecore2 -lpthread -lnmui -lfreetype -lAbstractLayer -lNeplayerCommonWidget -lDictEngine -lpcre \
            -lspeakword -lCaptureWord -ldictDataParser -lDictQueryClient -lNMGui -lNMCommonWidget -lSysThread \
            -lrecorder -lqte -lstdc++ -lm -lgcc_s -lc

# By name: a directory in VPATH would also give the objects and moc files of the other programs.
vpath nmwaiter.cpp $(SHAREDSRC)
vpath nmwaiter.h $(SHAREDSRC)

include ../app.mk

# the glyph tables of the engine library, from the vendor's libNeplayerEngine
ifneq ($(VENDORPATHS)/$(VENDORNS),1/)
commonfuncs.o: $(ENGINE)/glyphs.inc
$(ENGINE)/glyphs.inc:
	$(MAKE) -C $(ENGINE) glyphs.inc
endif
