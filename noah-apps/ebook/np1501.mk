# ebook, compared with the vendor's: see ../app.mk
APP    = ebook
GROUPS = BookmarkManageWnd commonfuncs FileSelectWnd InputBookmarkNameWnd ReadOperationWnd SearchFileNameByKeyWnd \
	 WndController WndFactory main dictmmap nk2skinbutton CBottomBar CSettingWnd CSettingWnd_Font \
	 CSettingWnd_Read FontSettingWnd ReadModeSettingWnd neplayer CImageButton SpeedSettingWnd
MOCGROUPS = AbstractWnd BookmarkManageWnd FileSelectWnd InputBookmarkNameWnd ReadOperationWnd SearchFileNameByKeyWnd \
	    nk2skinbutton CBottomBar CSettingWnd CSettingWnd_Font CSettingWnd_Read FontSettingWnd ReadModeSettingWnd \
	    SpeedSettingWnd CImageButton
VPATH  = ../../noah-libs/libTTS:../nk2public/src
APPINC = -DNK2_EARLY -DNK2_SCALED -I$(ROOT)/noah-libs/libAbstractLayer -I$(ROOT)/noah-libs/libCaptureWord -I$(ROOT)/noah-libs/libTTS -I$(ROOT)/noah-libs/libnmui -I$(ROOT)/noah-libs/libNMCommonWidget \
	 -I$(ROOT)/noah-libs/libNMGui -I../nk2public/src
LIBS   = -lqpe -lopiecore2 -lnmui -lfreetype -lpthread -lAbstractLayer -lCaptureWord -ldictDataParser -lDictEngine \
	 -lpcre -lNMGui -lDictQueryClient -lspeakword -lNMCommonWidget -lSysThread -lTTS -lqte -lstdc++ -lm -lgcc_s -lc
include ../app.mk
# The vendor compiled the text engine without -DQWS, with Qt's X11 declarations (see nmal.h).
commonfuncs.o: CXXFLAGS := $(subst -DQWS,-DNM_VENDOR_X11_QT,$(CXXFLAGS))
