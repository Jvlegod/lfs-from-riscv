#include <linux/module.h>
#include <linux/platform_device.h>

#define DEV0_BASE_ADDR 0x10000000
#define DEV1_BASE_ADDR 0x20000000
#define RES_SIZE       0x100

/* device 0 */
static struct resource dev0_res[] = {
    [0] = {
        .start = DEV0_BASE_ADDR,
        .end   = DEV0_BASE_ADDR + RES_SIZE - 1,
        .flags = IORESOURCE_MEM,
    },
};

static void release_dev(struct device *dev) {
    pr_info(KERN_INFO "Legacy Devs: Device released\n");
}

static struct platform_device pdev0 = {
    .name = "legacy-demo-device", // core: name
    .id   = 0,                    // ID = 0
    .num_resources = ARRAY_SIZE(dev0_res),
    .resource      = dev0_res,
    .dev.release   = release_dev,
};

/* device 1 */
static struct resource dev1_res[] = {
    [0] = {
        .start = DEV1_BASE_ADDR,
        .end   = DEV1_BASE_ADDR + RES_SIZE - 1,
        .flags = IORESOURCE_MEM,
    },
};

static struct platform_device pdev1 = {
    .name = "legacy-demo-device", // core: name (must same as device 0)
    .id   = 1,                    // ID = 1
    .num_resources = ARRAY_SIZE(dev1_res),
    .resource      = dev1_res,
    .dev.release   = release_dev,
};

static int __init legacy_devs_init(void)
{
    int ret;
    pr_info(KERN_INFO "legacy devs: Registering devices...\n");
    
    platform_device_register(&pdev0);
    platform_device_register(&pdev1);
    
    return 0;
}

static void __exit legacy_devs_exit(void)
{
    platform_device_unregister(&pdev0);
    platform_device_unregister(&pdev1);
    pr_info(KERN_INFO "legacy devs: Unregistered devices.\n");
}

module_init(legacy_devs_init);
module_exit(legacy_devs_exit);
MODULE_LICENSE("GPL");