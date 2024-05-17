#pragma once 

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"

#include "game.hpp"

class Brrrr_Node : public rclcpp::Node
{
public:
    // constructors
    Brrrr_Node(Game *game);

private:

    // publishers and subscribers

private:

    // private variables

    Game *game;

};
