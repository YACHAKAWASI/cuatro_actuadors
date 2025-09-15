cmake_minimum_required(VERSION 3.16)
project(actuator_motor LANGUAGES C CXX)

# ==== Estándares y flags ====
set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
add_compile_options(-Wall -Wextra -Wno-unused-parameter -fPIC)

# ==== ROS 2 ====
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(std_msgs REQUIRED)

# ==== Definiciones para backends (Pi 5 sin WiringPi) ====
add_compile_definitions(
  USE_WIRINGPI_LIB=0
  USE_GPIOD_LIB=1
  USE_I2CDEV_LIB=1
  USE_SPIDEV_LIB=0
  DEV_I2C=1
  DEV_SPI=0
  # Si activas PWM por SW en motor_driver.c:
  # USE_SW_PWM=1
)

# ==== Includes ====
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# ==== Librería de hardware ====
add_library(motor_hardware SHARED
  src/DEV_Config.c
  src/motor_driver.c
)
target_include_directories(motor_hardware
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
# Enlaces del backend
target_link_libraries(motor_hardware gpiod pthread)

# ==== Nodo ROS 2 ====
add_executable(motor_node src/motor_node.cpp)
target_link_libraries(motor_node motor_hardware)
ament_target_dependencies(motor_node rclcpp geometry_msgs std_msgs)

# ==== Instalación ====
# Instala la librería (.so)
install(TARGETS motor_hardware
  ARCHIVE DESTINATION lib
  LIBRARY DESTINATION lib
)

# Instala el ejecutable para que funcione `ros2 run actuator_motor motor_node`
install(TARGETS motor_node
  RUNTIME DESTINATION lib/${PROJECT_NAME}
)

# Headers públicos
install(DIRECTORY include/ DESTINATION include)

# Export para otros paquetes
ament_export_include_directories(include)
ament_export_libraries(motor_hardware)
ament_package()
