#pragma once 

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

#include "game.hpp"
#include <rclcpp/timer.hpp>

class Brrrr_Node : public rclcpp::Node
{
public:
    // constructors
    Brrrr_Node(Game *game);

private:

    // publishers and subscribers
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr test_publisher;
    rclcpp::TimerBase::SharedPtr test_timer;

    void Test_Callback();

private:

    // private variables

    Game *game;

};
