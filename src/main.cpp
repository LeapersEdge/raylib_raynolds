#include "raylib.h"
#include "raylib-cpp.hpp"
#include "game.hpp"
#include "global_defines.hpp"
#include "brrrr_node.hpp"
#include "MyGUI.h"
#include <chrono>
#include <future>

void spin(rclcpp::executors::MultiThreadedExecutor* executor);

int main(int argc, char** argv) 
{
    int screenWidth = 1280;
    int screenHeight = 720;
    int PIXELS_PER_METER = 32;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    raylib::Window window(screenWidth, screenHeight, "brrrr");

    //SetTargetFPS(60);

    raylib::Camera2D cam({0.0f, 0.0f}, {0.0f, 0.0f}, 0.0f, 1.0f);

    unsigned int last_screen_width = GetScreenWidth();
    unsigned int last_screen_height = GetScreenHeight();

    Game game(cam, &last_screen_width, &last_screen_height, &PIXELS_PER_METER);  
    game.Init();

    MyGUI gui(true, &game);

    rclcpp::init(argc, argv);
    rclcpp::executors::MultiThreadedExecutor executor;
    std::shared_ptr<rclcpp::Node> node = std::make_shared<Brrrr_Node>(&game);
    executor.add_node(node);
    auto future_handler = std::async(std::launch::async, spin, &executor);
 
    std::chrono::high_resolution_clock timer;
    std::chrono::time_point<std::chrono::high_resolution_clock> time_stamp_old;
    std::chrono::time_point<std::chrono::high_resolution_clock> time_stamp_now;
    double delta_time;
    time_stamp_old = timer.now();

    while (!window.ShouldClose())
    {
        time_stamp_now = timer.now();
        using ms = std::chrono::duration<float, std::milli>;
        delta_time = std::chrono::duration_cast<ms>(time_stamp_now - time_stamp_old).count() / 1000.0;
        time_stamp_old = time_stamp_now;
        
        last_screen_width = GetScreenWidth();
        last_screen_height = GetScreenHeight();

        game.Update(delta_time);
        
        BeginDrawing();
        BeginMode2D(cam);
        ClearBackground(WHITE);
        game.Render();
        DrawFPS(0, 0);
        EndMode2D();
        gui.Render();
        EndDrawing();
        game.Post_Update();
    }

    // UnloadTexture() and CloseWindow() are called automatically.

    rclcpp::shutdown();

    return 0;
}

void spin(rclcpp::executors::MultiThreadedExecutor* executor)
{
    executor->spin();
}
