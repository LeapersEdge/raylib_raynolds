#include "raylib.h"
#include "raylib-cpp.hpp"
#include "game.hpp"
#include "global_defines.hpp"
#include "brrrr_node.hpp"

int main(int argc, char ** argv) 
{
    int screenWidth = 1280;
    int screenHeight = 720; 

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    raylib::Window window(screenWidth, screenHeight, "brrrr");

    SetTargetFPS(60);

    raylib::Camera2D cam({0.0f, 0.0f}, {0.0f, 0.0f}, 0.0f, 1.0f);

    unsigned int last_screen_width = GetScreenWidth();
    unsigned int last_screen_height = GetScreenHeight();

    Game game(cam, &last_screen_width, &last_screen_height);  
    game.Init();

    rclcpp::init(argc, argv);
    rclcpp::executors::MultiThreadedExecutor executor;
    std::shared_ptr<rclcpp::Node> node = std::make_shared<Brrrr_Node>(&game);
    executor.add_node(node);
    
    while (!window.ShouldClose())
    {
        game.Update();
        
        BeginDrawing();
        BeginMode2D(cam);
        ClearBackground(WHITE);
        game.Render();
        game.Post_Update();
        EndMode2D();
        EndDrawing();
    }

    // UnloadTexture() and CloseWindow() are called automatically.

    rclcpp::shutdown();

    return 0;
}
