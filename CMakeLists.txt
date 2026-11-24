cmake_minimum_required(VERSION 3.13...3.27)


set(PICO_BOARD             pico)
set(PICO_PLATFORM          rp2040)
set(PICO_COMPILER          pico_arm_cortex_m0plus_gcc)
set(PICO_GCC_TRIPLE        arm-none-eabi)

set(PICO_SDK_PATH          $ENV{PICO_SDK_PATH})
set(FREERTOS_KERNEL_PATH   $ENV{FREERTOS_KERNEL_PATH})


if (NOT PICO_SDK_PATH  AND NOT DEFINED ENV{PICO_SDK_PATH})
	message("Error!!! PICO_SDK_PATH not defined")
    return()
endif()

if (NOT FREERTOS_KERNEL_PATH AND NOT DEFINED ENV{FREERTOS_KERNEL_PATH})
	message("Error!!! FREERTOS_KERNEL_PATH not defined")
    return()
endif()

include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)
include(${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2040/FreeRTOS_Kernel_import.cmake)

project(mfrc_hello LANGUAGES C CXX ASM)

pico_sdk_init()


add_library(mfrc522
		lib/mfrc522.c
		)

target_link_libraries(mfrc522
		pico_stdlib
		hardware_spi
		)

add_library(md5
		lib/md5.c
		)

set(TASKS
		src/task_main.c
		src/task_blink.c
		src/task_rfid.c
		# src/task_card_management.c
		src/task_auth.c
		src/task_door.c
		src/proc_communication.c
)

add_executable(
		${PROJECT_NAME}
        src/main.c
        src/misc_fn.c
		${TASKS}
		src/flash_lfs.c
		third_party/littlefs/lfs.c
		third_party/littlefs/lfs_util.c
)


target_include_directories(
	${PROJECT_NAME}
	PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/third_party/littlefs
	${CMAKE_CURRENT_LIST_DIR}/include
	${CMAKE_CURRENT_LIST_DIR}/lib
	${CMAKE_CURRENT_LIST_DIR}
)


pico_enable_stdio_usb( ${PROJECT_NAME} 1)
pico_enable_stdio_uart(${PROJECT_NAME} 0)

pico_set_linker_script(
		${PROJECT_NAME}
		${CMAKE_CURRENT_LIST_DIR}/memmap_copy_to_ram.ld
)

target_compile_definitions(${PROJECT_NAME} PRIVATE PICO_COPY_TO_RAM=1)

# pull in common dependencies and additional pwm hardware support
target_link_libraries(
	${PROJECT_NAME}
	pico_stdlib 
	hardware_pwm
	hardware_spi
	hardware_flash
	md5
	mfrc522
	FreeRTOS-Kernel-Heap4
)

