# libTTS.so reconstruction (NP1501, JZ4740, MIPS o32, gcc 4.1.2): the vendor's glue
# layer (TTS_* API, AiTTS instance and thread, iTTS platform layer, text tagging); the
# speech engine (iFlytek AiSound, ivTTS_*) is not part of the source.
#
#   make                  build libTTS.so with ENGINE=vendor (default) or ENGINE=none
#   make check            compare NEEDED, RPATH, exports and imports with the vendor library
#   make sweep            strict fdiff of every glue function against the vendor
#   make fd F=sym         strict fdiff of one function
#
# ENGINE=vendor  links the ivTTS_* entry points from libTTSengine.so, a renamed copy of
#                the vendor libTTS.so taken from the rootfs (never committed; install it
#                next to libTTS.so). Our libTTS.so comes first in the lookup order, so
#                its TTS_*/AiTTS_* definitions are the ones used, also by the copy.
# ENGINE=none    links ivtts_none.c: every engine entry point fails, TTS_Init succeeds
#                and nothing is spoken.
#
# The library is C (gcc): hiTTS and pMap are common symbols, which C++ never emits.
# Linked with g++ like the other vendor libraries (NEEDED includes libqpe, libqte and
# libstdc++ although nothing is imported from them). No SONAME; the RPATH names the
# vendor's SDK directory.

TC       ?= mipsel-linux-
ROOT     ?= ../../../np1501/fullrootfs
LIBDIR   ?= $(ROOT)/mnt/ProgFS/QtPalmtop/lib
SYSLIB   ?= $(ROOT)/lib
USRLIB   ?= $(ROOT)/usr/lib
QTDIR    ?= ../../../qt-2.3.10
# -fno-unit-at-a-time: the vendor's functions (and .rodata) are in source order in every
# glue object, which gcc 4.1's default unit-at-a-time mode cannot produce (e.g. in
# dictmmap.o no definition order emits _UnmapDict last). The mode also changes code
# generation in functions that do not otherwise differ.
# ttschar.o is the exception: the vendor keeps its two never-written `static const char *`
# variables in .data.rel.ro (and loads them through memory), which only unit-at-a-time
# mode does; its function order and code are the same in both modes.
CFLAGS   ?= -O2 -fPIC -w -fno-unit-at-a-time
CFLAGS_ttschar ?= -O2 -fPIC -w
RPATH    ?= /home/1500/source/np1500_sdk/qt-2.3.10/lib
VENDOR   ?= $(LIBDIR)/libTTS.so
FDIFF    ?= ../../../np1501/scripts/fdiff.sh
ENGINE   ?= vendor

TARGET = libTTS.so
GROUPS = ttstag ittsplat aitts ttschar tts dictmmap
OBJS   = $(addsuffix .o,$(GROUPS))
LIBS   = -lpthread -lqpe -lqte -lstdc++ -lm -lgcc_s -lc

ifeq ($(ENGINE),vendor)
ENGINE_OBJS =
ENGINE_LIBS = -L. -lTTSengine
ENGINE_DEPS = libTTSengine.so
else ifeq ($(ENGINE),none)
ENGINE_OBJS = ivtts_none.o
ENGINE_LIBS =
ENGINE_DEPS =
else
$(error ENGINE must be vendor or none)
endif

# The glue's functions (the vendor's .pdr entries below the first engine function).
GLUE_END = 0x13c10

all: $(TARGET)

%.o: %.c $(wildcard *.h)
	$(TC)gcc $(or $(CFLAGS_$*),$(CFLAGS)) -c $< -o $@

libTTSengine.so: $(VENDOR)
	cp $(VENDOR) $@

$(TARGET): $(OBJS) $(ENGINE_OBJS) $(ENGINE_DEPS) .engine-$(ENGINE)
	$(TC)g++ -shared -nodefaultlibs -o $@ $(OBJS) $(ENGINE_OBJS) -Wl,--no-as-needed \
		-Wl,-rpath,$(RPATH) $(ENGINE_LIBS) -L$(LIBDIR) -L$(SYSLIB) -L$(USRLIB) \
		-L$(QTDIR)/lib $(LIBS)

