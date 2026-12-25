#include "rclcpp/rclcpp.hpp"
#include "moveit_msgs/msg/display_trajectory.hpp"
#include "sensor_msgs/msg/joint_state.hpp"
#include "trajectory_msgs/msg/joint_trajectory.hpp"

class DisplayTrajectoryToJointTrajectoryNode : public rclcpp::Node
{
public:
    DisplayTrajectoryToJointTrajectoryNode()
    : Node("display_trajectory_to_joint_trajectory")
    {
        const auto input_topic =
            this->declare_parameter<std::string>("input_topic", "/zx200/display_planned_path");
        const auto output_topic =
            this->declare_parameter<std::string>("output_topic", "/output/zx200_joint__plan");

        sub_ = this->create_subscription<moveit_msgs::msg::DisplayTrajectory>(
            input_topic, 10,
            std::bind(&DisplayTrajectoryToJointTrajectoryNode::callback, this, std::placeholders::_1));

        pub_ = this->create_publisher<trajectory_msgs::msg::JointTrajectory>(
            output_topic, 10);

        RCLCPP_INFO(this->get_logger(), "Converter node started. (%s -> %s)",
                    sub_->get_topic_name(), pub_->get_topic_name());
    }


private:
    void callback(const moveit_msgs::msg::DisplayTrajectory::SharedPtr msg)
    {
        RCLCPP_INFO(this->get_logger(),
                    "Received DisplayTrajectory (trajectories: %ld)", msg->trajectory.size());

        if (msg->trajectory.empty()) {
            RCLCPP_WARN(this->get_logger(), "No trajectories in message.");
            return;
        }

        // MoveIt の DisplayTrajectory は複数 trajectory を含む場合がある
        for (size_t t = 0; t < msg->trajectory.size(); ++t)
        {
            const auto &traj_in = msg->trajectory[t].joint_trajectory;

            if (traj_in.points.empty()) {
                RCLCPP_WARN(this->get_logger(), "Trajectory %ld has no points.", t);
                continue;
            }

            trajectory_msgs::msg::JointTrajectory traj_out;

            traj_out.joint_names = traj_in.joint_names;
            traj_out.points      = traj_in.points;

            // Publish
            pub_->publish(traj_out);

            RCLCPP_INFO(this->get_logger(),
                "Published JointTrajectory (traj %ld, points: %ld)",
                t, traj_out.points.size());
        }
    }

    rclcpp::Subscription<moveit_msgs::msg::DisplayTrajectory>::SharedPtr sub_;
    rclcpp::Publisher<trajectory_msgs::msg::JointTrajectory>::SharedPtr pub_;
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<DisplayTrajectoryToJointTrajectoryNode>());
    rclcpp::shutdown();
    return 0;
}
