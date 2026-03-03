#include "WorldManager.h"
#include <random>
#include <algorithm>

WorldManager::WorldManager(int w, int h) : width(w), height(h) {
    grid.resize(height, std::vector<bool>(width, false));
    nextGrid.resize(height, std::vector<bool>(width, false));
}

int WorldManager::CountNeighbors(int x, int y) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;

            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                if (grid[ny][nx]) count++;
            }
        }
    }
    return count;
}

void WorldManager::Update() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            int neighbors = CountNeighbors(x, y);
            bool isAlive = grid[y][x];

            if (isAlive) {
                nextGrid[y][x] = (neighbors == 2 || neighbors == 3);
            } else {
                nextGrid[y][x] = (neighbors == 3);
            }
        }
    }
    grid.swap(nextGrid);
}

void WorldManager::ToggleCell(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        grid[y][x] = !grid[y][x];
    }
}

void WorldManager::Randomize(float density) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(0.0f, 1.0f);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            grid[y][x] = (dist(gen) < density);
        }
    }
}

void WorldManager::Clear() {
    for (auto& row : grid) {
        std::fill(row.begin(), row.end(), false);
    }
}

const std::vector<InstanceData>& WorldManager::GenerateInstanceData() {
    instanceCache.clear();
    
    float step = 16.0f;
    float gridLeftEdge = -(width / 2.0f) * step; 
    float gridTopEdge  = -(height / 2.0f) * step; 
    
    float startX = gridLeftEdge + (step / 2.0f);
    float startY = gridTopEdge  + (step / 2.0f);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            InstanceData data;
            
            data.position = glm::vec3(startX + (x * step), startY + (y * step), 0.0f);
            
            if (grid[y][x]) {
                data.color = glm::vec3(0.2f, 0.8f, 0.2f);
            } else {
                data.color = glm::vec3(0.05f, 0.05f, 0.05f);
            }
            
            instanceCache.push_back(data);
        }
    }
    return instanceCache;
}

bool WorldManager::SetCellAlive(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        if (!grid[y][x]) {
            grid[y][x] = true;
            return true;
        }
    }
    return false; 
}

bool WorldManager::SetCellDead(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        if (grid[y][x]) {
            grid[y][x] = false;
            return true;
        }
    }
    return false;
}