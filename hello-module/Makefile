
ifneq ($(KERNELRELEASE),)

obj-m := hello.o
ccflags-y += -g

else

KDIR ?= $(HOME)/repos/linux-stable
ARCH ?= arm

default:
	$(MAKE) -C $(KDIR) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE="$(CROSS_COMPILE)" modules
	cp hello.ko hello.ko.unstripped
	$(CROSS_COMPILE)strip -g hello.ko

clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE="$(CROSS_COMPILE)" clean

%.s %.i: %.c
	$(MAKE) -C $(KDIR) M=$(CURDIR) ARCH=$(ARCH) CROSS_COMPILE="$(CROSS_COMPILE)" $@

endif
