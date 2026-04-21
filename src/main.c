#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/usb/usb_device.h>

int main(void)
{
	const struct device *const dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));

	/* Wait for USB CDC to be ready (host opens the port) */
	if (usb_enable(NULL)) {
		return -1;
	}

	/* Give the host time to enumerate */
	k_sleep(K_SECONDS(2));

	printk("Hello from CtrBoard H7!\n");
	printk("SYSCLK: 550 MHz, HSE: 24 MHz\n");

	int count = 0;
	while (1) {
		printk("alive: %d\n", count++);
		k_sleep(K_SECONDS(1));
	}

	return 0;
}
