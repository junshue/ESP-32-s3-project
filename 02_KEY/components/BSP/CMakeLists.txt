set(src_dirs
            LED
            KEY)
set(include_dirs
            LED
            KEY)
# set(requires
#             driver)

set(requires "esp_driver_gpio") 

idf_component_register(SRC_DIRS ${src_dirs} INCLUDE_DIRS ${include_dirs} REQUIRES ${requires})
component_compile_options(-ffast-math -O3 -Wno-error=format=-Wno-format)
