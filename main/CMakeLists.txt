set(srcs
    "main.c"
    "cydos.cpp"
)
set(requires
    "arduino"
    "bluepad32"
    "bluepad32_arduino"
    "btstack"
)
idf_component_register(SRCS "${srcs}" INCLUDE_DIRS "." REQUIRES ${requires})
