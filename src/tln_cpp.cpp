/*  
/   TLN_cpp Inference Node
/   Author: Jackson Yanek
*/

//basic include
#include <cstdio>
#include <memory>
#include <vector>

//messages
#include "sensor_msgs/msg/laser_scan.hpp"
#include "ackermann_msgs/msg/ackermann_drive_stamped.hpp"

//ROS2
#include "rclcpp/rclcpp.hpp"

class TLN_Node : public rclcpp::Node {
  public:
    TLN_Node() : Node("TLN_Node") {
      
      scan_subscriber_ = this->create_subscription<sensor_msgs::msg::LaserScan>("/scan", 10, std::bind(&TLN_Node::scan_callback, this, std::placeholders::_1));

      ack_publisher_ = this->create_publisher<ackermann_msgs::msg::AckermannDriveStamped>("/drive", 10);
    }
  private:
    std::vector<float> scan_buf;

    void scan_callback(const sensor_msgs::msg::LaserScan & msg) {

      scan_buf.assign(msg.ranges.begin(), msg.ranges.end());


      //TODO pass through TF Model 


      publish_ackermann_drive(1.0, next_test_steering_angle());
    }

    void publish_ackermann_drive(float speed, float steering_angle) {
      ackermann_msgs::msg::AckermannDriveStamped msg;

      msg.header.stamp = this->now();

      msg.drive.speed = speed;
      msg.drive.steering_angle = steering_angle;

      ack_publisher_->publish(msg);
    }

    //TODO scrap this when inference works
    float next_test_steering_angle() {
      static float angle = 0.0f;
      static float step  = 0.02f;

      angle += step;
      if (angle >= 0.52f || angle <= -0.52f) {
        step = -step;  // reverse direction at bounds
      }
      return angle;
    }
    
    rclcpp::Subscription<sensor_msgs::msg::LaserScan>::SharedPtr scan_subscriber_;
    rclcpp::Publisher<ackermann_msgs::msg::AckermannDriveStamped>::SharedPtr ack_publisher_;
};


int main(int argc, char ** argv)
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TLN_Node>());
  rclcpp::shutdown();
  return 0;
}
