#include <rclcpp/rclcpp.hpp>
#include <sensor_msgs/msg/image.hpp>
#include <std_msgs/msg/string.hpp>
#include <cv_bridge/cv_bridge.h>
#include <opencv2/opencv.hpp>

class ColorDetector : public rclcpp::Node
{
public:
    ColorDetector() : Node("color_detector")
    {
        // 카메라 이미지 구독
        image_sub_ = this->create_subscription<sensor_msgs::msg::Image>(
            "/image_raw", 10,
            std::bind(&ColorDetector::image_callback, this, std::placeholders::_1));

        // 판단 결과 퍼블리시
        color_pub_ = this->create_publisher<std_msgs::msg::String>("/present_color", 10);

        RCLCPP_INFO(this->get_logger(), "Color Detector Node Started");
    }

private:
    rclcpp::Subscription<sensor_msgs::msg::Image>::SharedPtr image_sub_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr color_pub_;

    void image_callback(const sensor_msgs::msg::Image::SharedPtr msg)
    {
        // ROS → OpenCV 변환
        cv::Mat frame = cv_bridge::toCvCopy(msg, "bgr8")->image;

        // grayscale 변환
        cv::Mat gray;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);

        // 평균 밝기 계산
        double mean_value = cv::mean(gray)[0];

        std_msgs::msg::String result;

        if (mean_value > 127)
            result.data = "WHITE";
        else
            result.data = "BLACK";

        color_pub_->publish(result);

        RCLCPP_INFO(this->get_logger(), "Detected: %s (brightness: %.2f)", result.data.c_str(), mean_value);
    }
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<ColorDetector>());
    rclcpp::shutdown();
    return 0;
}
