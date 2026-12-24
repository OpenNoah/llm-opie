# NEStudy, NEClassical (同步学习, 多科助考, 视频教学, 名校考堂, 经典课件): the lessons of the learning centre.
# The player and the protection of the movies are neplayer's sources.
APP       = NEStudy
PLAYER    = ../neplayer
SHAREDSRC = ../studypublic
GROUPS    = main nflash nflashplay fillblank wordtaxis hintwnd nmwaiter popkeyboard nmlistbox
MOCGROUPS = nflash nflashplay fillblank wordtaxis nmwaiter popkeyboard nmlistbox
NLIBS     = ../../noah-libs
APPINC    = -DNESTUDY -I. -I$(PLAYER) -I$(SHAREDSRC) -I$(NLIBS)/libnmui -I$(NLIBS)/libNeplayerEngine -I$(NLIBS)/libNMqHWInput
LIBCHSHW ?= -lchshw
LIBS      = -lqpe -lnmui $(LIBCHSHW) -lfreetype -lAbstractLayer -lnepexam -lNeplayerEngine -lnflash_ctrl \
            -lnflash_nor_ctrl -lNepStudyWords -lOSAL -lGetRandomWordListEngine -lDictEngine -lpcre \
            -lspeakword -lNMqHWInput -lrecorder -lqte -lstdc++ -lm -lgcc_s -lc -ldl

# By name: a directory in VPATH would also give neplayer's own objects and moc files.
$(foreach f,nflashplay fillblank wordtaxis hintwnd popkeyboard,$(eval vpath $(f).cpp $(PLAYER)) $(eval vpath $(f).h $(PLAYER)))
$(foreach f,nmwaiter nmlistbox,$(eval vpath $(f).cpp $(SHAREDSRC)) $(eval vpath $(f).h $(SHAREDSRC)))
vpath %.c $(PLAYER)

include ../app.mk

# C objects, built by gcc 3.3.1 when it is there: see neplayer/Makefile
OLDCC    ?= $(wildcard $(TOP)/build/gcc331/mipsel-linux-gcc331)
COBJS     = noahplay.o noahplaymips.o noahplayprog.o d3des.o
$(COBJS): %.o: %.c
	$(if $(OLDCC),$(abspath $(OLDCC)) -O2,$(TC)gcc $(CFLAGS)) -c $< -o $@
ifneq ($(VENDORPATHS)/$(VENDORNS),1/)
$(APP): $(COBJS)
endif
MOCOBJS  += $(COBJS)
