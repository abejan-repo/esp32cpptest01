# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.22)

set(COMPONENTS main)
set(EXCLUDE_COMPONENTS esp_http_client esp_http_server)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(cpptest01)
