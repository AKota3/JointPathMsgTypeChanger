#include "rclcpp/rclcpp.hpp"
#include "moveit_msgs/msg/display_trajectory.hpp"
#include "sensor_msgs/msg/joint_state.hpp"

class DisplayTrajectoryToJointState : public rclcpp::Node
{

public:
    DisplayTrajectoryToJointState()
    : Node("displaytrajectory_to_jointstate")
    {
        sub_ = this->create_subscription<moveit_msgs::msg::DisplayTrajectory>(
            "/display_planned_path", 10,
            std::bind(&DisplayTrajectoryToJointState::callback, this, std::placeholders::_1));

        pub_ = this->create_publisher<sensor_msgs::msg::JointState>(
            "/joint_path_plan", 10);

        RCLCPP_INFO(this->get_logger(), "Converter node started.");
    }

private:
    void callback(const moveit_msgs::msg::DisplayTrajectory::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(),
            "Received DisplayTrajectory message. Trajectories: %ld", msg->trajectory.size());

        if (msg->trajectory.empty()) {
            RCLCPP_WARN(this->get_logger(), "No trajectories in message.");
            return;
        }

        for (size_t t = 0; t < msg->trajectory.size(); ++t)
        {
            const auto &traj = msg->trajectory[t];

            if (traj.joint_trajectory.points.empty()) {
                RCLCPP_WARN(this->get_logger(),
                    "Trajectory %ld has no points.", t);
                continue;
            }

            RCLCPP_INFO(this->get_logger(),
                "Processing trajectory %ld with %ld points.",
                t, traj.joint_trajectory.points.size());

            for (size_t p = 0; p < traj.joint_trajectory.points.size(); ++p)
            {
                const auto &pt = traj.joint_trajectory.points[p];

                sensor_msgs::msg::JointState js;

                // ★ time_from_start を JointState の timestamp にコピー
                js.header.stamp.sec = pt.time_from_start.sec;
                js.header.stamp.nanosec = pt.time_from_start.nanosec;

                js.name = traj.joint_trajectory.joint_names;
                js.position = pt.positions;
                js.velocity = pt.velocities;
                js.effort = pt.effort;

                pub_->publish(js);

                RCLCPP_INFO(this->get_logger(),
                    "Published traj %ld point %ld (time_from_start: %u sec, %u nsec)",
                    t, p,
                    js.header.stamp.sec,
                    js.header.stamp.nanosec
                );
            }
        }
    }

    rclcpp::Subscription<moveit_msgs::msg::DisplayTrajectory>::SharedPtr sub_;
    rclcpp::Publisher<sensor_msgs::msg::JointState>::SharedPtr pub_;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DisplayTrajectoryToJointState>());
    rclcpp::shutdown();
    return 0;
}
