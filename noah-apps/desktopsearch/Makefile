# desktopsearch (开放搜学): the full-text search of the files. np1501/notes/60-system-programs.md
APP       = desktopsearch
# The rich text classes of the search programs
NK2SRC    = ../nk2public/src
WHSRC     = ../WikiHandPublic/src
vpath %.cpp $(NK2SRC) $(WHSRC)
vpath %.h   $(NK2SRC) $(WHSRC)
GROUPS    = dsinputcombo dscharactorbtn dspicturebtn dstypeselector dsmainwindow dssearchresult dscluedlg dsmain \
            nk2qtextbrowser nk2qtextview qrichtext wstextbrowser
MOCGROUPS = dsinputcombo dstypeselector dssearchresult dscluedlg dsmainwindow nk2qtextbrowser nk2qtextview wstextbrowser
APPINC    = -I. -I$(NK2SRC) -I$(WHSRC) -I../../noah-libs/libnmui -I../../noah-libs/libSearchEngine -I../../noah-libs/libdesktopsearch
LIBS      = -lqpe -lSearchEngine -lpthread -ldesktopsearch -lclucene -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
# The vendor renamed these of the rich text copy for the program
OPT       = -O2 -fno-exceptions -fno-rtti -DQRichTextFormatter=NK2_QRichTextFormatter -DisBreakable=nk2_isBreakable -DhtmlMap=nk2_htmlMap
include ../app.mk
