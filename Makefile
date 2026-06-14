# Use bash em vez do sh padrãoc
SHELL := /bin/bash
all: launch
sensor: sensor_manager publisher_sensor
pub: pub_cpp pub_py


up: 
	@echo "Atualizando workspace..."
	source install/setup.bash
	source /opt/ros/$(ROS_DISTRO)/setup.bash
	source /home/marco/projects/proj1/install/setup.bash
	


launch: 
	@echo "Lançando Gazebo..."
	source install/setup.bash && ros2 launch my_robot_bringup my_robot_gazebo.launch.xml

move:
	@echo "Abrindo Teleop em uma janela xterm independente..."
	xterm -e "bash -c 'source /opt/ros/$(ROS_DISTRO)/setup.bash; source install/setup.bash; ros2 run teleop_twist_keyboard teleop_twist_keyboard; exec bash'" &

plot:
	@echo "Iniciando gráfico e enviando comando de movimento..."
	# Abre o gráfico em uma janela separada e continua a execução
	xterm -e "bash -c 'python3 plot_cmd_vel.py'" & 
	# Aguarda 2 segundos para o gráfico carregar antes de publicar
	sleep 2
	# Publica o movimento (source necessário para reconhecer o tipo da mensagem)
	source /opt/ros/jazzy/setup.bash && ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist "{linear: {x: 0.5}, angular: {z: 0.0}}"

bil_py:
	colcon build --packages-select py_pkg --symlink-install
	source install/setup.bash
bil_cpp:
	colcon build --packages-select cpp_pkg --symlink-install
	source install/setup.bash
bil_interfaces:
	colcon build --packages-select proj1_interface --symlink-install
	source install/setup.bash
pub_cpp:
	source /opt/ros/jazzy/setup.bash &
	source install/setup.bash &
	ros2 run cpp_pkg pub_cpp & 
	xterm -e "bash -c 'ros2 run cpp_pkg sub_cpp'" & 

pub_py:
	xterm -e "bash -c 'source /opt/ros/jazzy/setup.bash; source install/setup.bash; ros2 run py_pkg pub'"


count_py:
	source install/setup.bash && ros2 run py_pkg pub

test_py:
	source install/setup.bash && ros2 run py_pkg test

test_cpp:
	
	source install/setup.bash && ros2 run cpp_pkg test_cpp

service_pub:
	source /home/marco/projects/proj1/install/setup.bash
	ros2 service call /number_count_service example_interfaces/srv/SetBool "{data: true}"
service_pub2:
	source /home/marco/projects/proj1/install/setup.bash
	ros2 service call /reset_counter example_interfaces/srv/SetBool "{data: true}"


control:
	source install/setup.bash && ros2 run joy joy_node
	ros2 topic echo /joy

control2:
	source install/setup.bash && ros2 run teleop_twist_joy teleop_node 
turtle:
	source /opt/ros/$(ROS_DISTRO)/setup.bash
	ros2 run turtlesim turtlesim_node -ros-args -r __node:=my_turtle
turtle_control:
	ros2 run turtlesim turtle_teleop_key
yaml_params:
	ros2 run py_pkg pub  --ros-args --params-file /home/marco/projects/proj1/yaml_params/number_params.yaml

fourier: bil_py
	. up && ros2 run py_pkg fourier

bil_cycles:
	colcon build --packages-select lifecycle_cpp lifecycle_py  --symlink-install
	. up

clean_venv:
# 1. Deactivate your current environment
	deactivate

# 2. Delete the current isolated environment
# (Make sure you don't have any unsaved personal files inside the 'amb20' folder!)
	rm -rf amb20

# 3. Recreate it, allowing it to see system-wide packages (like ROS 2 libraries)
	python3 -m venv amb20 --system-site-packages

# 4. Reactivate it
	source amb20/bin/activate

nav:
	. up
	ros2 launch nav2_bringup navigation_launch.py use_sim_time:=true

rviz:
	. up
	ros2 launch nav2_bringup rviz_launch.py

