CROSS_COMPILE ?= /root/t113/xtensa-hifi4-gcc/bin/xtensa-hifi4-elf-

AS	  := $(CROSS_COMPILE)gcc -x assembler-with-cpp
CC	  := $(CROSS_COMPILE)gcc
CXX	  := $(CROSS_COMPILE)g++
LD	  := $(CROSS_COMPILE)ld
AR	  := $(CROSS_COMPILE)ar
OC	  := $(CROSS_COMPILE)objcopy
OD	  := $(CROSS_COMPILE)objdump
SIZE  := $(CROSS_COMPILE)size
RE    := $(CROSS_COMPILE)readelf
SP    := $(CROSS_COMPILE)strip
MKDIR := mkdir -p
CP	  := cp -af
RM	  := rm -fr
CD	  := cd
FIND  := find
Q     := @

DEPFLAGS = -MT $@ -MD -MP -MF $(basename $@).d

APP_NAME = dsp
BUILDDIR = ./build
APP := $(BUILDDIR)/$(APP_NAME).elf

IFLAGS := -I ./include
IFLAGS += -I ./arch
IFLAGS += -I ./src
IFLAGS += -I ./kernel/portable
IFLAGS += -I ./include/freertos
IFLAGS += -I ./include/freertos/private
IFLAGS += -I ./openamp
IFLAGS += -I ./openamp/include

DFLAGS := -DXT_BOARD  -DXT_TIMER_INDEX=0 -DXT_USE_SWPRI -DSTANDALONE=1 
DFLAGS += -DXTUTIL_NO_OVERRIDE 
DFLAGS += -DMAIN_HAS_NOARGC
DFLAGS += -DPERFORMANCE_RUN=1 -DITERATIONS=23000

CFLAGS  := -Wa,--longcalls -static -O2  -Wall -mtext-section-literals  -fno-inline-functions
CFLAGS  += -ffunction-sections -fdata-sections  -mlongcalls  $(DFLAGS) $(IFLAGS)
CFLAGS  += -std=c99 -Wextra -Wa,--no-generate-flix -mtarget-align 
CFLAGS  += -Wno-unused-variable -Wno-unused-function -Wno-unknown-pragmas -Wno-unused-parameter
CFLAGS  += -DMETAL_INTERNAL

LDFLAGS := -nostdlib -Wl,--gc-sections -Wl,--defsym=__prefctl_default=0x144 
LDFLAGS += -Wl,--defsym=__memctl_default_post=1
LDFLAGS += -Wl,--abi-windowed
LDFLAGS += -Wl,-Map,$(BUILDDIR)/dsp.map
LDFLAGS += -Wl,--script link.ld

LIBS =  -L ./lib/  -lxtutil  -lhandler-reset -lc -lgloss -lhal -lm -lgcc -lc

APP_SRC := src/main
APP_SRC += src/assert_stub

OPENAMP_SRC := openamp/log
OPENAMP_SRC += openamp/rsc_tab
OPENAMP_SRC += openamp/platform/platform
OPENAMP_SRC += openamp/platform/ipi
OPENAMP_SRC += openamp/platform/shmem_ops
OPENAMP_SRC += openamp/libmetal/init
OPENAMP_SRC += openamp/libmetal/dma
OPENAMP_SRC += openamp/libmetal/irq
OPENAMP_SRC += openamp/libmetal/softirq
OPENAMP_SRC += openamp/libmetal/shmem
OPENAMP_SRC += openamp/libmetal/device
OPENAMP_SRC += openamp/libmetal/io
OPENAMP_SRC += openamp/libmetal/version
OPENAMP_SRC += openamp/libmetal/log
OPENAMP_SRC += openamp/libmetal/system/generic/init
OPENAMP_SRC += openamp/libmetal/system/generic/condition
OPENAMP_SRC += openamp/libmetal/system/generic/time
OPENAMP_SRC += openamp/libmetal/system/generic/irq
OPENAMP_SRC += openamp/libmetal/system/generic/shmem
OPENAMP_SRC += openamp/libmetal/system/generic/device
OPENAMP_SRC += openamp/libmetal/system/generic/io
OPENAMP_SRC += openamp/libmetal/system/generic/sunxi/sys
OPENAMP_SRC += openamp/open-amp/version
OPENAMP_SRC += openamp/open-amp/virtio/virtio
OPENAMP_SRC += openamp/open-amp/virtio/virtqueue
OPENAMP_SRC += openamp/open-amp/remoteproc/elf_loader
OPENAMP_SRC += openamp/open-amp/remoteproc/rsc_table_parser
OPENAMP_SRC += openamp/open-amp/remoteproc/remoteproc
OPENAMP_SRC += openamp/open-amp/remoteproc/remoteproc_virtio
OPENAMP_SRC += openamp/open-amp/rpmsg/rpmsg
OPENAMP_SRC += openamp/open-amp/rpmsg/rpmsg_virtio
OPENAMP_SRC += openamp/open-amp/service/rpmsg/rpc/rpmsg_rpc_client
OPENAMP_SRC += openamp/open-amp/service/rpmsg/rpc/rpmsg_rpc_server
OPENAMP_SRC += openamp/open-amp/proxy/rpmsg_retarget

