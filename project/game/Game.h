#pragma once

#include <vector>
#include <SDL3/SDL.h>

#include "Engine.h" 
#include "engine/graphic/geometry/mesh/Mesh.h"
#include "game/gameLogic/WorldManager.h"
#include "game/control/InputController.h"

class Game {
public:
    Game();
    ~Game();

    void Run(); 

private:
    void Init();
    void Cleanup();
    void HandleEvents();
    void UpdateLogic(float deltaTime);
    void Render();

    Engine* engine;       
    Mesh* squareMesh;
    Mesh* backgroundMesh;

    bool isRunning;
    bool isPaused;

    Uint64 lastTime;
    float accumulationTime;
    float updateInterval; 

    WorldManager* world;
    InputController* input;
};