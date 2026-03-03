#pragma once
#include <vector>
#include <glm/glm.hpp>

#include "engine/graphic/geometry/mesh/Mesh.h"

class WorldManager {
private:
    int width, height;
    std::vector<std::vector<bool>> grid;
    std::vector<std::vector<bool>> nextGrid;
    
    std::vector<InstanceData> instanceCache;

    int CountNeighbors(int x, int y);

public:
    WorldManager(int w, int h);
    
    void Update();
    void ToggleCell(int x, int y);
    void Randomize(float density);
    void Clear();

    bool SetCellAlive(int x, int y);
    bool SetCellDead(int x, int y);


    int GetWidth() const { return width; }
    int GetHeight() const { return height;}

    const std::vector<InstanceData>& GenerateInstanceData(); 
};