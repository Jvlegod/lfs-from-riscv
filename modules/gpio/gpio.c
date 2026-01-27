#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/gpio/consumer.h>
#include <linux/slab.h>    // for kzalloc, kfree
#include <linux/device.h>  // for device attributes
#include <linux/of.h>

/*
 * my_managed_device {
 *     compatible = "my,pin-manager";
 *     my-run-gpios = <&gpio1 RK_PB3 GPIO_ACTIVE_LOW>;
 *     status = "okay";
 * };
 */
struct led_data {
    struct gpio_desc *led_desc;
};

/* sysfs store function */
static ssize_t led_ctrl_store(struct device *dev, struct device_attribute *attr,
                              const char *buf, size_t count)
{
    struct led_data *priv = dev_get_drvdata(dev);
    int ret, state;

    ret = kstrtoint(buf, 10, &state);
    if (ret < 0) return ret;

    gpiod_set_value(priv->led_desc, state);
    dev_info(dev, "User set LED to %d\n", state);

    return count;
}

/* sysfs show function */
static ssize_t led_ctrl_show(struct device *dev, struct device_attribute *attr,
                             char *buf)
{
    struct led_data *priv = dev_get_drvdata(dev);
    int val = gpiod_get_value(priv->led_desc);
    return sprintf(buf, "%d\n", val);
}

static DEVICE_ATTR(ctrl, 0644, led_ctrl_show, led_ctrl_store);

static int led_probe(struct platform_device *pdev)
{
    struct device *dev = &pdev->dev;
    struct led_data *priv;
    int ret;

    dev_info(dev, "LED Driver: Probing (Manual Mode)...\n");

    /* 
     * [devm version]: priv = devm_kzalloc(dev, sizeof(*priv), GFP_KERNEL);
     */
    priv = kzalloc(sizeof(*priv), GFP_KERNEL);
    if (!priv)
        return -ENOMEM;

    /*
     * [devm version]: priv->led_desc = devm_gpiod_get(dev, "my_led", GPIOD_OUT_LOW);
     */
    priv->led_desc = gpiod_get(dev, "my-run", GPIOD_OUT_LOW);
    if (IS_ERR(priv->led_desc)) {
        dev_err(dev, "Failed to get GPIO resource\n");
        ret = PTR_ERR(priv->led_desc);
        goto err_free_mem; 
    }

    platform_set_drvdata(pdev, priv);

    // create sysfs node
    ret = device_create_file(dev, &dev_attr_ctrl);
    if (ret) {
        dev_err(dev, "Failed to create sysfs node\n");
        goto err_free_gpio;
    }

    dev_info(dev, "Probe successful.\n");
    return 0;

err_free_gpio:
    gpiod_put(priv->led_desc);
err_free_mem:
    kfree(priv);
    return ret;
}

static int led_remove(struct platform_device *pdev)
{
    struct led_data *priv = platform_get_drvdata(pdev);
    struct device *dev = &pdev->dev;

    device_remove_file(dev, &dev_attr_ctrl);

    gpiod_set_value(priv->led_desc, 0);


    // [devm version]: don't need to put GPIO
    gpiod_put(priv->led_desc);
    dev_info(dev, "GPIO released.\n");

    // [devm version]: don't need to free memory
    kfree(priv);
    dev_info(dev, "Memory freed.\n");
    return 0;
}

static const struct of_device_id led_match[] = {
    { .compatible = "my,pin-manager" },
    { },
};

MODULE_DEVICE_TABLE(of, led_match);

static struct platform_driver led_driver = {
    .probe  = led_probe,
    .remove = led_remove,
    .driver = {
        .name = "demo-led-driver",
        .of_match_table = led_match,
    },
};

module_platform_driver(led_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jvle");