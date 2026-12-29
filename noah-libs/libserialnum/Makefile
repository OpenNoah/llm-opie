# libserialnum.so.1.0.0: serial number and registration data in the flash. np1501/notes/67-system-tools.md
#   make            the library for pages of 4 KB, in 4k/
#   make PAGE=2k    the older one for pages of 2 KB (libserialnum.so.1.0.0.2k of the firmware), in 2k/
# ../libregisternum builds the same source under the other name.
NAME   ?= libserialnum
PAGE   ?= 4k
SRC    ?= .
CRC     = ../libnp1000_test_lib
SONAME  = $(NAME).so.1
APP     = $(PAGE)/$(NAME).so.1.0.0
GROUPS  = $(PAGE)/serialnum
OPT     = -O0 -g -fPIC $(if $(filter 2k,$(PAGE)),-DSERIAL_PAGE_2K)
APPINC  = -I$(SRC) -I$(CRC)
RPATH   =
VENDORQT =
LIBS    = -lstdc++ -lm -lgcc_s -lc
VENDOR ?= $(FIRMWARE)/lib/$(NAME).so.1.0.0$(if $(filter 2k,$(PAGE)),.2k)
include ../../noah-apps/app.mk

$(PAGE)/%.o: $(SRC)/%.c
	@mkdir -p $(PAGE)
	$(TC)gcc $(CFLAGS) $(DEPFLAGS) $(INCPATH) -c $< -o $@
