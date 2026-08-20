cmake_minimum_required(VERSION 3.8)
project(manual_controller)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)

find_package(rclcpp REQUIRED)
find_package(example_interfaces REQUIRED)
find_package(sensor_msgs REQUIRED)



# --- Original Executables ---
add_executable(nao_controller src/nao_controller.cpp)
ament_target_dependencies(nao_controller rclcpp sensor_msgs )

# 2. ESTA PARTE É A QUE ESTÁ FALTANDO: Instala o executável na pasta lib do pacote
install(TARGETS
  nao_controller
  DESTINATION lib/${PROJECT_NAME}
)

ament_package()
