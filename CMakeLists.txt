cmake_minimum_required(VERSION 3.22)

#
# This file is generated only once,
# and is not re-generated if converter is called multiple times.
#
# User is free to modify the file as much as necessary
#

# Setup compiler settings
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)


# Define the build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE "Debug")
endif()

# Set the project name
set(CMAKE_PROJECT_NAME balance_car)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)

# Core project settings
project(${CMAKE_PROJECT_NAME})
message("Build type: " ${CMAKE_BUILD_TYPE})

# Enable CMake support for ASM and C languages
enable_language(C ASM)

# Create an executable object type
add_executable(${CMAKE_PROJECT_NAME})

# Add STM32CubeMX generated sources
add_subdirectory(cmake/stm32cubemx)

# Link directories setup
target_link_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined library search paths
)

# Add sources to executable
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user sources here
    User/BSP/bsp_uart/bsp_uart.cpp
    User/BSP/bsp_i2c/bsp_software_i2c/bsp_software_i2c.cpp
    User/BSP/bsp_pwm/bsp_pwm.cpp
    User/BSP/bsp_dwt/bsp_dwt.cpp
    User/BSP/bsp_mcu/bsp_mcu.cpp
    User/BSP/bsp_can/bsp_can.cpp

    User/Driver/direct_motor/drv_servo_motor/drv_servo_motor.cpp
    # User/Driver/direct_motor/drv_a4950_drive/drv_a4950_drive.cpp
    User/Driver/direct_motor/drv_a4950_drive_new/drv_a4950_drive_new.cpp

    User/Driver/brush_motor/drv_dm_motor/dm_motor.cpp

    User/Driver/algorithm/crc/crc8_crc16/crc8_crc16.cpp
    User/Driver/algorithm/crc/crc16/crc16.cpp

    User/Driver/algorithm/alg_basic/alg_basic.cpp
    User/Driver/algorithm/basic_math/basic_math.cpp
    User/Driver/algorithm/MahonyAHRS/MahonyAHRS.cpp
    User/Driver/algorithm/MahonyAHRS/MadgwickAHRS.cpp
    User/Driver/algorithm/cvector/cvector.cpp
    User/Driver/algorithm/quenu/circular_queue/circular_queue.cpp
    User/Driver/algorithm/lqr/lqr.cpp
    User/Driver/algorithm/pid/pid.cpp

    # User/Driver/imu/mpu6050/mpu6050_software/mpu6050_software.cpp

    # User/APP/car_balance/car_balance.cpp
    # User/APP/imu_data_analysis/imu_data_analysis.cpp

    # User/Modules/wit_gyro/wit_gyro.cpp
)

# Add include paths
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined include paths
    User/BSP/bsp_uart
    User/BSP/bsp_i2c/bsp_software_i2c
    User/BSP/bsp_pwm
    User/BSP/bsp_dwt
    User/BSP/bsp_mcu
    User/BSP/bsp_can

    User/Driver/direct_motor/drv_servo_motor
    # User/Driver/direct_motor/drv_a4950_drive
    User/Driver/direct_motor/drv_a4950_drive_new

    User/Driver/brush_motor/drv_dm_motor

    User/Driver/algorithm/crc/crc8_crc16
    User/Driver/algorithm/crc/crc16

    User/Driver/algorithm/alg_basic
    User/Driver/algorithm/basic_math
    User/Driver/algorithm/MahonyAHRS
    User/Driver/algorithm/cvector
    User/Driver/algorithm/quenu/circular_queue
    User/Driver/algorithm/lqr
    User/Driver/algorithm/pid

    # User/Driver/imu/mpu6050/mpu6050_software

    # User/APP/car_balance
    # User/APP/imu_data_analysis

    # User/Modules/wit_gyro
)

# Add project symbols (macros)
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
    # Add user defined symbols
)

# Remove wrong libob.a library dependency when using cpp files
list(REMOVE_ITEM CMAKE_C_IMPLICIT_LINK_LIBRARIES ob)

# Add linked libraries
target_link_libraries(${CMAKE_PROJECT_NAME}
    stm32cubemx

    # Add user defined libraries
)
