ifeq ($(OS), Windows_NT)
	RM = -rm -f
	SLASH = \\
	SWALLOW_OUTPUT = >nul 2>nul
else
	RM = -rm -f
	SLASH = /
	SWALLOW_OUTPUT =
endif

ECO_TOOLCHAIN ?= $(abspath ../../../..)
ECO_FRAMEWORK ?= $(abspath ../../../../Eco.Framework)

INCLUDES = \
-I ..$(SLASH)..$(SLASH)..$(SLASH)HeaderFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)SharedFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.Mutex1Lab$(SLASH)SharedFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.Semaphore1Lab$(SLASH)SharedFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.TaskScheduler1Lab$(SLASH)SharedFiles \
-I ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.MemoryManager1Lab$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.IPCC.Mailbox1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.VFB1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.Core1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.InterfaceBus1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.Timer1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.InterruptController1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.TaskScheduler1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.MemoryManager1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.FileSystemManagement1$(SLASH)SharedFiles \
-I $(ECO_FRAMEWORK)$(SLASH)Eco.String1$(SLASH)SharedFiles

LIB = \
-L ..$(SLASH)..$(SLASH)..$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.Mutex1Lab$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.Semaphore1Lab$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.TaskScheduler1Lab$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L ..$(SLASH)..$(SLASH)..$(SLASH)..$(SLASH)Eco.MemoryManager1Lab$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.IPCC.Mailbox1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.VFB1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.Timer1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.InterruptController1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.InterfaceBus1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.TaskScheduler1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.FileSystemManagement1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.MemoryManager1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease \
-L $(ECO_FRAMEWORK)$(SLASH)Eco.String1$(SLASH)BuildFiles$(SLASH)EcoOS$(SLASH)arm64-v8a$(SLASH)StaticRelease

CFLAGS = -Wall -std=gnu89 -Wno-missing-braces -march=armv8-a+simd -mtune=cortex-a53 -mstrict-align -fno-tree-loop-vectorize -fno-tree-slp-vectorize -DECO_LIB -DECO_OS -DECO_AARCH64 -DECO_BCM283X -DUGUID_UTILITY $(INCLUDES)
LDFLAGS = -nostartfiles -ffreestanding -fno-asynchronous-unwind-tables -fomit-frame-pointer
LINKERFLAGS = -Wl,-Map,kernel.map
ASMFLAGS = -nostartfiles -ffreestanding -fno-asynchronous-unwind-tables -fomit-frame-pointer -Wa,-a>list.txt

IMGFILE = kernel8.img
ARMGNU = $(ECO_TOOLCHAIN)$(SLASH)xpack-aarch64-none-elf-gcc-13.2.1-1.1$(SLASH)bin$(SLASH)
LINKERFILE = startup.ld
PISTART = ..$(SLASH)..$(SLASH)..$(SLASH)SourceFiles$(SLASH)entry.S
SOURCE = ..$(SLASH)..$(SLASH)..$(SLASH)SourceFiles$(SLASH)MySimpleEcoOS.c

LIBFLAGS = -static $(LIB) \
	-l0000000000000000000000004D656D31 \
	-lF10BC39A4F2143CF8A1E104650A2C302 \
	-l902ABA722D34417BB714322CC761620F \
	-l939B1DCDB6404F7D9C072291AF252188 \
	-l00000000000000000000000042757331 \
	-l81589BFED0B84B1194524BEE623E1838 \
	-l8DB93F3DF5B947D4A67F7C100B569723 \
	-l2F48BBCBE4884CC08ECFC45990017215 \
	-l0741985B8FD0476C867CAE177CD26E7C \
	-lc -lm -lgcc

LIST = kernel.list
MAP = kernel.map
OBJDIR := build
C_FILES := $(filter-out $(SOURCE), $(wildcard *.c))
OBJ_C := $(patsubst %.c,$(OBJDIR)/%.o,$(notdir $(C_FILES)))

.PHONY: all Pi3-64 clean run

all: Pi3-64

Pi3-64: $(LIST)

$(OBJDIR):
	mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: %.c | $(OBJDIR)
	$(ARMGNU)aarch64-none-elf-gcc $(CFLAGS) $(ASMFLAGS) $(LDFLAGS) -c $< -o $@

kernel.elf: $(OBJ_C) $(SOURCE) $(PISTART)
	$(ARMGNU)aarch64-none-elf-gcc $(CFLAGS) $(LDFLAGS) $(LINKERFLAGS) -Wl,-T,$(LINKERFILE) $(OBJ_C) -o $@ $(SOURCE) $(PISTART) $(LIBFLAGS)

$(LIST): kernel.elf
	$(ARMGNU)aarch64-none-elf-objdump -d kernel.elf > $(LIST)
	$(ARMGNU)aarch64-none-elf-objcopy kernel.elf -O binary $(IMGFILE)
	$(ARMGNU)aarch64-none-elf-nm -n kernel.elf > $(MAP)

run: $(LIST)
	qemu-system-aarch64 -M raspi3b -kernel $(IMGFILE) -serial stdio -d guest_errors,unimp -D qemu.log -trace enable=2835_mbox* -display cocoa

clean:
	$(RM) $(MAP) $(SWALLOW_OUTPUT)
	$(RM) kernel.elf $(IMGFILE) $(LIST) list.txt $(SWALLOW_OUTPUT)
	$(RM) $(OBJDIR)$(SLASH)*.o $(OBJDIR)$(SLASH)*.s $(SWALLOW_OUTPUT)
	@echo CLEAN COMPLETED