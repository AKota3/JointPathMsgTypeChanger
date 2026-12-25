```
ros2 run joint_path_msg_type_changer display_trajectory_to_joint_trajectory_node
```

入出力トピックは実行時に変更できます(以下はデフォルト値)。

```
ros2 run joint_path_msg_type_changer display_trajectory_to_joint_trajectory_node --ros-args -p input_topic:=/display_planned_path -p output_topic:=/joint_path_pla
```

launch で起動する場合:

```
ros2 launch joint_path_msg_type_changer display_trajectory_to_joint_trajectory.launch.py input_topic:=/display_planned_path output_topic:=/joint_path_pla
```
