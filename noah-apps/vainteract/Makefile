# vainteract (影音互动): films with subtitles, for listening, speaking and word games.
APP       = vainteract
ENGINE    = ../../noah-libs/libNeplayerEngine
GROUPS    = qbtnbar fillblank main wordtaxis mainwnd playerprogress playlist hintwnd mplayer nmchar msgcluedlg
MOCGROUPS = qbtnbar fillblank wordtaxis mainwnd playerprogress playlist msgcluedlg
APPINC    = -I. -I../../noah-libs/libnmui -I../../noah-libs/libNeplayerEngine
LIBS      = -lpthread -lnmui -lqpe -lopiecore2 -lfreetype -lmplayer -lrecorder -lz -ljpeg -lncurses -lungif -ldl -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk

ifneq ($(VENDORPATHS)/$(VENDORNS),1/)
nmchar.o: $(ENGINE)/glyphs.inc
$(ENGINE)/glyphs.inc:
	$(MAKE) -C $(ENGINE) glyphs.inc
endif
