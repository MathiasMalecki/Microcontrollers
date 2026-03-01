#pragma once

#include <stdint.h>
#include <stdbool.h>
#include "driver/adc.h"
#include "esp_adc_cal.h"

void lichtsensor_init(void);
uint32_t lichtsensor_get_pot_mv(void);
uint32_t lichtsensor_get_foto_mv(void);
bool lichtsensor_is_donker(void);
