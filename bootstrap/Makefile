TARGET = MONOMOON_PSP
OBJS = main.o port/gameplay/player_motion.o port/gameplay/collision_world.o port/gameplay/slope_collision.o port/gameplay/player_simulation.o
INCDIR = port/gameplay
CFLAGS = -O2 -G0 -Wall -Wextra
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LIBS = -lm
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = MONOMOON PSP Physics Harness
PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
