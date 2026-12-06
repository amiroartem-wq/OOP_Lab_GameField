#include "Attributes.h"
#include <algorithm>

Health::Health(int hp) : current(std::max(0, hp)), max(current) {}

void Health::decrease(int amount) {
    current -= std::clamp(amount, 0, current);
}

void Health::increase(int amount) {
    current += std::clamp(amount, 0, max - current);
}

int Health::getCurrent() const {
    return current;
}

int Health::getMax() const {
    return max;
}

bool Health::isAlive() const {
    return current > 0;
}

Armor::Armor(int arm) : value(std::max(0, arm)) {}

int Armor::getValue() const {
    return value;
}

Attack::Attack(int att) : value(std::max(0, att)) {}

int Attack::getValue() const {
    return value;
}

int Attack::calculateDamage(int targetArmor) const {
    return std::max(0, value - std::max(0, targetArmor));
}
