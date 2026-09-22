#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/cdev.h>

#define DEVICE_NAME "dht11"
#define CLASS_NAME "dht"

static int major_number;
static struct class* dht11_class = NULL;
static struct device* dht11_device = NULL;

static int dev_open(struct inode *inodep, struct file *filep) {
    printk(KERN_INFO "DHT11: Device opened\n");
    return 0;
}

static ssize_t dev_read(struct file *filep, char *buffer, size_t len, loff_t *offset) {
    printk(KERN_INFO "DHT11: Device read requested\n");
    return 0;
}

static struct file_operations dht11_fops = {
    .open = dev_open,
    .read = dev_read,
};

static int __init dht11_init(void) {
    printk(KERN_INFO "DHT11 driver loaded!\n");

    // Allocate major number
    major_number = register_chrdev(0, DEVICE_NAME, &dht11_fops);
    if (major_number < 0) {
        printk(KERN_ALERT "DHT11 failed to register major number\n");
        return major_number;
    }
    
    // Create class
    dht11_class = class_create(THIS_MODULE, CLASS_NAME);
    if (IS_ERR(dht11_class)) {
        unregister_chrdev(major_number, DEVICE_NAME);
        printk(KERN_ALERT "Failed to create class\n");
        return PTR_ERR(dht11_class);
    }

    // Create device file /dev/dht11
    dht11_device = device_create(dht11_class, NULL, MKDEV(major_number, 0), NULL, DEVICE_NAME);
    if (IS_ERR(dht11_device)) {
        class_destroy(dht11_class);
        unregister_chrdev(major_number, DEVICE_NAME);
        printk(KERN_ALERT "Failed to create device\n");
        return PTR_ERR(dht11_device);
    }

    printk(KERN_INFO "DHT11 device created at /dev/%s (major %d)\n", DEVICE_NAME, major_number);
    return 0;
}

static void __exit dht11_exit(void) {
    device_destroy(dht11_class, MKDEV(major_number, 0));
    class_unregister(dht11_class);
    class_destroy(dht11_class);
    unregister_chrdev(major_number, DEVICE_NAME);
    printk(KERN_INFO "DHT11 driver unloaded!\n");
}

module_init(dht11_init);
module_exit(dht11_exit);

MODULE_LICENSE("GPL");
