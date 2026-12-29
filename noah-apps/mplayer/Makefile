# mplayer 1.0rc2 with the vendor's option -noah: see README
#   MPLAYER   the archive MPlayer-1.0rc2.tar.bz2
# Targets: make, make check, make clean
TC       ?= mipsel-linux-
TOP      ?= ../../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
VENDOR    = $(FIRMWARE)/mnt/ProgFS/QtPalmtop/bin/mplayer
MPLAYER  ?=
JOBS     ?= 3
SRC       = src
SUM       = $(shell sed -n 's/^ *sha256 *//p' README)
# The vendor's options without the parts that are not in the public archive (AMR, libmad)
CONF      = --host-cc=gcc --cc="$(TC)gcc -mips32" --target=mips-linux --enable-cross-compile --enable-fbdev --enable-ossaudio \
	    --disable-esd --disable-x11 --disable-xinerama --disable-vm --enable-faad-fixed --disable-ivtv \
	    --disable-alsa --disable-termcap

all: mplayer

ifeq ($(wildcard $(SRC)/config.mak),)
ifneq ($(MAKECMDGOALS),clean)
ifeq ($(wildcard $(MPLAYER)),)
$(error The public source is missing: MPLAYER=<MPlayer-1.0rc2.tar.bz2> (README says where to get it))
endif
endif
endif

# -O4 of configure is -O3 for gcc; the vendor's file was made with -O2
$(SRC)/config.mak: noah.patch
	echo "$(SUM)  $(MPLAYER)" | sha256sum -c --quiet -
	rm -rf $(SRC); mkdir $(SRC)
	tar xjf $(MPLAYER) -C $(SRC) --strip-components=1
	patch -d $(SRC) -p1 < noah.patch
	cd $(SRC) && ./configure $(CONF) > configure.out
	sed -i 's/ -O4 / -O2 /' $@

mplayer: $(SRC)/config.mak
	env -u MAKEFLAGS -u MAKELEVEL $(MAKE) -C $(SRC) -j$(JOBS) AR=$(TC)ar RANLIB=$(TC)ranlib mplayer
	cp $(SRC)/mplayer $@

# the seven functions of the option
check: mplayer
	@python3 check.py $(VENDOR) mplayer

clean:
	rm -rf $(SRC)
	rm -f mplayer

.PHONY: all check clean
