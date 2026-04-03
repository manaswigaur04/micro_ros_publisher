cmake_minimum_required(VERSION 3.8)
project(micro_ros)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rcl REQUIRED)
find_package(std_msgs REQUIRED)

add_executable(sensor_publisher src/sensor_publisher.c)
ament_target_dependencies(sensor_publisher rcl std_msgs)

add_executable(sensor_subscriber src/sensor_subscriber.c)
ament_target_dependencies(sensor_subscriber rcl std_msgs)

install(TARGETS
  sensor_publisher
  sensor_subscriber
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
