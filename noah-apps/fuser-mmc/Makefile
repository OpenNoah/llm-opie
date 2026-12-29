# fuser of psmisc 22.6, unchanged: see README
#   PSMISC    the archive psmisc_22.6.orig.tar.gz
# Targets: make, make check, make clean
TC       ?= mipsel-linux-
TOP      ?= ../../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
VENDOR    = $(FIRMWARE)/bin/fuser-mmc
SCRIPTS   = $(TOP)/np1501/scripts
PSMISC   ?=
SRC       = src
SUM       = $(shell sed -n 's/^ *sha256 *//p' README)

all: fuser-mmc

ifeq ($(wildcard $(SRC)/Makefile),)
ifneq ($(MAKECMDGOALS),clean)
ifeq ($(wildcard $(PSMISC)),)
$(error The public source is missing: PSMISC=<psmisc_22.6.orig.tar.gz> (README says where to get it))
endif
endif
endif

# The two answers are for tests that configure cannot run for another machine
$(SRC)/Makefile:
	echo "$(SUM)  $(PSMISC)" | sha256sum -c --quiet -
	rm -rf $(SRC); mkdir $(SRC)
	tar xzf $(PSMISC) -C $(SRC) --strip-components=1
	cd $(SRC) && ac_cv_func_malloc_0_nonnull=yes ac_cv_func_realloc_0_nonnull=yes ./configure --host=mipsel-linux \
		--build=i686-linux CC=$(TC)gcc CFLAGS="-O2" > configure.out

fuser-mmc: $(SRC)/Makefile signames.h
	cp signames.h $(SRC)/src/
	$(MAKE) -C $(SRC)/src fuser
	cp $(SRC)/src/fuser $@

check: fuser-mmc
	@for w in ours:fuser-mmc vendor:$(VENDOR); do $(TC)strip -o fuser-mmc.$${w%%:*} $${w#*:}; \
		$(TC)objcopy -O binary -j .text fuser-mmc.$${w%%:*} text.$${w%%:*}; $(TC)objcopy -O binary -j .rodata fuser-mmc.$${w%%:*} rodata.$${w%%:*}; done
	@for k in text rodata; do echo "$$k: $$(cmp -l $$k.vendor $$k.ours | wc -l) of $$(stat -c %s $$k.vendor) bytes differ"; done

clean:
	rm -rf $(SRC)
	rm -f fuser-mmc fuser-mmc.ours fuser-mmc.vendor text.* rodata.*

.PHONY: all check clean
