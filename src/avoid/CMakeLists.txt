cmake_minimum_required(VERSION 3.8)
project(avoid)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(geometry_msgs REQUIRED)
find_package(rclcpp REQUIRED)

add_executable(obstacle_avoidance_node src/obstacle_avoidance.cpp)
ament_target_dependencies(obstacle_avoidance_node rclcpp sensor_msgs geometry_msgs)

install(TARGETS
  obstacle_avoidance_node
  DESTINATION lib/${PROJECT_NAME}
)

# Adicione isso junto com os outros nós do seu CMakeLists.txt
add_executable(autonomous_drive src/autonomous_drive.cpp)
ament_target_dependencies(autonomous_drive rclcpp sensor_msgs geometry_msgs)

install(TARGETS
  autonomous_drive
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
