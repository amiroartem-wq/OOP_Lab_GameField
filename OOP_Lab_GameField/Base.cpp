#include "Base.h"
#include "Factories.h"
#include "GameField.h"
#include <algorithm>
#include <cinttypes>
#include <cstdio>

namespace {
    constexpr int recruitCost = 10;
}

Base::Base(GameField& field, int x, int y, int hp, int defenseLevel, int maxUnits, int resources)
    : field(&field), x(x), y(y), health(hp), defense(defenseLevel),
      maxUnits(std::max(0, maxUnits)), resources(std::max(0, resources)) {}

Base::Base(GameField& field, const Base& snapshot)
    : field(&field), x(snapshot.x), y(snapshot.y), health(snapshot.health),
      defense(snapshot.defense), maxUnits(snapshot.maxUnits), resources(snapshot.resources) {}

Unit* Base::createUnit(UnitFactory& factory, int type, int x, int y) {
    if (!health.isAlive() || units.size() >= static_cast<std::size_t>(maxUnits) ||
        resources < recruitCost) {
        return nullptr;
    }

    auto unit = std::unique_ptr<Unit>(factory.createUnit(type, x, y));
    if (!unit || !field->canAddUnit(*unit)) {
        return nullptr;
    }

    Unit* const recruited = unit.get();
    unit->subscribe(field->base);
    units.insert(unit->getId());
    resources -= recruitCost;
    field->placeUnit(std::move(unit));
    return recruited;
}

bool Base::removeUnit(UnitId unitId) {
    if (units.count(unitId) == 0) {
        return false;
    }
    for (const Unit* unit : *field) {
        if (unit->getId() == unitId) {
            return field->removeUnit(unit->getX(), unit->getY());
        }
    }
    return false;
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
