cmake_minimum_required(VERSION 3.19.2)

project(raylib-imgui-template VERSION 0.1)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_DEBUG_INIT "-Wall")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Wall")

#if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
#    add_compile_options(-Wall -Wextra -Wpedantic)
#endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(raylib REQUIRED)
find_package(std_msgs REQUIRED)

# set a path for third-party dir
set(THIRD_PARTY "${CMAKE_CURRENT_SOURCE_DIR}/third_party")

# Your existing code for sources
file(GLOB_RECURSE MY_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${THIRD_PARTY}/Dear-ImGui/*.cpp"
    "${THIRD_PARTY}/rlImGui/*.cpp"
)

add_executable(raylib-imgui-template "${MY_SOURCES}")

target_compile_definitions(raylib-imgui-template PUBLIC ASSETS="${CMAKE_CURRENT_SOURCE_DIR}/assets/")
target_link_libraries(raylib-imgui-template raylib)

ament_target_dependencies(raylib-imgui-template
    rclcpp
    std_msgs
)
target_include_directories(raylib-imgui-template PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include/"
    "${THIRD_PARTY}"
    "${THIRD_PARTY}/raylib/include"
    "${THIRD_PARTY}/raylib-cpp/include"
    "${THIRD_PARTY}/Dear-ImGui"
    "${THIRD_PARTY}/rlImGui"
    "${THIRD_PARTY}/rlImGui/extras"
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
target_compile_features(raylib-imgui-template PUBLIC c_std_99 cxx_std_17)  # Require C99 and C++17



install(TARGETS 
    raylib-imgui-template
    DESTINATION lib/${PROJECT_NAME})

ament_package()