STARTUP_SRC += arch/crt1
STARTUP_SRC += arch/intlevel-set
STARTUP_SRC += arch/board-init
STARTUP_SRC += arch/rtos-help

KERNEL_SRC := kernel/FreeRTOS/event_groups
KERNEL_SRC += kernel/FreeRTOS/list
KERNEL_SRC += kernel/FreeRTOS/queue
KERNEL_SRC += kernel/FreeRTOS/stream_buffer
KERNEL_SRC += kernel/FreeRTOS/tasks
KERNEL_SRC += kernel/FreeRTOS/timers
KERNEL_SRC += kernel/MemMang/heap_4
KERNEL_SRC += kernel/portable/nmi-handler
KERNEL_SRC += kernel/portable/port
KERNEL_SRC += kernel/portable/portasm
KERNEL_SRC += kernel/portable/portclib
KERNEL_SRC += kernel/portable/xtensa_init
KERNEL_SRC += kernel/portable/xtensa_context
KERNEL_SRC += kernel/portable/xtensa_intr
KERNEL_SRC += kernel/portable/xtensa_intr_asm
KERNEL_SRC += kernel/portable/xtensa_overlay_os_hook
KERNEL_SRC += kernel/portable/xtensa_vectors

SRC := $(APP_SRC)
SRC += $(STARTUP_SRC)
SRC += $(KERNEL_SRC)
SRC += $(OPENAMP_SRC)

LIB_PIECES = $(SRC)

LIB_OBJS = $(LIB_PIECES:%=$(BUILDDIR)/%.o)
LIB_DEPS = $(LIB_PIECES:%=$(BUILDDIR)/%.d)
LIB_OBJS += lib/crti.o
LIB_OBJS += lib/crtbegin.o
LIB_OBJS += lib/crtend.o
LIB_OBJS += lib/crtn.o

all: clean builddir $(APP)

builddir:
	$(Q)$(MKDIR) $(BUILDDIR)
	$(Q)$(MKDIR) $(BUILDDIR)/src
	$(Q)$(MKDIR) $(BUILDDIR)/arch
	$(Q)$(MKDIR) $(BUILDDIR)/kernel/FreeRTOS
	$(Q)$(MKDIR) $(BUILDDIR)/kernel/portable
	$(Q)$(MKDIR) $(BUILDDIR)/kernel/MemMang
	$(Q)$(MKDIR) $(BUILDDIR)/application
	$(Q)$(MKDIR) $(BUILDDIR)/output
	$(Q)$(MKDIR) $(BUILDDIR)/openamp
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/platform
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/libmetal
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/libmetal/system
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/libmetal/system/generic
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/libmetal/system/generic/sunxi
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/virtio
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/remoteproc
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/rpmsg
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/service
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/service/rpmsg
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/service/rpmsg/rpc
	$(Q)$(MKDIR) $(BUILDDIR)/openamp/open-amp/proxy

$(APP): $(LIB_OBJS) 
	$(Q)echo [LD] LINKING $@
	$(Q)$(CC) $(CFLAGS) $(LDFLAGS) $(LIB_OBJS) $(LIBS) -o $(APP)
	$(Q)echo [SP] STRIP $@
	$(Q)$(SP) -s $(APP)
	$(Q)echo [OD] OBJDUMP $@
	$(Q)$(OD) -D $(APP) > $(BUILDDIR)/$(APP_NAME).dis
	$(Q)echo [RE] READELF $@
	$(Q)$(RE) -a $(APP) > $(BUILDDIR)/$(APP_NAME).readelf
	$(Q)echo -e '\033[0;31;1m'
	$(Q)$(SIZE) $(APP)
	$(Q)echo -e '\033[0;32;1m'
	$(Q)echo Build $(APP) Successful
	$(Q)echo -e '\033[0m'

$(BUILDDIR)/%.o: %.S
	$(Q)echo [AS] $<
	$(Q)$(MKDIR) $(dir $@)
	$(Q)$(CC) -c $(CFLAGS) -o $@ $<

$(BUILDDIR)/%.o: %.c
	$(Q)echo [CC] $<
	$(Q)$(MKDIR) $(dir $@)
	$(Q)$(CC) -c $(CFLAGS) -o $@ $<
	
clean:
	$(Q)rm -rf $(BUILDDIR)
