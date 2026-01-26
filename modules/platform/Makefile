obj-m += legacy_device.o
obj-m += legacy_driver.o
obj-m += dt_driver.o

PWD := $(shell pwd)

KDIR := $(PWD)/../../../../linux-6.18.5

ARCH := riscv

LFS := /mnt/lfs

TOOLS := $(LFS)/tools

CROSS_COMPILE := $(TOOLS)/bin/riscv64-unknown-linux-gnu-

all:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) CROSS_COMPILE=$(CROSS_COMPILE) modules
clean:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=$(ARCH) clean
