#include "NeutralObjects.h"
#include "Units.h"

namespace {
    class ResourceReward final : public IInteractionStrategy {
        void apply(Unit& unit) const noexcept override {
            unit.addResources(25);
        }
    };

    class TrapDamage final : public IInteractionStrategy {
        void apply(Unit& unit) const noexcept override {
            unit.takeDamage(100);
        }
    };

    class Healing final : public IInteractionStrategy {
        void apply(Unit& unit) const noexcept override {
            unit.heal(40);
        }
    };

    class AttackBoost final : public IInteractionStrategy {
        void apply(Unit& unit) const noexcept override {
            unit.applyBuff(15, 0, 2);
        }
    };

    class DefenseBoost final : public IInteractionStrategy {
        void apply(Unit& unit) const noexcept override {
            unit.applyBuff(0, 10, 2);
        }
    };

    const ResourceReward resourceReward;
    const TrapDamage trapDamage;
    const Healing healing;
    const AttackBoost attackBoost;
    const DefenseBoost defenseBoost;
}

TreasureChest::TreasureChest() : NeutralObject(resourceReward) {}

bool TreasureChest::collect(Unit& unit) noexcept {
    if (collected || !unit.isAlive()) {
        return false;
    }
    collected = true;
    strategy.apply(unit);
    return true;
}

bool TreasureChest::interact(Unit& unit) noexcept {
    return collect(unit);
}

std::unique_ptr<NeutralObject> TreasureChest::clone() const {
    return std::make_unique<TreasureChest>(*this);
}

Trap::Trap() : NeutralObject(trapDamage) {}

bool Trap::trigger(Unit& unit) noexcept {
    if (triggered || !unit.isAlive()) {
        return false;
    }
    triggered = true;
    strategy.apply(unit);
    return true;
}

bool Trap::interact(Unit& unit) noexcept {
    return trigger(unit);
}

std::unique_ptr<NeutralObject> Trap::clone() const {
    return std::make_unique<Trap>(*this);
}

Altar::Altar() : NeutralObject(defenseBoost) {}

bool Altar::empower(Unit& unit) noexcept {
    if (!unit.isAlive()) {
        return false;
    }
    const IInteractionStrategy& selected = unit.getCategory() == UnitCategory::Archer
        ? attackBoost : strategy;
    selected.apply(unit);
    return true;
}

bool Altar::interact(Unit& unit) noexcept {
    return empower(unit);
}

std::unique_ptr<NeutralObject> Altar::clone() const {
    return std::make_unique<Altar>(*this);
}

EnergySource::EnergySource() : NeutralObject(healing) {}

bool EnergySource::heal(Unit& unit) noexcept {
    if (!unit.isAlive() || unit.getHealth().getCurrent() == unit.getHealth().getMax()) {
        return false;
    }
    strategy.apply(unit);
    return true;
}

bool EnergySource::interact(Unit& unit) noexcept {
    return heal(unit);
}

std::unique_ptr<NeutralObject> EnergySource::clone() const {
    return std::make_unique<EnergySource>(*this);
}
