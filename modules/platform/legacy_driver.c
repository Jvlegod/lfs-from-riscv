#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/io.h>

struct my_driver_data {
    int id;
    phys_addr_t phys_base;
};

static int legacy_probe(struct platform_device *pdev)
{
    struct my_driver_data *priv;
    struct resource *res;
    
    pr_info(KERN_INFO "legacy driver: Probing device ID = %d\n", pdev->id);

    priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
    if (!priv) return -ENOMEM;

    /* 1. get resources */
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (!res) {
        dev_err(&pdev->dev, "No memory resource found\n");
        return -EINVAL;
    }

    priv->id = pdev->id;
    priv->phys_base = res->start;

    /* 3. mount private data to device */
    platform_set_drvdata(pdev, priv);

    pr_info(KERN_INFO "legacy driver: device %d initialized at 0x%llx\n", 
            priv->id, (unsigned long long)priv->phys_base);

    return 0;
}

static void legacy_remove(struct platform_device *pdev)
{
    struct my_driver_data *priv = platform_get_drvdata(pdev);
    
    pr_info(KERN_INFO "legacy driver: removing device %d (base: 0x%llx)\n", 
            priv->id, (unsigned long long)priv->phys_base);
            
}

static struct platform_driver legacy_driver = {
    .probe  = legacy_probe,
    .remove = legacy_remove,
    .driver = {
        .name = "legacy-demo-device", // core: must same as device
    },
};

module_platform_driver(legacy_driver);
MODULE_LICENSE("GPL");