cmake_minimum_required(VERSION 3.5)
project(moveit_displaytrajectory_to_jointstate)

find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(moveit_msgs REQUIRED)
find_package(sensor_msgs REQUIRED)
find_package(trajectory_msgs REQUIRED)

add_executable(converter_node src/converter_node.cpp)
ament_target_dependencies(
  converter_node
  rclcpp
  moveit_msgs
  sensor_msgs
  trajectory_msgs
)

install(TARGETS converter_node
  DESTINATION lib/${PROJECT_NAME})

ament_package()

