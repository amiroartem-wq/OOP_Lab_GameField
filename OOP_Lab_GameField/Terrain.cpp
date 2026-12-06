#include "Terrain.h"
#include "Units.h"
#include <stdexcept>

namespace {
    class Plain final : public Terrain {
        bool canEnter(const Unit&) const noexcept override { return true; }
        double speedMultiplier(const Unit&) const noexcept override { return 1.0; }
        int defenseBonus(const Unit&) const noexcept override { return 0; }
        char symbol() const noexcept override { return '.'; }
    };

    class Forest final : public Terrain {
        bool canEnter(const Unit& unit) const noexcept override {
            return unit.getCategory() != UnitCategory::Cavalry;
        }
        double speedMultiplier(const Unit& unit) const noexcept override {
            return unit.getCategory() == UnitCategory::Archer ? 0.75 : 0.5;
        }
        int defenseBonus(const Unit& unit) const noexcept override {
            return unit.getCategory() == UnitCategory::Archer ? 8 : 4;
        }
        char symbol() const noexcept override { return '*'; }
    };

    class Swamp final : public Terrain {
        bool canEnter(const Unit&) const noexcept override { return true; }
        double speedMultiplier(const Unit& unit) const noexcept override {
            return unit.getCategory() == UnitCategory::Cavalry ? 0.25 : 0.5;
        }
        int defenseBonus(const Unit&) const noexcept override { return 0; }
        char symbol() const noexcept override { return '~'; }
    };
}

const Terrain& terrainFor(TerrainKind kind) {
    static const Plain plain;
    static const Forest forest;
    static const Swamp swamp;
    switch (kind) {
        case TerrainKind::Plain: return plain;
        case TerrainKind::Forest: return forest;
        case TerrainKind::Swamp: return swamp;
    }
    throw std::invalid_argument("Unknown terrain kind");
}

bool TerrainProxy::canEnter(const Unit& unit) const noexcept { // сначала вызывается проверка от прокси
    return unit.isAlive() && terrain->canEnter(unit); //  приоритетно проверчет живой вообще юнит или нет
}

double TerrainProxy::speedMultiplier(const Unit& unit) const noexcept {
    return terrain->speedMultiplier(unit);
}

int TerrainProxy::defenseBonus(const Unit& unit) const noexcept {
    return terrain->defenseBonus(unit);
}

char TerrainProxy::symbol() const noexcept {
    return terrain->symbol();
}
