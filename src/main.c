#include "am335x_address.h"
#include "am335x_registers.h"
#include "i2c.h"

#define LED0_ADDRESS (0x0)
#define LED1_ADDRESS (0x1)
#define LED2_ADDRESS (0x2)
#define LED3_ADDRESS (0x3)

void
turn_on_led(uint32_t led_addr)
{
    i2c_start();

    for (volatile int i = 0; i < 100; i++) {}

    i2c_send_address(led_addr, WRITE);
}

int
main(void)
{
    i2c_init();

    g_gpio1_registers->gpio_oe &= ~(1U << 21);
    g_gpio1_registers->gpio_oe &= ~(1U << 22);

    while (1) {
        i2c_start();

        for (int i = 0; i < 100; i++);

        i2c_send_address(0x3, READ);

        if (i2c_ack() == ACK) {
            g_gpio1_registers->gpio_setdataout   = (1U << 21U);
            g_gpio1_registers->gpio_cleardataout = (1U << 22U);
        } else {
            g_gpio1_registers->gpio_cleardataout = (1U << 21U);
            g_gpio1_registers->gpio_setdataout   = (1U << 22U);

            i2c_stop();
            continue;
        }

        i2c_send_data(0xF);

        if (i2c_ack() == ACK) {
            g_gpio1_registers->gpio_setdataout   = (1U << 21U);
            g_gpio1_registers->gpio_cleardataout = (1U << 22U);
        } else {
            g_gpio1_registers->gpio_cleardataout = (1U << 21U);
            g_gpio1_registers->gpio_setdataout   = (1U << 22U);

            i2c_stop();
            continue;
        }

        for (int i = 0; i < 100; i++);
        i2c_stop();

        for (int i = 0; i < 100; i++);
    }

    return 0;
}
