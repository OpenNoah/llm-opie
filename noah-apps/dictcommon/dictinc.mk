# dictinc.mk: include paths of the dictionary apps (cedict, newecdic, ...):
# the public headers of the vendor dictionary libraries (one directory per
# library under noah-libs, named like the .so) and the app-side shared code
# (dictcommon). Include from an app Makefile in noah-apps/<app>/.

DICTCOMMON ?= ../dictcommon
DICTLIBS   ?= ../../noah-libs

DICTINC = -I$(DICTCOMMON) \
          -I$(DICTLIBS)/libDictEngine \
          -I$(DICTLIBS)/libdictDataParser \
          -I$(DICTLIBS)/libDictQueryClient \
          -I$(DICTLIBS)/libDictSetup \
          -I$(DICTLIBS)/libNMGui \
          -I$(DICTLIBS)/libNMCommonWidget \
          -I$(DICTLIBS)/libCaptureWord \
          -I$(DICTLIBS)/libTTS \
          -I$(DICTLIBS)/libStudyEngine \
          -I$(DICTLIBS)/libspeakword \
          -I$(DICTLIBS)/libreadafter \
          -I$(DICTLIBS)/libmadplayer
