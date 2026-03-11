cmake_minimum_required(VERSION 3.13...3.27)


set(PICO_SDK_PATH ${CMAKE_CURRENT_SOURCE_DIR}/third_party/pico-sdk)

set(CMAKE_MODULE_PATH
	${CMAKE_MODULE_PATH}
	${PICO_SDK_PATH}
)

include(${PICO_SDK_PATH}/external/pico_sdk_import.cmake)

project(mfrc_hello)

pico_sdk_init()



include_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib)
link_directories(   ${CMAKE_CURRENT_SOURCE_DIR}/lib)

add_library(mfrc522
		lib/mfrc522.h
		lib/mfrc522.c
		)

target_link_libraries(mfrc522
		pico_stdlib
		hardware_spi
		)

add_library(md5
		lib/md5.h
		lib/md5.c
		)

add_executable(
		${PROJECT_NAME}
        src/main.c
		third_party/littlefs/lfs.c
		third_party/littlefs/lfs.h
		third_party/littlefs/lfs_util.c
		third_party/littlefs/lfs_util.h
)


target_include_directories(
	${PROJECT_NAME}
	PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/third_party/littlefs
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
)

