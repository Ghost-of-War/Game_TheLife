    #include "Game.h"
    #include "geometry/Vertex.h"
    #include <iostream>

    Game::Game() : engine(nullptr), squareMesh(nullptr), backgroundMesh(nullptr), world(nullptr), input(nullptr) {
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
    float halfW = settings.width / 2.0f;
    float halfH = settings.height / 2.0f;
    engine->SetCamera(OrthographicCamera(-halfW, halfW, -halfH, halfH));
    
    std::visit([](auto& camera) { 
        camera.SetPosition(glm::vec3(0.0f, 0.0f, 1.0f)); 
    }, engine->GetCamera());
    world = new WorldManager(250, 256);

    std::vector<uint16_t> indices = { 0, 1, 2, 2, 3, 0 };

    std::vector<Vertex> bgVerts = {
        {{-1001000.0f, -1001000.0f, 0.1f}, {-1.0f, -1.0f, -1.0f}},
        {{ 1001000.0f, -1001000.0f, 0.1f}, {-1.0f, -1.0f, -1.0f}},
        {{ 1001000.0f,  1001000.0f, 0.1f}, {-1.0f, -1.0f, -1.0f}},
        {{-1001000.0f,  1001000.0f, 0.1f}, {-1.0f, -1.0f, -1.0f}}
    };
    std::vector<InstanceData> bgInstance = { {glm::vec3(0.0f), glm::vec3(-1.0f)} }; 
    backgroundMesh = new Mesh(engine->GetDevice(), bgVerts, indices, bgInstance);

    std::vector<Vertex> cellVerts = {
        {{-7.0f, -7.0f, 0.2f}, {0.2f, 0.8f, 0.2f}},
        {{ 7.0f, -7.0f, 0.2f}, {0.2f, 0.8f, 0.2f}},
        {{ 7.0f,  7.0f, 0.2f}, {0.2f, 0.8f, 0.2f}},
        {{-7.0f,  7.0f, 0.2f}, {0.2f, 0.8f, 0.2f}}
    };

    std::vector<InstanceData> initialInstances = world->GenerateInstanceData();

    squareMesh = new Mesh(engine->GetDevice(), cellVerts, indices, initialInstances);

    isRunning = true;
    lastTime = SDL_GetTicks();
}

void Game::Run() 
{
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

void Game::HandleEvents() 
{
    float cameraSpeed = 2.0f; 
    int numKeys;
    const bool* state = SDL_GetKeyboardState(&numKeys);

    if (state[SDL_SCANCODE_W]) {
        std::visit([cameraSpeed](auto& camera) { camera.MoveForward(cameraSpeed); }, engine->GetCamera());
    }
    if (state[SDL_SCANCODE_S]) {
        std::visit([cameraSpeed](auto& camera) { camera.MoveForward(-cameraSpeed); }, engine->GetCamera());
    }
    if (state[SDL_SCANCODE_A]) {
        std::visit([cameraSpeed](auto& camera) { camera.MoveRight(-cameraSpeed); }, engine->GetCamera());
    }
    if (state[SDL_SCANCODE_D]) {
        std::visit([cameraSpeed](auto& camera) { camera.MoveRight(cameraSpeed); }, engine->GetCamera());
    }

    float mouseX, mouseY;
    Uint32 mouseState = SDL_GetMouseState(&mouseX, &mouseY);

    bool isLeftPressed = (mouseState & SDL_BUTTON_LMASK);
    bool isRightPressed = (mouseState & SDL_BUTTON_RMASK);

    if (isLeftPressed || isRightPressed) {
        int windowW = engine->GetWindow().getWidth();
        int windowH = engine->GetWindow().getHeight();
        glm::vec3 camPos = std::visit([](auto& camera) { 
            return camera.GetPosition(); 
        }, engine->GetCamera());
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

        if (stateChanged) 
        {
            std::vector<InstanceData> clickInstances = world->GenerateInstanceData();
            squareMesh->UpdateInstances(clickInstances);
            std::cout << "[DEBUG] Click! ScreenPos: " << worldX << ", " << worldY 
                      << " -> GridIndex: [" << gridX << ", " << gridY << "]\n";
        }
    }

    static bool tabPressedLastFrame = false;
    bool isTabPressed = state[SDL_SCANCODE_Q];

    if (isTabPressed && !tabPressedLastFrame) {
        is3DMode = !is3DMode;

        if (is3DMode) {
            float aspect = (float)engine->GetWindow().getWidth() / (float)engine->GetWindow().getHeight();
            engine->SetCamera(PerspectiveCamera(45.0f, aspect));
            
            std::visit([](auto& camera) { 
                camera.SetPosition(glm::vec3(0.0f, 0.0f, 1500.0f)); 
            }, engine->GetCamera());

            std::cout << "[CAMERA] Switched to 3D Perspective Mode\n";
        } else {
            float halfW = engine->GetWindow().getWidth() / 2.0f;
            float halfH = engine->GetWindow().getHeight() / 2.0f;
            engine->SetCamera(OrthographicCamera(-halfW, halfW, -halfH, halfH));
            
            std::visit([](auto& camera) { 
                camera.SetPosition(glm::vec3(0.0f, 0.0f, 100.0f)); 
            }, engine->GetCamera());

            std::cout << "[CAMERA] Switched to 2D Orthographic Mode\n";
        }
    }
    tabPressedLastFrame = isTabPressed;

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
                
            std::vector<InstanceData> newInstances = world->GenerateInstanceData();

            squareMesh->UpdateInstances(newInstances);
                
            accumulationTime = 0.0f;
        }
    }
}

void Game::Render() 
{

    int windowW = engine->GetWindow().getWidth();
    int windowH = engine->GetWindow().getHeight();

    std::visit([windowW, windowH](auto& camera) { 
        camera.UpdateProjection((float)windowW, (float)windowH); 
    }, engine->GetCamera());

    glm::mat4 viewMatrix = std::visit([](auto& camera) { 
        return camera.GetViewMatrix(); 
    }, engine->GetCamera());

    glm::mat4 projMatrix = std::visit([](auto& camera) { 
        return camera.GetProjectionMatrix(); 
    }, engine->GetCamera());
    
    std::vector<Mesh*> meshesToDraw;
    
    meshesToDraw.push_back(backgroundMesh);
    meshesToDraw.push_back(squareMesh);
    
    engine->Render(meshesToDraw);
}

void Game::Cleanup() 
{
    if (engine) engine->WaitIdle();
        
    if (squareMesh) { delete squareMesh; squareMesh = nullptr; }
    if (backgroundMesh) { delete backgroundMesh; backgroundMesh = nullptr; }
    if (world) { delete world; world = nullptr; }
    if (input) { delete input; input = nullptr; }
    if (engine) { delete engine; engine = nullptr; }
}