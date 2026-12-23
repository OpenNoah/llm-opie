# vendorpaths.mk: opt-in build of bin/qpe with the vendor's build-tree paths, for
# comparisons (see library/vendorpaths.mk, which explains it).
#
#   make -C core/launcher -f vendorpaths.mk PLATFORM=x86-linux QTDIR=... OPIEDIR=...
#
# The default build does not read this file. Rebuild fully when switching.

VENDORNP  = /home/np1500/source
VENDORLOG = /home/log/gui/np1500/source

# Units whose qvaluelist.h string is the /home/np1500 tree's, and the others.
VENDORNP_OBJS  = documentlist screensaver
VENDORLOG_OBJS = applauncher qcopbridge

ifeq ($(VENDORNS),)
GOALS := $(or $(MAKECMDGOALS),all)
.PHONY: $(GOALS)
$(firstword $(GOALS)):
	bwrap --dev-bind / / --tmpfs /home \
		$(foreach d,$(wildcard /home/*),--bind $(d) $(d)) \
		--bind $(abspath $(QTDIR)) $(VENDORNP)/qt-2.3.10 \
		--bind $(abspath $(QTDIR)) $(VENDORLOG)/qt-2.3.10 \
		$(MAKE) -f vendorpaths.mk VENDORNS=1 $(GOALS)
$(wordlist 2,$(words $(GOALS)),$(GOALS)):
	@:
else
include Makefile

$(patsubst %,.obj/$(PLATFORM)/%.o,$(VENDORNP_OBJS)): override QTDIR = $(VENDORNP)/qt-2.3.10
$(patsubst %,.obj/$(PLATFORM)/%.o,$(VENDORLOG_OBJS)): override QTDIR = $(VENDORLOG)/qt-2.3.10

LFLAGS = $(LFLAGS_EXTRA) -Wl,-rpath-link,$(OPIEDIR)/lib -Wl,-rpath,$(VENDORNP)/qt-2.3.10/lib
endif
