#include "Units.h"
#include <iostream>

Unit::Unit(const std::string& unitName, int startX, int startY, int hp, int arm, int att)
    : name(unitName), x(startX), y(startY), health(hp), armor(arm), attack(att) {
}

void Unit::takeDamage(int rawDamage) {
    int actualDamage = rawDamage - armor.getValue();
    if (actualDamage > 0) {
        health.decrease(actualDamage);
    }
}

void Unit::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

int Unit::getX() const {
    return x;
}

int Unit::getY() const {
    return y;
}

bool Unit::isAlive() const {
    return health.isAlive();
}

void Unit::printStatus() const {
    std::cout << "[" << getType() << "] " << name
        << " (X:" << x << ", Y:" << y << ") | HP: "
        << health.getCurrent() << "/" << health.getMax()
        << " | Armor: " << armor.getValue()
        << " | Attack: " << attack.getValue() << "\n";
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