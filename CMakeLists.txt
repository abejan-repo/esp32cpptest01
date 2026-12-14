# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly


# set the min version of cmake to use
cmake_minimum_required(VERSION 3.22)

# set the include/exclude the 
set(COMPONENTS main)
set(EXCLUDE_COMPONENTS esp_http_client esp_http_server)

# loading the system build of ESP-IDF
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# set the name of project and start the config
project(cpptest01)
