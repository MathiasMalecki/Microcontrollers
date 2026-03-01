#include "lichtsensor.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Configuratie
#define POT_CHANNEL      ADC_CHANNEL_6   // GPIO34
#define FOTO_CHANNEL     ADC_CHANNEL_4   // GPIO32
#define RESOLUTIE        ADC_WIDTH_BIT_12
#define VERZWAKKING      ADC_ATTEN_DB_11
#define ADC_UNIT_USED    ADC_UNIT_1

static const char *TAG = "LICHTSENSOR";

// Kalibratie struct
static esp_adc_cal_characteristics_t *adc_chars = NULL;

void lichtsensor_init(void)
{
    // ADC configureren
    adc1_config_width(RESOLUTIE);
    adc1_config_channel_atten(POT_CHANNEL, VERZWAKKING);
    adc1_config_channel_atten(FOTO_CHANNEL, VERZWAKKING);

    // Kalibratiegeheugen reserveren
    adc_chars = calloc(1, sizeof(esp_adc_cal_characteristics_t));

    esp_adc_cal_characterize(
        ADC_UNIT_USED,
        VERZWAKKING,
        RESOLUTIE,
        1100,
        adc_chars
    );

    ESP_LOGI(TAG, "Lichtsensor geinitialiseerd");
}

uint32_t lichtsensor_get_pot_mv(void)
{
    int raw = adc1_get_raw(POT_CHANNEL);
    return esp_adc_cal_raw_to_voltage(raw, adc_chars);
}

uint32_t lichtsensor_get_foto_mv(void)
{
    int raw = adc1_get_raw(FOTO_CHANNEL);
    return esp_adc_cal_raw_to_voltage(raw, adc_chars);
}

bool lichtsensor_is_donker(void)
{
    uint32_t pot = lichtsensor_get_pot_mv();
    uint32_t foto = lichtsensor_get_foto_mv();

    return foto > pot;   // donker = minder licht
}
