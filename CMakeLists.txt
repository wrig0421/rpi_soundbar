cmake_minimum_required(VERSION 3.16)

project(RPI5-SPORT C ASM)

if (NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

file(GLOB_RECURSE SRC CONFIGURE_DEPENDS 
    ${CMAKE_SOURCE_DIR}/app/*.c
    ${CMAKE_SOURCE_DIR}/app/task_create/*.c
    ${CMAKE_SOURCE_DIR}/gpio/*.c
    ${CMAKE_SOURCE_DIR}/i2c/*.c
    ${CMAKE_SOURCE_DIR}/sdk/*.c
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/*.c
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/*.c
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/convenience/*c
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/include/*c
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/portable/GCC/POSIX/*c
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/portable/GCC/POSIX/util/*c
    ${CMAKE_SOURCE_DIR}/sensors/*c
)

add_executable(app 
    ${SRC}
)

target_include_directories(app PRIVATE 
    ${CMAKE_SOURCE_DIR}/app
    ${CMAKE_SOURCE_DIR}/app/task_create
    ${CMAKE_SOURCE_DIR}/gpio
    ${CMAKE_SOURCE_DIR}/i2c
    ${CMAKE_SOURCE_DIR}/sdk
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/convenience
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/include
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/portable/GCC/POSIX
    ${CMAKE_SOURCE_DIR}/sdk/FreeRTOS/src/portable/GCC/POSIX/util
    ${CMAKE_SOURCE_DIR}/sensors
)

target_link_libraries(app PRIVATE gpiod)

