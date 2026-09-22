obj-m += dht11.o

# Use your host cross-compiler
CC=arm-oe-linux-gnueabi-gcc
KDIR=/lib/modules/$(shell uname -r)/build

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules CC=$(CC)

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

# Verify environment
env:
	@echo "CC: $(CC)"
	@echo "KDIR: $(KDIR)"
