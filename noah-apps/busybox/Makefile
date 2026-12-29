# busybox 1.10.3 with the vendor's change: see README
#   BUSYBOX   the archive busybox-1.10.3.tar.bz2
#   HDR       a directory with an older linux/if_link.h (only for `make check`, see README)
#   STAMP     the build time in the version texts
# Targets: make, make check, make fd F=symbol, make clean
TC       ?= mipsel-linux-
TOP      ?= ../../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
VENDOR    = $(FIRMWARE)/bin/busybox
SCRIPTS   = $(TOP)/np1501/scripts
BUSYBOX  ?=
HDR      ?=
STAMP    ?= 2008-08-26 09:15:05 HKT
JOBS     ?= 6
SRC       = src
# The tools of the build are C of 2008. ARCH only chooses the flags.
KMAKE     = env -u MAKEFLAGS -u MAKELEVEL -u MAKEOVERRIDES $(if $(HDR),CFLAGS="-I$(abspath $(HDR))") $(MAKE) -C $(SRC) ARCH=mips \
	    CROSS_COMPILE=$(TC) HOSTCFLAGS="-O1 -w -std=gnu89 -fcommon" SKIP_STRIP=y

all: busybox

ifeq ($(wildcard $(SRC)/.config),)
ifneq ($(MAKECMDGOALS),clean)
ifeq ($(wildcard $(BUSYBOX)),)
$(error The public source is missing: BUSYBOX=<busybox-1.10.3.tar.bz2> (README says where to get it))
endif
endif
endif

$(SRC)/.config: prepare.sh config
	bash prepare.sh $(SRC) $(BUSYBOX)

busybox: $(SRC)/.config $(shell find overlay -type f)
	cp -r overlay/. $(SRC)/
	yes "" | $(KMAKE) oldconfig > /dev/null
	sed -i 's/^#define AUTOCONF_TIMESTAMP.*/#define AUTOCONF_TIMESTAMP "$(STAMP)"/' $(SRC)/include/autoconf.h
	$(KMAKE) -j$(JOBS) busybox
	cp $(SRC)/busybox $@

# lists of one kind of names, vendor's against ours: silent means equal
check: busybox
	@for w in ours:busybox vendor:$(VENDOR); do n=$${w%%:*}; x=$${w#*:}; \
		readelf -dW $$x | grep -E 'NEEDED' | sed 's/.*\[//' > needed.$$n; \
		readelf -W --dyn-syms $$x | awk 'NR>3 && $$7=="UND" && $$8!="" {print $$8}' | sort -u > imports.$$n; \
		readelf -W --dyn-syms $$x | awk 'NR>3 && $$7!="UND" && $$5!="LOCAL" {print $$2, $$3, $$4, $$8}' | sort -u > exports.$$n; done
	@for k in needed imports exports; do diff $$k.vendor $$k.ours > $$k.diff && echo "$$k: identical" || { echo "$$k: DIFFERENT"; cat $$k.diff; }; done
	@python3 $(SCRIPTS)/ncmp.py $(VENDOR) busybox > busybox.ncmp 2>/dev/null; head -1 busybox.ncmp

fd:
	@FD_STRICT=1 FD_DATA=1 bash $(SCRIPTS)/fdiff.sh $(VENDOR) busybox '$(F)'

clean:
	rm -rf $(SRC)
	rm -f busybox busybox.ncmp needed.* imports.* exports.*

.PHONY: all check fd clean
