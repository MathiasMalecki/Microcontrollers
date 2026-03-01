idf_component_register(SRCS "lichtsensor.c"
                    INCLUDE_DIRS "include"
                    REQUIRES driver
                    REQUIRES esp_adc
                    )
