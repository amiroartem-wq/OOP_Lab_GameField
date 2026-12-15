#pragma once
#include <unordered_set>
#include <vector>
#include "Attributes.h"
#include "UnitEvents.h"

class GameField;
class Unit;
class UnitFactory;

struct Building {
    int id;
    int x;
    int y;
    int supplies = 0;
};

class Base final : public IObserver {
    friend class GameField;

public:
    Base(const Base&) = delete;
    Base& operator=(const Base&) = delete;

    Unit* createUnit(UnitFactory& factory, int type, int x, int y, int buildingId = 0);
    const Building* buildBarracks(int x, int y);
    const Building* getBuilding(int id) const;
    const std::vector<Building>& getBuildings() const { return buildings; }
    bool hasBuildingAt(int x, int y) const;
    bool distributeResources(int buildingId, int amount);
    bool deposit(Unit& unit);
    bool spend(int amount);
    bool researchAttack();
    bool hasAttackUpgrade() const { return attackUpgrade; }

    static constexpr int recruitCost = 10;
    static constexpr int buildCost = 30;
    static constexpr int researchCost = 20;
    bool removeUnit(UnitId unitId);
    void takeDamage(int rawDamage) noexcept;
    void onUnitEvent(const UnitEvent& event) noexcept override;

    int getX() const { return x; }
    int getY() const { return y; }
    const Health& getHealth() const { return health; }
    int getDefenseLevel() const { return defense.getValue(); }
    int getResources() const { return resources; }
    int getMaxUnits() const { return maxUnits; }
    std::size_t getUnitCount() const { return units.size(); }

private:
    Base(GameField& field, int x, int y, int hp, int defenseLevel, int maxUnits, int resources);
    Base(GameField& field, const Base& snapshot);

    GameField* field;
    int x;
    int y;
    Health health;
    Armor defense;
    int maxUnits;
    int resources;
    std::unordered_set<UnitId> units;
    std::vector<Building> buildings;
    bool attackUpgrade = false;
};
