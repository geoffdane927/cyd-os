cmake_minimum_required(VERSION 3.16)

# Bluepad32 4.2.2's official ESP-IDF + Arduino template pins the compatible
# BTstack and Arduino component revisions. The nested Arduino submodule must
# be fetched with: git submodule update --init --recursive.
set(BLUEPAD32_TEMPLATE "${CMAKE_CURRENT_LIST_DIR}/third_party/bluepad32-template")
list(APPEND EXTRA_COMPONENT_DIRS "${BLUEPAD32_TEMPLATE}/components")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(cyd_os VERSION 1.0.1)
