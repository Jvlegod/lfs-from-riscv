#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/platform_device.h> // platform
#include <linux/of.h>              // core
#include <linux/mod_devicetable.h> // device ID table

// 1. this will tell kernel its supporting device 
// the string must be same with the DTS
// root node: `#address-cells = <0x02>; #size-cells=<0x02>`
/* for example:
 * jvle_device@10000000 {
 *     compatible = "jvle,my-test-device";
 *     status = "okay";
 *     // basic types
 *     my-custom-int = <123>;
 *     my-custom-str = "Hello World";
 *     // 1. array of u32
 *     my-int-array = <10 20 30 40>;
 *     // 2. boolean flag
 *     my-feature-enable;
 *     // 3. byte array
 *     my-byte-array = [00 11 22 33 44 55];
 *     // 4. interrupts
 *     // this depends on interrupt-parent (PLIC/CLINT)
 *     interrupt-parent = <&plic>;
 *     interrupts = <10 4>; // <irq_num trigger_type>
 *     // format: <high 32 bits lower 32 bits length high 32 bits length lower 32 bits>
 *     reg = <0x0 0x10000000 0x0 0x1000>; // relate to the root node hint
 * };
 */
static const struct of_device_id my_of_match[] = {
    { .compatible = "jvle,my-test-device" },
    { /* sentinel */ }
};

MODULE_DEVICE_TABLE(of, my_of_match);

// 2. probe function：when the kernel finds a device tree node
//    that matches the `compatible`, it calls the function
static int my_probe(struct platform_device *pdev)
{
    struct device_node *np = pdev->dev.of_node;
    const char *str_val;
    u32 int_val;
    u32 array_val[4];
    u8 byte_arr[6];
    struct resource *res;
    int ret;
    int irq;

    printk(KERN_INFO "PLATFORM-TEST: Probe triggered!\n");

    // read basic properties
    ret = of_property_read_u32(np, "my-custom-int", &int_val);
    if (!ret) {
        printk(KERN_INFO "PLATFORM-TEST: my-custom-int = %d\n", int_val);
    }

    ret = of_property_read_string(np, "my-custom-str", &str_val);
    if (!ret) {
        printk(KERN_INFO "PLATFORM-TEST: my-custom-str = %s\n", str_val);
    }

    // read array property
    // read 4 u32 values into array
    ret = of_property_read_u32_array(np, "my-int-array", array_val, 4);
    if (!ret) {
        printk(KERN_INFO "PLATFORM-TEST: my-int-array = [%d, %d, %d, %d]\n",
               array_val[0], array_val[1], array_val[2], array_val[3]);
    } else {
        printk(KERN_INFO "PLATFORM-TEST: my-int-array not found\n");
    }

    // read boolean property
    // returns true if property exists, false otherwise
    if (of_property_read_bool(np, "my-feature-enable")) {
        printk(KERN_INFO "PLATFORM-TEST: my-feature-enable is SET\n");
    } else {
        printk(KERN_INFO "PLATFORM-TEST: my-feature-enable is UNSET\n");
    }

    // read byte array
    ret = of_property_read_u8_array(np, "my-byte-array", byte_arr, 6);
    if (!ret) {
        printk(KERN_INFO "PLATFORM-TEST: my-byte-array = %02x:%02x:%02x:%02x:%02x:%02x\n",
               byte_arr[0], byte_arr[1], byte_arr[2], 
               byte_arr[3], byte_arr[4], byte_arr[5]);
    }

    // get interrupt resource
    // platform_get_irq handles the parsing of "interrupts" property
    irq = platform_get_irq(pdev, 0); // Get the 0-th interrupt
    if (irq >= 0) {
        printk(KERN_INFO "PLATFORM-TEST: IRQ number = %d\n", irq);
    }

    // get memory resource
    // IORESOURCE_MEM: mem resources
    res = platform_get_resource(pdev, IORESOURCE_MEM, 0);
    if (res) {
        printk(KERN_INFO "PLATFORM-TEST: reg start = 0x%llx, size = 0x%llx\n", 
               (unsigned long long)res->start, 
               (unsigned long long)resource_size(res));
    }

    return 0;
}

// 3. remove function: it triggerd when device is removed
static void my_remove(struct platform_device *pdev)
{
    printk(KERN_INFO "PLATFORM-TEST: Device removed\n");
}

// 4. platform driver struct
static struct platform_driver my_driver = {
    .probe = my_probe,
    .remove = my_remove,
    .driver = {
        .name = "my_dt_test_driver",
        .of_match_table = my_of_match, // match table
        .owner = THIS_MODULE,
    },
};

// 5. replace init/exit
module_platform_driver(my_driver);
MODULE_LICENSE("GPL");