cmake_minimum_required(VERSION 3.15)
set(PICO_BOARD pico)
set(PICO_PLATFORM rp2040)
include(pico_sdk_import.cmake)
project(311_adc)
pico_sdk_init()

add_compile_options(-Wall)

add_executable(${PROJECT_NAME}
    main.c
    platform.c
    api.c
    api-callbacks.c
    led-task.c
    button-task.c
    pi-task.c
    telemetry-task.c
    systime.c
    profiling.c
    device.c
    logging.c
    stdio-text-protocol.c
)

target_link_libraries(${PROJECT_NAME} pico_stdlib hardware_adc)
pico_enable_stdio_usb(${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)
pico_add_extra_outputs(${PROJECT_NAME})
