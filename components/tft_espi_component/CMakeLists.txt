set(TFT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../TFT_eSPI")

# TFT_eSPI.cpp is the library's single translation unit. It includes the
# implementation fragments in Extensions/ (including Sprite.cpp) after
# including TFT_eSPI.h, which supplies Arduino and fixed-width integer types.
# Compiling Extensions/*.cpp separately breaks that intended include context
# and produces duplicate/incomplete TFT_eSprite definitions.
file(GLOB tft_sources "${TFT_ROOT}/*.cpp")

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
