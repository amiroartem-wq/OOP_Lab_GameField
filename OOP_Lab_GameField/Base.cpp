#include "Base.h"
#include "Factories.h"
#include "GameField.h"
#include <algorithm>
#include <cinttypes>
#include <cstdio>
#include <limits>

Base::Base(GameField& field, int x, int y, int hp, int defenseLevel, int maxUnits, int resources)
    : field(&field), x(x), y(y), health(hp), defense(defenseLevel),
      maxUnits(std::max(0, maxUnits)), resources(std::max(0, resources)) {}

Base::Base(GameField& field, const Base& snapshot)
    : field(&field), x(snapshot.x), y(snapshot.y), health(snapshot.health),
      defense(snapshot.defense), maxUnits(snapshot.maxUnits), resources(snapshot.resources),
      buildings(snapshot.buildings), attackUpgrade(snapshot.attackUpgrade) {}

Unit* Base::createUnit(UnitFactory& factory, int type, int x, int y, int buildingId) {
    // При производстве сначала расходуем запас выбранной казармы.
    int fromBuilding = 0;
    if (buildingId != 0) {
        const Building* building = getBuilding(buildingId);
        if (!building) {
            return nullptr;
        }
        fromBuilding = std::min(recruitCost, building->supplies);
    }
    const int fromBase = recruitCost - fromBuilding;
    if (!health.isAlive() || units.size() >= static_cast<std::size_t>(maxUnits) ||
        resources < fromBase) {
        return nullptr;
    }

    auto unit = std::unique_ptr<Unit>(factory.createUnit(type, x, y));
    if (!unit || !field->canAddUnit(*unit)) {
        return nullptr;
    }

    Unit* const recruited = unit.get();
    unit->subscribe(field->base);
    units.insert(unit->getId());
    if (attackUpgrade) {
        unit->improveAttack(5);
    }
    resources -= fromBase;
    if (fromBuilding > 0) {
        buildings[buildingId - 1].supplies -= fromBuilding;
    }
    field->placeUnit(std::move(unit));
    return recruited;
}

const Building* Base::buildBarracks(int x, int y) {
    if (!health.isAlive() || resources < buildCost || !field->isEmptyPlain(x, y)) {
        return nullptr;
    }
    const int id = static_cast<int>(buildings.size()) + 1;
    buildings.push_back({id, x, y});
    resources -= buildCost;
    return &buildings.back();
}

const Building* Base::getBuilding(int id) const {
    // Здания не сносятся, поэтому их номера идут подряд с единицы.
    if (id <= 0 || id > static_cast<int>(buildings.size())) {
        return nullptr;
    }
    return &buildings[id - 1];
}

bool Base::hasBuildingAt(int x, int y) const {
    for (const Building& building : buildings) {
        if (building.x == x && building.y == y) {
            return true;
        }
    }
    return false;
}

bool Base::spend(int amount) {
    if (!health.isAlive() || amount <= 0 || amount > resources) {
        return false;
    }
    resources -= amount;
    return true;
}

bool Base::distributeResources(int buildingId, int amount) {
    const Building* building = getBuilding(buildingId);
    if (!building || amount > std::numeric_limits<int>::max() - building->supplies) {
        return false;
    }
    if (!spend(amount)) {
        return false;
    }
    buildings[buildingId - 1].supplies += amount;
    return true;
}

bool Base::deposit(Unit& unit) {
    if (!health.isAlive() || !unit.isAlive() || !units.count(unit.getId()) ||
        unit.getResources() == 0 || unit.getResources() > std::numeric_limits<int>::max() - resources) {
        return false;
    }
    resources += static_cast<int>(unit.takeResources());
    return true;
}

bool Base::researchAttack() {
    if (attackUpgrade || !spend(researchCost)) {
        return false;
    }
    attackUpgrade = true;
    for (Unit* unit : *field) {
        if (units.count(unit->getId())) {
            unit->improveAttack(5);
        }
    }
    return true;
}

bool Base::removeUnit(UnitId unitId) {
    if (units.count(unitId) == 0) {
        return false;
    }
    const Unit* unit = field->findUnit(unitId);
    return unit && field->removeUnit(unit->getX(), unit->getY());
}

void Base::takeDamage(int rawDamage) noexcept {
    health.decrease(Attack(rawDamage).calculateDamage(defense.getValue()));
}

void Base::onUnitEvent(const UnitEvent& event) noexcept {
    if (units.count(event.unitId) == 0) {
        return;
    }
    switch (event.type) {
        case UnitEventType::Created:
            std::printf("  [Base] Created #%"
                        PRIu64 " (units: %zu)\n", event.unitId, units.size());
            break;
        case UnitEventType::Damaged:
            std::printf("  [Base] Damaged #%"
                        PRIu64 " (%d HP)\n", event.unitId, event.damage);
            break;
        case UnitEventType::Destroyed:
            units.erase(event.unitId);
            std::printf("  [Base] Destroyed #%"
                        PRIu64 " (units: %zu)\n", event.unitId, units.size());
            break;
        case UnitEventType::Detached:
        case UnitEventType::Removed:
            units.erase(event.unitId);
            break;
    }
}
