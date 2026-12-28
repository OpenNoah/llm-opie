# gameplatform and sfc_gameplatform, compared with the vendor's: see ../app.mk
APP       ?= gameplatform
SRC       ?= .
SHAREDSRC = ../studypublic
LISTSRC   = ../../noah-libs/libNeplayerCommonWidget
RPATH     = /home/work/extdisk/my_np1500_game/np1500_sdk/qt-2.3.10/lib
GROUPS    = main nmgames gamepics nmlistbox nmwaiter
MOCGROUPS = nmgames nmwaiter nmlistbox
APPINC    = $(GAMES) -I. -I$(SRC) -I$(LISTSRC) -I$(SHAREDSRC) -I$(ROOT)/noah-libs/libnmui -I$(ROOT)/noah-libs/libpassword
LIBS      = -lqpe -lopiecore2 -lnmui -lpassword -lfreetype -lqte -lstdc++ -lm -lgcc_s -lc
BORROW    = $(filter-out .,$(SRC)) $(LISTSRC) $(SHAREDSRC)
include ../borrow.mk
include ../app.mk

# The built-in icons, read from the vendor's program
gamepics_p.h: $(SRC)/gamepics.py $(VENDOR)
	python3 -I $< $(VENDOR) $@
gamepics.o: gamepics_p.h
