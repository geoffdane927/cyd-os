set(TFT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../TFT_eSPI")
file(GLOB tft_sources "${TFT_ROOT}/*.cpp" "${TFT_ROOT}/Extensions/*.cpp")
idf_component_register(
    SRCS ${tft_sources}
    INCLUDE_DIRS
        "${TFT_ROOT}"
        "${TFT_ROOT}/Extensions"
        "${TFT_ROOT}/Fonts"
        "${TFT_ROOT}/Processors"
        "${TFT_ROOT}/TFT_Drivers"
    REQUIRES arduino
)
