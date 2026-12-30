# recite (智能背单词), the word trainer of the np1380 and its sisters. Common rules: ../app.mk
#
# np1501's firmware has no recite, only its launchers. The vendor's program is therefore not looked for in FIRMWARE:
# unpack it from another firmware (see README) and name it, also for the build, which reads the embedded files from it:
#   make RECITE=<path of the vendor's bin/recite> [check]
APP       = recite
RECITE   ?= vendor/bin/recite
VENDOR    = $(RECITE)
GROUPS    = main wmglobal wmwordrecite wmreviewlist wmhistorylist wmworddisplay wmqembed wmtextview wmmainwidget
MOCGROUPS = wmwordrecite wmreviewlist wmhistorylist wmworddisplay wmtextview wmmainwidget
include ../dictcommon/dictinc.mk
APPINC    = $(DICTINC)
LIBS      = -lqpe -lfreetype -lDictEngine -lpcre -ldictDataParser -lNMCommonWidget -lNMGui -lspeakword -lmadplayer \
            -lSysThread -lqte -lstdc++ -lm -lgcc_s -lc
# The vendor's run path names a developer's folder: it is read from the program.
RPATH    := $(shell readelf -dW $(RECITE) 2>/dev/null | sed -n 's/.*(RPATH).*\[\(.*\)\]/\1/p')
VENDORQT  =
include ../app.mk

# The embedded files, read from the vendor's program
wmqembed_p.h: wmqembed.py $(RECITE)
	python3 -I wmqembed.py $(RECITE) $@
wmqembed.o: wmqembed_p.h

clean: cleanpics
cleanpics:
	rm -f wmqembed_p.h
.PHONY: cleanpics
