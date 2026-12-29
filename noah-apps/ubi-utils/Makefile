# ubicrcvol and ubiupdatevol-all, from mtd-utils 1.2.0 with the vendor's changes: see README
#   MTDUTILS  the archive mtd-utils-1.2.0.tar.bz2
# Targets: make, make check, make clean
TC       ?= mipsel-linux-
TOP      ?= ../../..
FIRMWARE ?= $(TOP)/np1501/fullrootfs
VENDOR    = $(FIRMWARE)/usr/sbin
MTDUTILS ?=
CFLAGS   ?= -O2 -Wall
SRC       = src
U         = $(SRC)/ubi-utils/new-utils
INC       = -I$(SRC)/include -I$(U)/include -I$(U)/src
PROGS     = ubicrcvol ubiupdatevol-all

all: $(PROGS)

ifeq ($(wildcard $(SRC)/.done),)
ifneq ($(MAKECMDGOALS),clean)
ifeq ($(wildcard $(MTDUTILS)),)
$(error The public source is missing: MTDUTILS=<mtd-utils-1.2.0.tar.bz2> (README says where to get it))
endif
endif
endif

$(SRC)/.done: prepare.sh $(shell find overlay -type f)
	$(if $(MTDUTILS),bash prepare.sh $(SRC) $(MTDUTILS),cp -r overlay/. $(SRC)/)
	touch $@

$(SRC)/%.o: $(SRC)/.done
	$(TC)gcc $(CFLAGS) $(INC) -c $(U)/src/$*.c -o $@

ubicrcvol: $(addprefix $(SRC)/,ubicrcvol.o common.o crc32.o libubi.o)
	$(TC)gcc $(CFLAGS) $^ -o $@

ubiupdatevol-all: $(addprefix $(SRC)/,ubiupdatevol.o common.o libubi.o)
	$(TC)gcc $(CFLAGS) $^ -o $@

# ubicrcvol without its symbols has to be the vendor's file, byte by byte. ubiupdatevol-all is a program for x86 in the
# firmware; only its texts are compared.
check: $(PROGS)
	@for w in ours:ubicrcvol vendor:$(VENDOR)/ubicrcvol; do $(TC)strip -o ubicrcvol.$${w%%:*} $${w#*:}; done
	@cmp ubicrcvol.ours ubicrcvol.vendor && echo "ubicrcvol: identical"
	@for w in ours:ubiupdatevol-all vendor:$(VENDOR)/ubiupdatevol-all; do \
		LC_ALL=C strings -n 8 $${w#*:} | grep ' ' | grep -v 'GNU\|GCC\|^complex' | sed 's/^[^a-z]*\(incorrect\|libubi:\)/\1/; s/^.*\(libubi: error!: cannot read "\)/\1/' | sort -u > texts.$${w%%:*}; done
	@diff texts.vendor texts.ours && echo "ubiupdatevol-all: the same texts"

clean:
	rm -rf $(SRC)
	rm -f $(PROGS) ubicrcvol.ours ubicrcvol.vendor texts.ours texts.vendor

.PHONY: all check clean
