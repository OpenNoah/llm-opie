# The vendor's small tools of the root file system, in C. np1501/notes/67-system-tools.md
#   make            all of them
#   make T=np1kill [check]
#                   one: np1kill, np1kill.old, mmc_fat_check, flushcache, extfun, catchscreen
TOOLS = np1kill np1kill.old mmc_fat_check flushcache extfun catchscreen

ifeq ($(T),)
all check:
	@for t in $(TOOLS); do echo "== $$t"; $(MAKE) --no-print-directory T=$$t $@ || exit 1; done
clean:
	rm -f *.o *.d $(TOOLS) needed.* imports.* exports.* .paths-*
.PHONY: all check clean
else

APP    = $(T)
GROUPS = $(or $(SRC_$(T)),$(T))
OPT    = -O0
RPATH  =
VENDORQT =
LIBS   = $(LIBS_$(T)) -lc
LINK   = $(TC)gcc
DIR   ?= $(or $(DIR_$(T)),sbin)
VENDOR = $(FIRMWARE)/$(DIR)/$(T)

SRC_mmc_fat_check = mmc_fat_check-2.6
DIR_np1kill       = bin
DIR_np1kill.old   = bin
DIR_catchscreen   = usr/sbin
LIBS_extfun       = -lserialnum
LIBS_catchscreen  = -ljpeg
APPINC            = -I$(ROOT)/noah-libs/libserialnum

include ../app.mk

np1kill.old.o: np1kill.c
	$(TC)gcc $(CFLAGS) -DNP1KILL_OLD $(DEPFLAGS) $(INCPATH) -c $< -o $@
endif
