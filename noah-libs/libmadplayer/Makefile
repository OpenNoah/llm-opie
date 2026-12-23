# libmadplayer.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2).
#
# Sources:
#   mad/       libmad 0.15.1b (upstream, COPYING/COPYRIGHT/CREDITS alongside)
#   id3tag/    libid3tag 0.15.1b (upstream)
#   madplay/   madplay 0.15.2b front end (upstream; madplay.c main() is built as
#              madplayer, which the vendor exports)
#   mp3wrap.c  the vendor's thread-based player wrapper (vendor code, RE)
#
# Needs the NP1501 MIPS toolchain on PATH (mipsel-linux-gcc 4.1.2), or set TC to its
# prefix. There is no SONAME (the vendor has none) and the link uses only libm and libc
# (NEEDED: libm.so.6 libc.so.6). pthread_* and sem_* are left undefined and resolve
# from the global scope at run time (qpe provides them).
#
#   make                 build libmadplayer.so
#   make check VENDOR=p  compare exports, NEEDED and imports with the vendor library
#                        (without gcc 3.3.1, memcmp is left out of the vendor's imports: libid3tag was built
#                        by gcc 3.3.1, which folds strcmp() against 4-letter frame-ID constants
#                        into memcmp(id, "XXXX", 5) -- 12 sites, e.g. "COMM" in id3tag/tag.c,
#                        "TYER"/"YTYE" in id3tag/compat.c. gcc 4.1.2 keeps the strcmp calls.
#                        Same behaviour.)

TC       ?= mipsel-linux-
CC       := $(TC)gcc
READELF  := $(TC)readelf
VENDOR   ?=

# Compilers and optimisation per family. The vendor's libmad and libid3tag objects come from
# gcc 3.3.1 (their .comment says so), the rest from 4.1.2. np1501/scripts/build-gcc331.sh builds
# that compiler; with it both families match the vendor exactly. Without it (or OLDCC=) gcc 4.1.2
# compiles them: same behaviour, other code. libmad: the options are its configure's expansion of
# -O for mips*-*, libid3tag: -O2. madplay (incl. madplayer): gcc 4.1.2 at -O0.
OLDCC    ?= $(wildcard ../../../build/gcc331/mipsel-linux-gcc331)
OLDCC_   := $(if $(OLDCC),$(abspath $(OLDCC)),$(CC))
MAD_OPT  ?= -O $(if $(OLDCC),-fforce-mem) -fthread-jumps -fcse-follow-jumps -fcse-skip-blocks \
            -fexpensive-optimizations -fregmove -fschedule-insns2 \
            -fstrength-reduce -finline-functions -fforce-addr
ID3_OPT  ?= -O2
MP_OPT   ?= -O0

MAD_CFLAGS = $(MAD_OPT) -fPIC -DHAVE_CONFIG_H -DNDEBUG -DFPM_MIPS \
             -DASO_INTERLEAVE2 -DASO_ZEROCHECK -Imad
ID3_CFLAGS = $(ID3_OPT) -fPIC -DHAVE_CONFIG_H -I.
MP_CFLAGS  = $(MP_OPT) -fPIC -DHAVE_CONFIG_H -DDEBUG -DAUDIO_DEFAULT=audio_oss \
             -Dmain=madplayer -DMP3WRAP_IN_PLAYER -I. -Imad -Iid3tag -Imadplay
CFLAGS_B   = -O -fPIC

# In the vendor's link order: madplay, the wrapper's unit, libmad, libid3tag.
MP_SRC  = madplay version resample filter tag crc rgain player audio audio_aiff \
          audio_cdda audio_hex audio_null audio_raw audio_snd audio_wave audio_oss
MAD_SRC = version fixed bit timer stream frame decoder layer12 layer3 huffman synth
ID3_SRC = version ucs4 latin1 utf16 utf8 field genre frame util tag file parse \
          render frametype compat crc debug

MAD_OBJ = $(addprefix mad/,$(addsuffix .o,$(MAD_SRC)))
ID3_OBJ = $(addprefix id3tag/,$(addsuffix .o,$(ID3_SRC)))
MP_OBJ  = $(addprefix madplay/,$(addsuffix .o,$(MP_SRC)))
WRAP_OBJ = mp3wrap.o
OBJS    = $(MP_OBJ) $(WRAP_OBJ) $(MAD_OBJ) $(ID3_OBJ)

all: libmadplayer.so

mad/%.o: mad/%.c
	$(OLDCC_) $(MAD_CFLAGS) -c $< -o $@

# In its directory: assert() prints __FILE__, "tag.c" in the vendor's.
id3tag/%.o: id3tag/%.c
	cd id3tag && $(OLDCC_) $(ID3_CFLAGS) -c $*.c -o $*.o

madplay/%.o: madplay/%.c
	$(CC) $(MP_CFLAGS) -c $< -o $@

# The wrapper includes madplay's player.h, so it takes the same feature macros as madplay
# (HAVE_MMAP/USE_MMAP are needed for struct input's fdm member; see madplay/config.h).
WRAP_OPT ?= -O0
WRAP_CFLAGS = $(WRAP_OPT) -fPIC -DHAVE_CONFIG_H -DHAVE_MMAP -DUSE_MMAP -DDEBUG \
              -DAUDIO_DEFAULT=audio_oss -DMP3WRAP_IN_PLAYER -Imad -Imadplay -Iid3tag

madplay/player.o: mp3wrap.c mp3wrap.h

mp3wrap.o: mp3wrap.c mp3wrap.h
	$(CC) $(WRAP_CFLAGS) -c $< -o $@

libmadplayer.so: $(OBJS)
	$(CC) -shared -nodefaultlibs -o $@ $(OBJS) -lm -lc

check: libmadplayer.so
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@test -n "$(VENDOR)" || { echo "usage: make check VENDOR=<libmadplayer.so>"; exit 1; }
	@$(READELF) -d libmadplayer.so | grep NEEDED | sed 's/.*\[//;s/\]//' > needed.ours
	@$(READELF) -d $(VENDOR) | grep NEEDED | sed 's/.*\[//;s/\]//' > needed.vendor
	@diff needed.vendor needed.ours && echo "NEEDED: identical ($$(wc -l < needed.ours) entries)"
	@$(READELF) -DWs libmadplayer.so | awk 'NF>=8 && $$(NF-1)!="UND" && ($$(NF-4)=="FUNC" || $$(NF-4)=="OBJECT") {print $$NF}' | sort > exports.ours
	@$(READELF) -DWs $(VENDOR) | awk 'NF>=8 && $$(NF-1)!="UND" && ($$(NF-4)=="FUNC" || $$(NF-4)=="OBJECT") {print $$NF}' | sort > exports.vendor
	@diff exports.vendor exports.ours && echo "exports: identical ($$(wc -l < exports.ours) FUNC+OBJECT)"
	@$(READELF) -DWs libmadplayer.so | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u > imports.ours
	@$(READELF) -DWs $(VENDOR) | awk 'NR>2 && $$8=="UND" && $$9!="" {print $$9}' | sort -u $(if $(OLDCC),,| grep -vx memcmp) > imports.vendor
	@diff imports.vendor imports.ours && echo "imports: identical"

clean:
	rm -f $(OBJS) libmadplayer.so needed.ours needed.vendor exports.ours exports.vendor imports.ours imports.vendor

.PHONY: all check clean
