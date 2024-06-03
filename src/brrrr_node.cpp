#include "brrrr_node.hpp"
#include <chrono>
#include <std_msgs/msg/detail/string__struct.hpp>
#include <string>

Brrrr_Node::Brrrr_Node(Game *game)
    :
    Node("brrrr_node"),
    game(game)
{
    using std::placeholders::_1;

    test_publisher = this->create_publisher<std_msgs::msg::String>("test", 1);
    test_timer = this->create_wall_timer(std::chrono::milliseconds(16), std::bind(&Brrrr_Node::Test_Callback, this));
}



void Brrrr_Node::Test_Callback()
{
    auto strout = std_msgs::msg::String();
    strout.data = "number of boids: " + std::to_string(game->number_of_boids);
    test_publisher->publish(strout);
}