.engine-$(ENGINE):
	rm -f .engine-*
	touch $@

# The engine is not ours, so check compares everything else:
#  - exports: the engine's (SYM*, ivTTS_* except the glue's GetAttrs/SetAttrs) are left
#    out on both sides;
#  - ENGINE=vendor: NEEDED gains libTTSengine.so and the imports gain the six engine
#    entry points the glue calls; both are listed and then left out.
ENGINE_CALLS = ivTTS_CreateG ivTTS_Destroy ivTTS_Exit ivTTS_GetParam ivTTS_Run ivTTS_SetParam

check: $(TARGET)
	@$(TC)readelf --version > /dev/null && $(TC)nm --version > /dev/null
	@$(TC)readelf -d $(TARGET) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.ours.all
	@$(TC)readelf -d $(VENDOR) | grep -E 'NEEDED|SONAME|RPATH' | sed 's/.*(//' > needed.vendor
	@if [ $(ENGINE) = vendor ]; then grep 'libTTSengine.so' needed.ours.all | sed 's/^/ENGINE=vendor adds: /'; fi
	@grep -v '\[libTTSengine.so\]' needed.ours.all > needed.ours
	@diff needed.vendor needed.ours && echo "NEEDED/SONAME/RPATH: identical"
	@$(TC)nm -D --defined-only $(VENDOR) | awk '{print $$2, $$3}' | sort -k2 > exports.vendor
	@$(TC)nm -D --defined-only $(TARGET) | awk '{print $$2, $$3}' | sort -k2 > exports.ours
	@grep -v -E ' (SYM[0-9A-F]|ivTTS_(GetParam|SetParam|Destroy|CreateG|GetData|Exit|Run|SynthStart|SynthText|GetVersion)$$)' \
		exports.vendor > exports.vendor-glue
	@grep -v -E ' (SYM[0-9A-F]|ivTTS_(GetParam|SetParam|Destroy|CreateG|GetData|Exit|Run|SynthStart|SynthText|GetVersion)$$)' \
		exports.ours > exports.ours-glue
	@diff exports.vendor-glue exports.ours-glue && echo "exports (without the engine's): identical"
	@$(TC)nm -D -u $(TARGET) | awk '{print $$NF}' | sort -u > imports.ours.all
	@$(TC)nm -D -u $(VENDOR) | awk '{print $$NF}' | sort -u > imports.vendor
	@if [ $(ENGINE) = vendor ]; then echo "ENGINE=vendor imports: $$(printf '%s\n' $(ENGINE_CALLS) | grep -xF -f - imports.ours.all | tr '\n' ' ')"; fi
	@printf '%s\n' $(ENGINE_CALLS) | grep -vxF -f - imports.ours.all > imports.ours
	@diff imports.vendor imports.ours && echo "imports: identical"

sweep: $(TARGET)
	@n=0; t=0; for s in $$($(TC)nm -D --defined-only $(VENDOR) | awk '($$2=="T"||$$2=="W") && $$3!="_init" && $$3!="_fini" && $$3!="_ftext" && strtonum("0x"$$1) < $(GLUE_END) {print $$3}'); do \
		t=$$((t+1)); d=$$(FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $$s 2>&1 | grep -c '^[<>]'); \
		[ $$d = 0 ] && n=$$((n+1)) || echo "$$d $$s"; done; echo "identical: $$n / $$t"

fd: $(TARGET)
	FD_STRICT=1 FD_DATA=1 bash $(FDIFF) $(VENDOR) $(TARGET) $(F)

clean:
	rm -f $(OBJS) ivtts_none.o $(TARGET) libTTSengine.so .engine-* needed.* exports.* imports.*

.PHONY: all check sweep fd clean
