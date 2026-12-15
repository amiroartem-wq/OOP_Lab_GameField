#include "GameField.h"
#include "Base.h"
#include "Factories.h"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <utility>

GameField::GameField(int w, int h, int maxUnits)
    : terrain(std::max(0, w), std::max(0, h)), maxUnits(std::max(0, maxUnits)),
      grid(terrain.height) {
    for (auto& row : grid) {
        row.resize(terrain.width);
    }
}

GameField::~GameField() = default;

GameField::GameField(const GameField& other)
    : terrain(other.terrain), maxUnits(other.maxUnits), grid(terrain.height) {
    if (other.base) {
        base.reset(new Base(*this, *other.base));
    }
    for (int y = 0; y < terrain.height; ++y) {
        grid[y].resize(terrain.width);
        for (int x = 0; x < terrain.width; ++x) {
            if (const Unit* unit = other.getUnit(x, y)) {
                grid[y][x].reset(unit->clone());
                auto& clone = *grid[y][x];
                clone.standingOn = terrain.getTerrainAt(x, y);
                if (base && other.base->units.count(unit->getId()) != 0) {
                    base->units.insert(clone.getId());
                    clone.subscribe(base);
                }
            }
        }
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this != &other) {
        *this = GameField(other);
    }
    return *this;
}

GameField::GameField(GameField&& other) noexcept
    : terrain(std::move(other.terrain)), maxUnits(other.maxUnits), base(std::move(other.base)),
      grid(std::move(other.grid)) {
    if (base) {
        base->field = this;
    }
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this != &other) {
        grid = std::move(other.grid);
        terrain = std::move(other.terrain);
        maxUnits = other.maxUnits;
        base = std::move(other.base);
        if (base) {
            base->field = this;
        }
    }
    return *this;
}

bool GameField::baseAt(int x, int y) const {
    return base && base->getX() == x && base->getY() == y;
}

bool GameField::buildingAt(int x, int y) const {
    return base && base->hasBuildingAt(x, y);
}

bool GameField::isFree(int x, int y) const {
    return terrain.contains(x, y) && !baseAt(x, y) && !buildingAt(x, y) && !getUnit(x, y);
}

bool GameField::isEmptyPlain(int x, int y) const {
    return isFree(x, y) && !terrain.getNeutralObjectAt(x, y) &&
        terrain.getTerrainAt(x, y)->canBuild();
}

Unit* GameField::findUnit(UnitId id) const {
    for (Unit* unit : *this) {
        if (unit->getId() == id) {
            return unit;
        }
    }
    return nullptr;
}

bool GameField::canAddUnit(const Unit& unit) const {
    const int x = unit.getX();
    const int y = unit.getY();
    const Terrain* cell = terrain.getTerrainAt(x, y);
    return !unit.standingOn && cell && isFree(x, y) &&
        cell->canEnter(unit) && getSize() < maxUnits;
}

void GameField::placeUnit(std::unique_ptr<Unit> unit) noexcept {
    auto& slot = grid[unit->getY()][unit->getX()];
    unit->standingOn = terrain.getTerrainAt(unit->getX(), unit->getY());
    slot = std::move(unit);
    slot->notify(UnitEventType::Created);
}

bool GameField::addUnit(Unit* unit) {
    if (!unit || !canAddUnit(*unit)) {
        return false;
    }
    placeUnit(std::unique_ptr<Unit>(unit));
    return true;
}

void GameField::display() const {
    display(std::cout);
}

void GameField::display(std::ostream& out) const {
    for (int y = 0; y < terrain.height; ++y) {
        for (int x = 0; x < terrain.width; ++x) {
            const Unit* unit = getUnit(x, y);
            const auto* object = terrain.getNeutralObjectAt(x, y);
            char symbol = terrain.getTerrainAt(x, y)->symbol();
            if (unit) {
                symbol = unit->getType().front();
            } else if (baseAt(x, y)) {
                symbol = 'B';
            } else if (buildingAt(x, y)) {
                symbol = 'K';
            } else if (object && object->symbol() != '-') {
                symbol = object->symbol();
            }
            out << symbol << ' ';
        }
        out << '\n';
    }
}

Unit* GameField::getUnit(int x, int y) const {
    if (!terrain.contains(x, y)) {
        return nullptr;
    }
    auto* unit = grid[y][x].get();
    return unit && unit->isAlive() ? unit : nullptr;
}

