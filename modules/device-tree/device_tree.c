#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/of.h> // core: open device tree
#include <linux/of_device.h>

static int __init dt_test_init(void)
{
    struct device_node *np;
    const char *model_name = NULL;
    int ret;
    u32 prop_val;

    printk(KERN_INFO "DT-TEST: Module loaded\n");

    // 1. get root node "/"
    // this will add ref + 1
    np = of_find_node_by_path("/");
    if (!np) {
        printk(KERN_ERR "DT-TEST: Failed to find root node\n");
        return -ENODEV;
    }

    // 2. get string properity `model`
    ret = of_property_read_string(np, "model", &model_name);
    if (ret == 0) {
        printk(KERN_INFO "DT-TEST: Machine Model: %s\n", model_name);
    } else {
        printk(KERN_WARNING "DT-TEST: Could not read 'model' property\n");
    }

    // 3. get compatible properity
    ret = of_property_read_string(np, "compatible", &model_name);
    if (ret == 0) {
        printk(KERN_INFO "DT-TEST: Compatible: %s\n", model_name);
    }

    // 4. look for CPUs nodes
    of_node_put(np); 
    
    np = of_find_node_by_path("/cpus");
    if (np) {
        // read `#address-cells`
        if (of_property_read_u32(np, "#address-cells", &prop_val) == 0) {
            printk(KERN_INFO "DT-TEST: /cpus #address-cells = %d\n", prop_val);
        }
        of_node_put(np);
    }

    return 0;
}

static void __exit dt_test_exit(void)
{
    printk(KERN_INFO "DT-TEST: Module unloaded\n");
}

module_init(dt_test_init);
module_exit(dt_test_exit);
MODULE_LICENSE("GPL");