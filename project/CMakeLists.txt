cmake_minimum_required(VERSION 3.11)

project(GameTheLife)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_definitions(NDEBUG)
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-3.4.0
)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.3
)

set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL3 glm)

find_package(Vulkan REQUIRED)

if(NOT Vulkan_FOUND)
    message(FATAL_ERROR "Vulkan SDK did not found
    - for Arch Linux download Vulkan SDK 'sudo pacman -S vulkan-devel
    - for Windows download from official LunarF site")
    endif()

add_executable(${PROJECT_NAME}
    game/main.cpp

    engine/core/Window.cpp
    engine/core/Engine.cpp

    engine/graphic/device/VulkanDevice.cpp
    engine/graphic/swapchain/VulkanSwapchain.cpp
    engine/graphic/pipeline/VulkanPipeline.cpp
    engine/graphic/renderpass/VulkanRenderPass.cpp
    engine/graphic/renderer/VulkanRenderer.cpp
    engine/graphic/commands/VulkanCommandPool.cpp
    engine/graphic/sync/VulkanSync.cpp
    engine/graphic/geometry/mesh/Mesh.cpp

    engine/scene/camera/OrthographicCamera.cpp
    engine/scene/camera/PerspectiveCamera.cpp

    game/Game.cpp
    game/gameLogic/WorldManager.cpp
    game/control/GameController.cpp
    game/camera/CameraController.cpp
    game/input/InputReader.cpp
)

target_include_directories(${PROJECT_NAME} PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/graphic"
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/core"
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/device"
    ${Vulkan_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PUBLIC
    Vulkan::Vulkan
    SDL3::SDL3-shared
    glm::glm
)

find_program(GLSLC_EXECUTABLE glslc)
if(NOT GLSLC_EXECUTABLE)
    message(FATAL_ERROR "glslc not found! Please install Vulkan SDK.")
endif()

set(SHADER_SOURCE_DIR "${CMAKE_SOURCE_DIR}/engine/assets/shaders")
set(SHADER_BINARY_DIR "${CMAKE_BINARY_DIR}/shaders")
file(MAKE_DIRECTORY ${SHADER_BINARY_DIR})

set(SHADERS 
    ${SHADER_SOURCE_DIR}/shader.vert
    ${SHADER_SOURCE_DIR}/shader.frag
)

foreach(SHADER ${SHADERS})
    get_filename_component(FILENAME ${SHADER} NAME)
    set(SPV_FILE "${SHADER_BINARY_DIR}/${FILENAME}.spv")
    
    add_custom_command(
        OUTPUT ${SPV_FILE}
        COMMAND ${GLSLC_EXECUTABLE} ${SHADER} -o ${SPV_FILE}
        DEPENDS ${SHADER}
        COMMENT "Compiling ${FILENAME} to SPIR-V"
    )
    list(APPEND SPV_SHADERS ${SPV_FILE})
endforeach()

add_custom_target(Shaders ALL DEPENDS ${SPV_SHADERS})
add_dependencies(${PROJECT_NAME} Shaders)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "$<TARGET_FILE:SDL3::SDL3-shared>" 
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_BINARY_DIR}/shaders"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/shaders"
    COMMENT "Deploying: Copying SDL3.dll and compiled shaders to executable directory"
)