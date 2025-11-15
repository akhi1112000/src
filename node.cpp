
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <iostream>
#include <functional>
#include <chrono>
#include <memory>



using namespace std;
using namespace std::chrono_literals;


class chatter: public rclcpp::Node
{
    public:

    chatter():Node("time"),count_(0)
    {
        pub_=this->create_publisher<std_msgs::msg::String>("chatter",10);
        timer_=this->create_wall_timer(1s,bind(&chatter::call_back,this));

    }

    

    private:

    rclcpp::TimerBase::SharedPtr timer_;
    size_t count_;

    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr pub_;

    std_msgs::msg::String msg_;

    void call_back()
    {
        msg_.data="akhi"+ std::to_string(this->count_++);
        RCLCPP_INFO(this->get_logger(),"say hi ...............%ld",count_);
        this->pub_->publish(msg_);

    }
    

};

int main(int argc,char ** argv)
{
    rclcpp::init(argc,argv);
    auto node =make_shared<chatter>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;

}