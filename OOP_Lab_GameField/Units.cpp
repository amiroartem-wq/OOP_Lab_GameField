#include "Units.h"
#include "Terrain.h"
#include <algorithm>
#include <atomic>
#include <iostream>
#include <limits>

namespace {
    UnitId nextUnitId() {
        static std::atomic<UnitId> next{1};
        return next.fetch_add(1, std::memory_order_relaxed);
    }

    int addStat(int first, int second) {
        return static_cast<int>(std::min<std::int64_t>(
            static_cast<std::int64_t>(first) + std::max(0, second),
            std::numeric_limits<int>::max()));
    }
}

Unit::Unit(const std::string& unitName, int startX, int startY, int hp, int arm, int att)
    : id(nextUnitId()), name(unitName), x(startX), y(startY), health(hp), armor(arm), attack(att) {}

Unit::Unit(const Unit& other)
    : id(nextUnitId()), name(other.name), x(other.x), y(other.y), health(other.health),
      armor(other.armor), attack(other.attack), resources(other.resources), buff(other.buff),
      movementDelay(other.movementDelay) {}

void Unit::takeDamage(int rawDamage) noexcept {
    const int oldHealth = health.getCurrent();
    health.decrease(Attack(rawDamage).calculateDamage(getEffectiveArmor()));
    const int lostHealth = oldHealth - health.getCurrent();
    if (lostHealth > 0) {
        notify(UnitEventType::Damaged, lostHealth);
        if (!isAlive()) {
            notify(UnitEventType::Destroyed);
            observers.clear();
        }
    }
}

void Unit::heal(int amount) noexcept {
    if (isAlive()) {
        health.increase(amount);
    }
}

void Unit::addResources(int amount) noexcept {
    if (isAlive()) {
        resources += std::clamp<std::int64_t>(
            amount, 0, std::numeric_limits<std::int64_t>::max() - resources);
    }
}

std::int64_t Unit::takeResources() noexcept {
    const std::int64_t amount = resources;
    resources = 0;
    return amount;
}

void Unit::improveAttack(int amount) noexcept {
    attack = Attack(addStat(attack.getValue(), amount));
}

void Unit::applyBuff(int attackBonus, int defenseBonus, int turns) noexcept {
    if (isAlive() && turns > 0) {
        buff = {std::max(0, attackBonus), std::max(0, defenseBonus), turns};
    }
}

void Unit::advanceTurn() noexcept {
    if (buff.turns > 0 && --buff.turns == 0) {
        buff = {};
    }
    if (movementDelay > 0) {
        --movementDelay;
    }
}

int Unit::getEffectiveAttack() const {
    return addStat(attack.getValue(), buff.attack);
}

int Unit::getEffectiveArmor() const {
    const int terrainDefense = standingOn ? standingOn->defenseBonus(*this) : 0;
    return addStat(addStat(armor.getValue(), buff.defense), terrainDefense);
}

void Unit::setPosition(int newX, int newY) {
    if (!standingOn) {
        x = newX;
        y = newY;
    }
}

void Unit::printStatus() const {
    std::cout << "[" << getType() << "] " << name
        << " (X:" << x << ", Y:" << y << ") | HP: "
        << health.getCurrent() << "/" << health.getMax()
        << " | Armor: " << getEffectiveArmor()
        << " | Attack: " << getEffectiveAttack() << "\n";
}

void Unit::subscribe(const std::shared_ptr<IObserver>& observer) {
    if (!isAlive() || !observer) {
        return;
    }
    for (const auto& registered : observers) {
        if (registered.lock() == observer) {
            return;
        }
    }
    observers.emplace_back(observer);
}

void Unit::unsubscribe(const IObserver& observer) noexcept {
    for (auto& registered : observers) {
        auto subscriber = registered.lock();
        if (subscriber.get() == &observer) {
            registered.reset();
            subscriber->onUnitEvent({UnitEventType::Detached, id, 0,
                                     std::chrono::system_clock::now()});
            return;
        }
    }
}

void Unit::notify(UnitEventType type, int damage) noexcept {
    const UnitEvent event{type, id, damage, std::chrono::system_clock::now()};
    // Callbacks may change subscriptions. New ones start with the next event.
    const auto count = observers.size();
    for (std::size_t i = 0; i < count; ++i) {
        if (const auto observer = observers[i].lock()) {
            observer->onUnitEvent(event);
        }
    }
    observers.erase(std::remove_if(observers.begin(), observers.end(),
        [](const auto& observer) { return observer.expired(); }), observers.end());
}

Swordsman::Swordsman(int startX, int startY)
    : Infantry("Swordsman", startX, startY, 120, 15, 25) {
}

std::string Swordsman::getType() const {
    return "Swordsman";
}

Unit* Swordsman::clone() const {
    return new Swordsman(*this);
}

Spearman::Spearman(int startX, int startY)
    : Infantry("Spearman", startX, startY, 100, 10, 30) {
}

std::string Spearman::getType() const {
    return "Spearman";
}

Unit* Spearman::clone() const {
    return new Spearman(*this);
}

Longbowman::Longbowman(int startX, int startY)
    : Archer("Longbowman", startX, startY, 70, 5, 35) {
}

std::string Longbowman::getType() const {
    return "Longbowman";
}

Unit* Longbowman::clone() const {
    return new Longbowman(*this);
}

Crossbowman::Crossbowman(int startX, int startY)
    : Archer("Crossbowman", startX, startY, 85, 10, 45) {
}

std::string Crossbowman::getType() const {
    return "Crossbowman";
}

Unit* Crossbowman::clone() const {
    return new Crossbowman(*this);
}

HorseLancer::HorseLancer(int startX, int startY)
    : Cavalry("HorseLancer", startX, startY, 140, 15, 35) {
}

std::string HorseLancer::getType() const {
    return "HorseLancer";
}

Unit* HorseLancer::clone() const {
    return new HorseLancer(*this);
}

HorseMorningstar::HorseMorningstar(int startX, int startY)
    : Cavalry("HorseMorningstar", startX, startY, 160, 20, 40) {
}

std::string HorseMorningstar::getType() const {
    return "HorseMorningstar";
}

Unit* HorseMorningstar::clone() const {
    return new HorseMorningstar(*this);
}
