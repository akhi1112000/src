
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <iostream>
#include <functional>
#include <chrono>
#include <memory>



using namespace std;
using namespace std::chrono_literals;
using namespace std::placeholders;


class reader: public rclcpp::Node
{
    public:

    reader():Node("reader")
    {
        Sub_=this->create_subscription<std_msgs::msg::String>("chatter",10,bind(&reader::chatter_back,this,_1));
        
    }

    

    private:

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr Sub_;

    void chatter_back(const std_msgs::msg::String& msg )
    {
        RCLCPP_INFO(this->get_logger(),"i got .... %s",msg.data.c_str());
    }


};

int main(int argc,char ** argv)
{
    rclcpp::init(argc,argv);
    auto node =make_shared<reader>();
    rclcpp::spin(node);
    rclcpp::shutdown();

    return 0;

}