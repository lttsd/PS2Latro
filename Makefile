EE_BIN = balatro.elf
IRX_LIST = iomanX fileXio usbd bdm bdmfs_fatfs usbmass_bd audsrv
IRX_SRC = $(IRX_LIST:%=src/irx/%_irx.c)
ICON_LIST = card_icn icon_sys
ICON_SRC = src/irx/card_icn.c src/irx/icon_sys.c
EE_OBJS = src/main.o $(IRX_SRC:.c=.o) $(ICON_SRC:.c=.o)
EE_CFLAGS = -O2 -G0 -Wall -Wno-unused-label -Wno-unused-function -Wno-unused-variable
EE_LDFLAGS += -L$(GSKIT)/lib -L$(PS2SDK)/ports/lib
EE_LIBS = -lgskit -ldmakit -lpad -laudsrv -lmc -lfileXio -lpatches -lm -lc
EE_INCS += -I$(PS2SDK)/ports/include -I$(GSKIT)/include

all: $(EE_BIN)

src/irx/%_irx.c: $(PS2SDK)/iop/irx/%.irx
	mkdir -p src/irx
	bin2c $< $@ $*_irx

src/irx/card_icn.c: assets/card.icn
	mkdir -p src/irx
	bin2c $< $@ card_icn

src/irx/icon_sys.c: assets/icon.sys
	mkdir -p src/irx
	bin2c $< $@ icon_sys

clean:
	rm -f $(EE_BIN) src/*.o src/irx/*

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
