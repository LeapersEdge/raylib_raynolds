#include "MyGUI.h"
#include "global_defines.hpp"
#include "imgui.h"
#include <cmath>
#include <raylib.h>
#include <iostream>

MyGUI::MyGUI(bool dark_theme, Game* game)
    :
    open_main_dockspace(true),
    game(game)
{
    rlImGuiSetup(dark_theme);

    // enabling docking for dockerspaces
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    main_dockspace_flags = ImGuiDockNodeFlags_PassthruCentralNode;
}

void MyGUI::Render()
{
    rlImGuiBegin();

    // render gui ----------------------
    
    // setting up main windoow (dockable and main menu bar)
    Setup_Main_Docking_Window(&open_main_dockspace);

    Render_Game_Variables_Window();
    // ImGui::ShowDemoWindow();
    

    // ---------------------------------

    rlImGuiEnd();
}

void MyGUI::Shutdown()
{
    rlImGuiShutdown();
}

void MyGUI::HelpMarker(const char *desc)
{
    ImGui::TextDisabled("(?)");
    if (ImGui::BeginItemTooltip())
    {
        ImGui::PushTextWrapPos(ImGui::GetFontSize() * 35.0f);
        ImGui::TextUnformatted(desc);
        ImGui::PopTextWrapPos();
        ImGui::EndTooltip();
    }
}

void MyGUI::Setup_Main_Docking_Window(bool* open)
{
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDocking;
    const ImGuiViewport* viewport = ImGui::GetMainViewport();

    // setting up viewpoint
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

    // setting up flags
    window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove;
    window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
    window_flags |= ImGuiWindowFlags_NoBackground;
    
    // removing padding just in case
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    // creating dockspace
    ImGui::Begin("Dockspace", open, window_flags);

    ImGui::PopStyleVar();
    ImGui::PopStyleVar(2);
    
    // submit the dockspace
    ImGuiIO& io = ImGui::GetIO();
    if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable)
    {
        ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
        ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), main_dockspace_flags);
    }
    else
    {
        std::cout << "ERROR: Docking is not enabled! See Demo > Configuration.\n";
        std::cout << "Set io.ConfigFlags |= ImGuiConfigFlags_DockingEnable in your code.\n";
    }

    ImGui::End();
}

void MyGUI::Render_Game_Variables_Window()
{
    ImGui::Begin("Parameters");

    ImGui::SliderInt("Number of boids", &game->number_of_boids, 0, 50); 
    ImGui::SameLine();
    HelpMarker("Number of boids that are visualized, if reduced, it will remove boids, if increased, it will spawn boids on random location on the screen.");

    ImGui::SliderFloat("Cohesion visual range", &game->cohesion_visual_field_radius, 0, 20.0f); 
    ImGui::SameLine();
    HelpMarker("Radius of rangine (in pixel units) within which a boid can see other boids for cohesion calculations.");
    
    ImGui::SliderFloat("Avoidence visual range", &game->avoidence_visual_field_radius, 0, 20.0f); 
    ImGui::SameLine();
    HelpMarker("Radius of rangine (in pixel units) within which a boid can see other boids for avoidence calculations.");
    
    ImGui::SliderFloat("Alignment visual range", &game->alignment_visual_field_radius, 0, 20.0f);
    ImGui::SameLine();
    HelpMarker("Radius of rangine (in pixel units) within which a boid can see other boids for alignment calculations.");
    
    ImGui::InputDouble("Cohesion delta factor", &game->cohesion_factor);
    ImGui::SameLine();
    HelpMarker("Factor which will determine how much of the delta between cohesion (center of all boid positions within visual range) will be tried to match.");

    ImGui::InputDouble("Avoidence delta factor", &game->avoidence_factor);
    ImGui::SameLine();
    HelpMarker("Factor which will determine how much of the delta between avoidence (running away from other boids) will be tried to match.");
    
    ImGui::InputDouble("Alignment delta factor", &game->alignment_factor);
    ImGui::SameLine();
    HelpMarker("Factor which will determine how much of the delta between alignment (average of velocity vectors within visual range) will be tried to match.");

    ImGui::InputDouble("Speed limit", &game->speed_limit);
    ImGui::SameLine();
    HelpMarker("Literally just limits the maximum speed of each individual boid.");

    if (ImGui::SliderFloat("Side view angle", &game->side_angel_view_degrees, 0.0f, 180.0f))
    {
        game->side_angel_view = game->side_angel_view_degrees / 180.0f * M_PIf;
    }
    ImGui::SameLine();
    HelpMarker("All boids have their viewing radius, side view angle is degrees that will be visible in view radius from in front of the boid. \n\nIMPORTANT: boids looks within side view angle from each side centered on current direction it is heading twords (velocity). \nExample: if side view angle is 130°, total view angle will be 260° with 100° deadzone centered behind the boid");

    ImGui::SliderInt("Pixels per meter", &*game->PIXELS_PER_METER, 0, 256);        

    ImGui::End();
}
