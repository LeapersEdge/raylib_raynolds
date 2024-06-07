#include "MyGUI.h"
#include "global_defines.hpp"
#include "imgui.h"
#include <cmath>
#include <cstdio>
#include <raylib.h>
#include <iostream>
#include <string>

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
    Render_Individual_Boat_Draw_Settings();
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

    ImGui::SliderInt("Number of boids", &game->number_of_boids, 0, game->MAX_NUMBER_OF_BOIDS); 
    ImGui::SameLine();
    HelpMarker("Number of boids that are visualized, if reduced, it will remove boids, if increased, it will spawn boids on random location on the screen.");

    ImGui::SliderFloat("Cohesion visual range", &game->cohesion_visual_field_radius, 0, 25.0f); 
    ImGui::SameLine();
    HelpMarker("Radius of rangine (in meter units, meter per pixels is defined in another setting) within which a boid can see other boids for cohesion calculations.");
    
    ImGui::SliderFloat("Avoidence visual range", &game->avoidence_visual_field_radius, 0, 25.0f); 
    ImGui::SameLine();
    HelpMarker("Radius of rangine (in meter units, meter per pixels is defined in another setting) within which a boid can see other boids for avoidence calculations.");
    
    ImGui::SliderFloat("Alignment visual range", &game->alignment_visual_field_radius, 0, 25.0f);
    ImGui::SameLine();
    HelpMarker("Radius of rangine (in meter units, meter per pixels is defined in another setting) within which a boid can see other boids for alignment calculations.");
   
    ImGui::SliderFloat("Containment field margin", &game->containment_field_margin, 0.0f, 15.0f);
    ImGui::SameLine();
    HelpMarker("Margin from each edge of the screen within which the boid will start getting affected by turn factor to stay within screen limits");

    ImGui::InputDouble("Cohesion delta factor", &game->cohesion_factor);
    ImGui::SameLine();
    HelpMarker("Factor which will determine how much of the delta between cohesion (center of all boid positions within visual range) will be tried to match.");

    ImGui::InputDouble("Avoidence delta factor", &game->avoidence_factor);
    ImGui::SameLine();
    HelpMarker("Factor which will determine how much of the delta between avoidence (running away from other boids) will be tried to match.");
    
    ImGui::InputDouble("Alignment delta factor", &game->alignment_factor);
    ImGui::SameLine();
    HelpMarker("Factor which will determine how much of the delta between alignment (average of velocity vectors within visual range) will be tried to match.");

    ImGui::InputDouble("Turn factor", &game->turn_factor);
    ImGui::SameLine();
    HelpMarker("Rate at which velocity will be changed if boid is within containment margin, or better said, if boid is within margin from the edge of the screen");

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
    ImGui::SameLine();
    HelpMarker("Number of pixels on screen it takes to be considered 1 meter.");

    ImGui::SliderInt("Simulation speed", &game->simulation_speed, 0, 25);
    ImGui::SameLine();
    HelpMarker("How many simulation steps will be done within 1 Update loop or in other words in 1 frame.");

    ImGui::SliderFloat("Minimal speed", &game->minimal_speed, 0.0f, game->speed_limit);
    ImGui::SameLine();
    HelpMarker("Minimal speed of each individual boid.");
    
    ImGui::InputDouble("Angular power", &game->angular_power);
    ImGui::SameLine();
    HelpMarker("Power of rate at which an individual boid can change their angle trying to match desired speed. (angular velocity factor)");

    ImGui::Checkbox("Angular system", &game->behave_angular_velocity);
    ImGui::SameLine();
    HelpMarker("If on, boids will behave with angular velocity system.");

    ImGui::End();
}

