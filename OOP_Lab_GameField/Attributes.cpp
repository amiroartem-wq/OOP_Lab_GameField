#include "Attributes.h"

Health::Health(int hp) : current(hp), max(hp) {}

void Health::decrease(int amount) {
    current -= amount;
    if (current < 0) {
        current = 0;
    }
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

Armor::Armor(int arm) : value(arm) {}

int Armor::getValue() const {
    return value;
}

Attack::Attack(int att) : value(att) {}

int Attack::getValue() const {
    return value;
}

int Attack::calculateDamage(int targetArmor) const {
    int finalDamage = value - targetArmor;
    if (finalDamage < 0) {
        return 0;
    }
    return finalDamage;
}