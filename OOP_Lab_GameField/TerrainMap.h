#pragma once
#include <memory>
#include <vector>
#include "NeutralObjects.h"
#include "Terrain.h"

class GameField;
class GameFieldIterator;

class TerrainMap {
    friend class GameField;
    friend class GameFieldIterator;

public:
    const Terrain* getTerrainAt(int x, int y) const;
    const NeutralObject* getNeutralObjectAt(int x, int y) const;

private:
    struct Cell {
        TerrainProxy terrain{terrainFor(TerrainKind::Plain)}; // внутри клетки terrain имеет тип прокси
        std::unique_ptr<NeutralObject> object;

        Cell() = default;
        Cell(const Cell& other);
        Cell(Cell&& other) noexcept = default;
        Cell& operator=(Cell&& other) noexcept = default;
    };

    TerrainMap(int width, int height);
    TerrainMap(const TerrainMap& other) = default;
    TerrainMap(TerrainMap&& other) noexcept;
    TerrainMap& operator=(TerrainMap&& other) noexcept;

    bool setTerrain(int x, int y, TerrainKind kind, const Unit* occupant);
    bool placeObject(int x, int y, std::unique_ptr<NeutralObject> object);
    bool interactAt(int x, int y, Unit& unit) noexcept;
    bool contains(int x, int y) const noexcept;

    int width;
    int height;
    std::vector<std::vector<Cell>> cells;
};
