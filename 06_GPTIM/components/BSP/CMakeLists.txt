set(src_dirs
            LED
            ESPTIM)
set(include_dirs
            LED
            ESPTIM)
set(requires
            driver
            esp_driver_gpio
            esp_timer)


idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires})
component_compile_options(-ffast-math -O3 -Wno-error=format=-Wno-format)
