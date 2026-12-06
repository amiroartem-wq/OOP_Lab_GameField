#include "TerrainMap.h"
#include <utility>

TerrainMap::Cell::Cell(const Cell& other)
    : terrain(other.terrain), object(other.object ? other.object->clone() : nullptr) {}

TerrainMap::TerrainMap(int width, int height) : width(width), height(height), cells(height) {
    for (auto& row : cells) {
        row.resize(width);
    }
}

TerrainMap::TerrainMap(TerrainMap&& other) noexcept
    : width(std::exchange(other.width, 0)), height(std::exchange(other.height, 0)),
      cells(std::move(other.cells)) {}

TerrainMap& TerrainMap::operator=(TerrainMap&& other) noexcept {
    width = std::exchange(other.width, 0);
    height = std::exchange(other.height, 0);
    cells = std::move(other.cells);
    return *this;
}

bool TerrainMap::contains(int x, int y) const noexcept {
    return x >= 0 && x < width && y >= 0 && y < height;
}

const Terrain* TerrainMap::getTerrainAt(int x, int y) const {
    return contains(x, y) ? &cells[y][x].terrain : nullptr;
}

const NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) const {
    return contains(x, y) ? cells[y][x].object.get() : nullptr;
}

bool TerrainMap::setTerrain(int x, int y, TerrainKind kind, const Unit* occupant) {
    if (!contains(x, y)) {
        return false;
    }
    const TerrainProxy replacement(terrainFor(kind));
    if (occupant && !replacement.canEnter(*occupant)) {
        return false;
    }
    cells[y][x].terrain = replacement;
    return true;
}

bool TerrainMap::placeObject(int x, int y, std::unique_ptr<NeutralObject> object) {
    if (!contains(x, y) || !object || cells[y][x].object) {
        return false;
    }
    cells[y][x].object = std::move(object);
    return true;
}

bool TerrainMap::interactAt(int x, int y, Unit& unit) noexcept {
    auto& cell = cells[y][x];
    return cell.object && cell.object->interact(unit);
}
