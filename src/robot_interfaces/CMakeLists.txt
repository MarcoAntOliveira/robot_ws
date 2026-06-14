cmake_minimum_required(VERSION 3.10)
project(robot_interfaces)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Encontra as dependências necessárias para a compilação
find_package(ament_cmake REQUIRED)
find_package(builtin_interfaces REQUIRED)
find_package(rosidl_default_generators REQUIRED)
find_package(std_msgs REQUIRED) 

# ##############################################################################
# Coleta automática de arquivos de interface (msg, srv, action)
# ##############################################################################

# Coleta msgs
set(MSGS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/msg")
file(GLOB ROBOT_MSGS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "${MSGS_DIR}/*.msg")

# Coleta srvs
set(SRVS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/srv")
file(GLOB ROBOT_SRVS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "${SRVS_DIR}/*.srv")

# Coleta actions
set(ACTIONS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/action")
file(GLOB ROBOT_ACTIONS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "${ACTIONS_DIR}/*.action")

# ##############################################################################
# Geração das interfaces do ROS 2
# ##############################################################################
rosidl_generate_interfaces(${PROJECT_NAME}
  ${ROBOT_MSGS}
  ${ROBOT_SRVS}
  ${ROBOT_ACTIONS}
  DEPENDENCIES builtin_interfaces std_msgs # <-- CORRIGIDO: std_msgs adicionado aqui!
  ADD_LINTER_TESTS
)

ament_export_dependencies(rosidl_default_runtime)
ament_package()