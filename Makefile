OUTPUT_PRX   := skyrim_indo
TOOLCHAIN    := $(OO_PS4_TOOLCHAIN)
GH_SDK       := $(GOLDHEN_SDK)

PROJDIR      := source
INTDIR       := build
BINDIR       := bin

LIBS         := -lSceLibcInternal -lGoldHEN_Hook -lkernel -lSceSysmodule

CFILES       := $(wildcard $(PROJDIR)/*.c)
OBJS         := $(patsubst $(PROJDIR)/%.c, $(INTDIR)/%.o, $(CFILES))

CC           := clang
LD           := ld.lld

CFLAGS       := -D__FINAL__=1 -D__USE_PRINTF__ --target=x86_64-pc-freebsd12-elf -fPIC -funwind-tables -mstackrealign -O2 -Wall -c \
                -isysroot $(TOOLCHAIN) -isystem $(TOOLCHAIN)/include -I$(GH_SDK)/include
LDFLAGS      := -m elf_x86_64 -pie --script $(TOOLCHAIN)/link.x -e _init --eh-frame-hdr \
                -L$(TOOLCHAIN)/lib -L$(GH_SDK) $(LIBS)

.PHONY: all clean

all: $(BINDIR)/$(OUTPUT_PRX).prx

$(INTDIR):
	mkdir -p $(INTDIR)

$(BINDIR):
	mkdir -p $(BINDIR)

$(INTDIR)/%.o: $(PROJDIR)/%.c | $(INTDIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BINDIR)/$(OUTPUT_PRX).prx: $(OBJS) | $(BINDIR)
	$(LD) $(GH_SDK)/build/crtprx.o $(OBJS) -o $(INTDIR)/$(OUTPUT_PRX).elf $(LDFLAGS)
	$(TOOLCHAIN)/bin/linux/create-fself -in=$(INTDIR)/$(OUTPUT_PRX).elf -out=$(INTDIR)/$(OUTPUT_PRX).oelf --lib=$@ --paid 0x3800000000000011

clean:
	rm -rf $(INTDIR) $(BINDIR)
