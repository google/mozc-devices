idf_component_register(SRCS "main.c" "switches.c" "ble_hid.c"
                       INCLUDE_DIRS "."
                       REQUIRES driver nvs_flash bt esp_pm)
