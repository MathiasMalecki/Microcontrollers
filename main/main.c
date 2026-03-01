#include <stdio.h>
#include "lichtsensor.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define LED_GPIO GPIO_NUM_25

void app_main(void)
{
    // LED instellen
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    // Component initialiseren
    lichtsensor_init();

    while (1)
    {
        vTaskDelay(pdMS_TO_TICKS(200));

        uint32_t pot = lichtsensor_get_pot_mv();
        uint32_t foto = lichtsensor_get_foto_mv();
        bool donker = lichtsensor_is_donker();

        gpio_set_level(LED_GPIO, donker);

        printf("POT: %ld mV | FOTO: %ld mV | Donker: %s\n",
               pot, foto, donker ? "JA" : "NEE");
    }
}