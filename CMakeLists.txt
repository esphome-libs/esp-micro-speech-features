file(GLOB SRC_FILES "src/*.c")

idf_component_register(
    SRCS ${SRC_FILES}
    INCLUDE_DIRS "include"
    PRIV_INCLUDE_DIRS "src"
)

# Optional acceleration: use the ESP-DSP assembly FFT on ESP32-S3 when the esp-dsp component is part of the build.
if(CONFIG_IDF_TARGET_ESP32S3 AND COMMAND idf_component_optional_requires)
    idf_component_optional_requires(PRIVATE espressif__esp-dsp)
    idf_build_get_property(msf_build_components BUILD_COMPONENTS)
    if("espressif__esp-dsp" IN_LIST msf_build_components)
        target_compile_definitions(${COMPONENT_LIB} PRIVATE ESP_MSF_USE_ESP_DSP)
    endif()
endif()
