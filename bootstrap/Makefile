TARGET = MONOMOON_PSP
OBJS = main.o
INCDIR =
CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LIBS =
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = MONOMOON PSP Port - Bootstrap
PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