bool GameField::removeUnit(int x, int y) {
    if (!terrain.contains(x, y) || !grid[y][x]) {
        return false;
    }
    auto unit = std::move(grid[y][x]);
    if (unit->isAlive()) {
        unit->notify(UnitEventType::Removed);
    }
    return true;
}

void GameField::removeIfDead(int x, int y) noexcept {
    auto& slot = grid[y][x];
    if (slot && !slot->isAlive()) {
        slot.reset();
    }
}

int GameField::getSize() const {
    int count = 0;
    for (auto it = begin(); it != end(); ++it) {
        ++count;
    }
    return count;
}

bool GameField::isEmpty() const {
    return !(begin() != end());
}

void GameField::clear() {
    for (int y = 0; y < terrain.height; ++y) {
        for (int x = 0; x < terrain.width; ++x) {
            removeUnit(x, y);
        }
    }
}

bool GameField::moveUnit(int fromX, int fromY, int toX, int toY) {
    Unit* unit = getUnit(fromX, fromY);
    const Terrain* target = terrain.getTerrainAt(toX, toY);
    if (!unit || !target || !isFree(toX, toY) ||
        unit->movementDelay > 0 || !target->canEnter(*unit)) {
        return false;
    }

    unit->movementDelay = static_cast<int>(std::ceil(1.0 / target->speedMultiplier(*unit))) - 1;
    unit->standingOn = target;
    unit->x = toX;
    unit->y = toY;
    grid[toY][toX] = std::move(grid[fromY][fromX]);
    return true;
}

void GameField::spawnFromFactory(UnitFactory* factory, int unitType, int x, int y) {
    if (!factory) {
        return;
    }
    auto unit = std::unique_ptr<Unit>(factory->createUnit(unitType, x, y));
    if (unit && canAddUnit(*unit)) {
        placeUnit(std::move(unit));
    }
}

Base* GameField::placeBase(int x, int y, int hp, int defenseLevel, int limit, int resources) {
    if (base || !terrain.contains(x, y) || getUnit(x, y) || terrain.getNeutralObjectAt(x, y)) {
        return nullptr;
    }
    base.reset(new Base(*this, x, y, hp, defenseLevel, limit, resources));
    return base.get();
}

bool GameField::setTerrain(int x, int y, TerrainKind kind) {
    return !buildingAt(x, y) && terrain.setTerrain(x, y, kind, getUnit(x, y));
}

bool GameField::placeObject(int x, int y, std::unique_ptr<NeutralObject> object) {
    return !baseAt(x, y) && !buildingAt(x, y) && terrain.placeObject(x, y, std::move(object));
}

bool GameField::interactAt(int x, int y) {
    auto* unit = getUnit(x, y);
    if (!unit) {
        return false;
    }
    const bool applied = terrain.interactAt(x, y, *unit);
    removeIfDead(x, y);
    return applied;
}

bool GameField::attackUnit(int fromX, int fromY, int toX, int toY) {
    const Unit* attacker = getUnit(fromX, fromY);
    Unit* target = getUnit(toX, toY);
    if (!attacker || !target || static_cast<long long>(std::abs(fromX - toX)) + std::abs(fromY - toY) != 1) {
        return false;
    }
    target->takeDamage(attacker->getEffectiveAttack());
    removeIfDead(toX, toY);
    return true;
}

void GameField::advanceTurn() {
    for (Unit* unit : *this) {
        unit->advanceTurn();
    }
}

GameFieldIterator GameField::begin() const {
    return GameFieldIterator(this, 0, 0);
}

GameFieldIterator GameField::end() const {
    return GameFieldIterator(this, 0, terrain.height);
}

GameFieldIterator::GameFieldIterator(const GameField* f, int startX, int startY)
    : field(f), currX(startX), currY(startY) {
    skipEmpty();
}

void GameFieldIterator::skipEmpty() {
    const int height = field->getTerrainMap().height;
    const int width = field->getTerrainMap().width;
    while (currY < height) {
        while (currX < width) {
            if (field->getUnit(currX, currY)) {
                return;
            }
            ++currX;
        }
        currX = 0;
        ++currY;
    }
}

Unit* GameFieldIterator::operator*() const {
    return field->getUnit(currX, currY);
}

GameFieldIterator& GameFieldIterator::operator++() {
    ++currX;
    skipEmpty();
    return *this;
}

bool GameFieldIterator::operator!=(const GameFieldIterator& other) const {
    return currX != other.currX || currY != other.currY || field != other.field;
}
