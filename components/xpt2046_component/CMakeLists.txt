set(XPT_ROOT "${CMAKE_CURRENT_LIST_DIR}/../XPT2046_Touchscreen")
idf_component_register(
    SRCS "${XPT_ROOT}/XPT2046_Touchscreen.cpp"
    INCLUDE_DIRS "${XPT_ROOT}"
    REQUIRES arduino
)