void MyGUI::Render_Individual_Boat_Draw_Settings()
{
    ImGui::Begin("Boid Render Settings");
    ImGui::Text("Toggle");
    ImGui::SameLine();
    if (ImGui::Button("^ all"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_visual_field[i] ^= 1;
            game->draw_boids_alignment_visual_field[i] ^= 1;
            game->draw_boids_avoidence_visual_field[i] ^= 1;
            game->draw_boids_cohesion_acceleration_vec[i] ^= 1;
            game->draw_boids_alignment_acceleration_vec[i] ^= 1;
            game->draw_boids_avoidence_acceleration_vec[i] ^= 1;
            game->draw_boids_total_acceleration_vec[i] ^= 1;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("^ all visual field ranges"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_visual_field[i] ^= 1;
            game->draw_boids_alignment_visual_field[i] ^= 1;
            game->draw_boids_avoidence_visual_field[i] ^= 1;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("^ all accelerations"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_acceleration_vec[i] ^= 1;
            game->draw_boids_alignment_acceleration_vec[i] ^= 1;
            game->draw_boids_avoidence_acceleration_vec[i] ^= 1;
            game->draw_boids_total_acceleration_vec[i] ^= 1;
        }
    }

    ImGui::Text("Off   ");
    ImGui::SameLine();
    if (ImGui::Button("- all"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_visual_field[i] = false;
            game->draw_boids_alignment_visual_field[i] = false;
            game->draw_boids_avoidence_visual_field[i] = false;
            game->draw_boids_cohesion_acceleration_vec[i] = false;
            game->draw_boids_alignment_acceleration_vec[i] = false;
            game->draw_boids_avoidence_acceleration_vec[i] = false;
            game->draw_boids_total_acceleration_vec[i] = false;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("- all visual field ranges"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_visual_field[i] = false;
            game->draw_boids_alignment_visual_field[i] = false;
            game->draw_boids_avoidence_visual_field[i] = false;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("- all accelerations"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_acceleration_vec[i] = false;
            game->draw_boids_alignment_acceleration_vec[i] = false;
            game->draw_boids_avoidence_acceleration_vec[i] = false;
            game->draw_boids_total_acceleration_vec[i] = false;
        }
    }

    ImGui::Text("On    ");
    ImGui::SameLine();
    if (ImGui::Button("+ all"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_visual_field[i] = true;
            game->draw_boids_alignment_visual_field[i] = true;
            game->draw_boids_avoidence_visual_field[i] = true;
            game->draw_boids_cohesion_acceleration_vec[i] = true;
            game->draw_boids_alignment_acceleration_vec[i] = true;
            game->draw_boids_avoidence_acceleration_vec[i] = true;
            game->draw_boids_total_acceleration_vec[i] = true;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("+ all visual field ranges"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_visual_field[i] = true;
            game->draw_boids_alignment_visual_field[i] = true;
            game->draw_boids_avoidence_visual_field[i] = true;
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("+ all accelerations"))
    {
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
        {
            game->draw_boids_cohesion_acceleration_vec[i] = true;
            game->draw_boids_alignment_acceleration_vec[i] = true;
            game->draw_boids_avoidence_acceleration_vec[i] = true;
            game->draw_boids_total_acceleration_vec[i] = true;
        }
    }

    ImGui::NewLine();

    ImGui::Text("Cohesion ");
    if (ImGui::Button("^ all visual field coh"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_cohesion_visual_field[i] ^= 1;
    ImGui::SameLine();
    if (ImGui::Button("- all visual field coh"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_cohesion_visual_field[i] = false;
    ImGui::SameLine();
    if (ImGui::Button("+ all visual field coh"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_cohesion_visual_field[i] = true;
    if (ImGui::Button("^ all acceleration coh"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_cohesion_acceleration_vec[i] ^= 1;
    ImGui::SameLine();
    if (ImGui::Button("- all acceleration coh"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_cohesion_acceleration_vec[i] = false;
    ImGui::SameLine();
    if (ImGui::Button("+ all acceleration coh"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_cohesion_acceleration_vec[i] = true;
   
    ImGui::Text("Avoidence");
    if (ImGui::Button("^ all visual field avo"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_avoidence_visual_field[i] ^= 1;
    ImGui::SameLine();
    if (ImGui::Button("- all visual field avo"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_avoidence_visual_field[i] = false;
    ImGui::SameLine();
    if (ImGui::Button("+ all visual field avo"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_avoidence_visual_field[i] = true;
    if (ImGui::Button("^ all acceleration avo"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_avoidence_acceleration_vec[i] ^= 1;
    ImGui::SameLine();
    if (ImGui::Button("- all acceleration avo"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_avoidence_acceleration_vec[i] = false;
    ImGui::SameLine();
    if (ImGui::Button("+ all acceleration avo"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_avoidence_acceleration_vec[i] = true;

    ImGui::Text("Alignment");
    if (ImGui::Button("^ all visual field ali"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_alignment_visual_field[i] ^= 1;
    ImGui::SameLine();
    if (ImGui::Button("- all visual field ali"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_alignment_visual_field[i] = false;
    ImGui::SameLine();
    if (ImGui::Button("+ all visual field ali"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_alignment_visual_field[i] = true;
    if (ImGui::Button("^ all acceleration ali"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_alignment_acceleration_vec[i] ^= 1;
    ImGui::SameLine();
    if (ImGui::Button("- all acceleration ali"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_alignment_acceleration_vec[i] = false;
    ImGui::SameLine();
    if (ImGui::Button("+ all acceleration ali"))
        for (unsigned int i = 0; i < game->MAX_NUMBER_OF_BOIDS; i++)
            game->draw_boids_alignment_acceleration_vec[i] = true;

    ImGui::NewLine();
   
    ImGui::PushItemWidth(150.0f);
    ImGui::InputFloat("Draw acceleration length multiplier", &game->draw_acceleration_scale);
    ImGui::PopItemWidth();

    ImGui::NewLine();

    ImGui::Checkbox("Multithread", &game->multithread);

    ImGui::NewLine();

    for (unsigned int i = 0; i < game->number_of_boids; i++)
    {
        std::string name = "Boid #" + std::to_string(i + 1);
        if (ImGui::CollapsingHeader(name.c_str()))
        {
            ImGui::Checkbox("Render avoidence visual field range", &game->draw_boids_avoidence_visual_field[i]);
            ImGui::Checkbox("Render cohesion visual field range", &game->draw_boids_cohesion_visual_field[i]);
            ImGui::Checkbox("Render alignment visual field range", &game->draw_boids_alignment_visual_field[i]);
            ImGui::NewLine();
            ImGui::Checkbox("Render avoidence acceleration vector", &game->draw_boids_avoidence_acceleration_vec[i]);
            ImGui::Checkbox("Render cohesion acceleration vector", &game->draw_boids_cohesion_acceleration_vec[i]);
            ImGui::Checkbox("Render alignment acceleration vector", &game->draw_boids_alignment_acceleration_vec[i]);
            ImGui::Checkbox("Render total acceleration vector", &game->draw_boids_total_acceleration_vec[i]);
        }
    }
    ImGui::End();
}
