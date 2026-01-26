#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h> // core
#include <linux/slab.h>

struct my_dt_data {
    phys_addr_t phys_base;
    const char *label_name;
};

static int dt_probe(struct platform_device *pdev)
{
    struct my_dt_data *priv;
    struct resource *res;
    const char *label;

    dev_info(&pdev->dev, "DT Driver: Probing started...\n");

    priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
    if (!priv) return -ENOMEM;

    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (res) {
        priv->phys_base = res->start;
    }

    if (of_property_read_string(pdev->dev.of_node, "label", &label) == 0) {
        priv->label_name = label;
    } else {
        priv->label_name = "Unknown";
    }

    platform_set_drvdata(pdev, priv);

    dev_info(&pdev->dev, "DT Driver: Success! Addr=0x%llx, Label=%s\n", 
             (unsigned long long)priv->phys_base, priv->label_name);

    return 0;
}

static void dt_remove(struct platform_device *pdev)
{
    struct my_dt_data *priv = platform_get_drvdata(pdev);
    dev_info(&pdev->dev, "DT Driver: Removing %s\n", priv->label_name);
}

/* core: device match table */
static const struct of_device_id my_of_match[] = {
    { .compatible = "example,my-demo-device" },
    { /* Sentinel */ }
};
MODULE_DEVICE_TABLE(of, my_of_match);

static struct platform_driver dt_driver = {
    .probe  = dt_probe,
    .remove = dt_remove,
    .driver = {
        .name = "dt-demo-driver",
        .of_match_table = my_of_match,
    },
};

module_platform_driver(dt_driver);
MODULE_LICENSE("GPL");