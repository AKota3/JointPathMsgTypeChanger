cmake_minimum_required(VERSION 3.5)
project(joint_path_msg_type_changer)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(moveit_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(trajectory_msgs REQUIRED)

add_executable(display_trajectory_to_joint_trajectory_node src/display_trajectory_to_joint_trajectory_node.cpp)
ament_target_dependencies(
  display_trajectory_to_joint_trajectory_node
  rclcpp
  moveit_msgs
  sensor_msgs
  trajectory_msgs
)

install(TARGETS display_trajectory_to_joint_trajectory_node
  DESTINATION lib/${PROJECT_NAME})

install(DIRECTORY launch
  DESTINATION share/${PROJECT_NAME})

ament_package()

