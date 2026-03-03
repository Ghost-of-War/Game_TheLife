    #include "Game.h"
    #include "geometry/Vertex.h"
    #include <iostream>

    Game::Game() : engine(nullptr), squareMesh(nullptr), world(nullptr), input(nullptr) {
        isRunning = false;
        isPaused = true;
        lastTime = 0;
        accumulationTime = 0.0f;
        updateInterval = 0.1f;
    }

    Game::~Game() {
        Cleanup();
    }

    void Game::Init() {
        WindowSettings settings{"Gh0stEngine - The Life", 1280, 720};
        engine = new Engine(settings);

        world = new WorldManager(250, 256);

        std::vector<Vertex> vertices = {
            {{-7.0f, -7.0f, 0.0f}, {0.2f, 0.8f, 0.2f}},
            {{ 7.0f, -7.0f, 0.0f}, {0.2f, 0.8f, 0.2f}},
            {{ 7.0f,  7.0f, 0.0f}, {0.2f, 0.8f, 0.2f}},
            {{-7.0f,  7.0f, 0.0f}, {0.2f, 0.8f, 0.2f}}
        };
        std::vector<uint16_t> indices = { 0, 1, 2, 2, 3, 0 };

        const auto& initialInstances = world->GenerateInstanceData();

        squareMesh = new Mesh(engine->GetDevice(), vertices, indices, initialInstances);

        isRunning = true;
        lastTime = SDL_GetTicks();
        
        std::cout << "--- Game Resources Initialized! ---" << std::endl;
    }

    void Game::Run() {
        Init();

        while (isRunning && engine->Update()) {
            
            Uint64 currentTime = SDL_GetTicks();
            float deltaTime = (currentTime - lastTime) / 1000.0f;
            lastTime = currentTime;

            HandleEvents();
            UpdateLogic(deltaTime);
            Render();
        }

        Cleanup();
    }

    void Game::HandleEvents() {
        float cameraSpeed = 5.0f;
        int numKeys;
        const bool* state = SDL_GetKeyboardState(&numKeys);

        if (state[SDL_SCANCODE_W]) engine->GetCamera().Move(0.0f, cameraSpeed);
        if (state[SDL_SCANCODE_S]) engine->GetCamera().Move(0.0f, -cameraSpeed);
        if (state[SDL_SCANCODE_A]) engine->GetCamera().Move(-cameraSpeed, 0.0f);
        if (state[SDL_SCANCODE_D]) engine->GetCamera().Move(cameraSpeed, 0.0f);

        float mouseX, mouseY;
    Uint32 mouseState = SDL_GetMouseState(&mouseX, &mouseY);

    bool isLeftPressed = (mouseState & SDL_BUTTON_LMASK);
    bool isRightPressed = (mouseState & SDL_BUTTON_RMASK);

    if (isLeftPressed || isRightPressed) {
        int windowW = engine->GetWindow().getWidth();
        int windowH = engine->GetWindow().getHeight();
        glm::vec3 camPos = engine->GetCamera().GetPosition();

        float worldX = (mouseX - (windowW / 2.0f)) + camPos.x;
        float worldY = -(mouseY - (windowH / 2.0f)) + camPos.y;

        float step = 16.0f; 
        int columns = world->GetWidth();
        int rows = world->GetHeight();
        
        float gridLeftEdge = -(columns / 2.0f) * step; 
        float gridTopEdge  = -(rows / 2.0f) * step;

        int gridX = static_cast<int>(std::floor((worldX - gridLeftEdge) / step));
        int gridY = static_cast<int>(std::floor((worldY - gridTopEdge) / step));

        bool stateChanged = false;

        if (isLeftPressed) {
            stateChanged = world->SetCellAlive(gridX, gridY);
        } else if (isRightPressed) {
            stateChanged = world->SetCellDead(gridX, gridY);
        }

        if (stateChanged) {
            squareMesh->UpdateInstances(world->GenerateInstanceData());
        }
    }

        static bool spacePressedLastFrame = false;
        bool isSpacePressed = state[SDL_SCANCODE_SPACE];
        
        if (isSpacePressed && !spacePressedLastFrame) {
            isPaused = !isPaused;
            std::cout << (isPaused ? "PAUSED" : "PLAYING") << std::endl;
        }
        spacePressedLastFrame = isSpacePressed;
    }

    void Game::UpdateLogic(float deltaTime) {
        if (!isPaused) {
            accumulationTime += deltaTime;

            if (accumulationTime >= updateInterval) {
                
                world->Update();
                
                squareMesh->UpdateInstances(world->GenerateInstanceData());
                
                accumulationTime = 0.0f;
            }
        }
    }

    void Game::Render() {
        engine->Render(*squareMesh);
    }

    void Game::Cleanup() {
        if (engine) engine->WaitIdle();
        
        if (squareMesh) { delete squareMesh; squareMesh = nullptr; }
        if (world) { delete world; world = nullptr; }
        if (input) { delete input; input = nullptr; }
        if (engine) { delete engine; engine = nullptr; }
    }