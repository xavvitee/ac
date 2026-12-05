ifneq ($(KERNELRELEASE),)
obj-m := hello.o
ccflags-y += -g
else
KDIR ?= /lib/modules/`uname -r`/build
CROSS_COMPILE ?=

default:
	$(MAKE) -C $(KDIR) M=$$PWD
	cp hello.ko hello.ko.unstripped
	$(CROSS_COMPILE)strip -g hello.ko

clean:
	$(MAKE) -C $(KDIR) M=$$PWD clean
	rm -f hello.ko.unstripped
endif
