#pragma once
#include <string>
#include "Attributes.h"

class Unit {
protected:
    std::string name;
    int x;
    int y;
    Health health;
    Armor armor;
    Attack attack;

public:
    Unit(const std::string& unitName, int startX, int startY, int hp, int arm, int att);
    virtual ~Unit() = default;

    void takeDamage(int rawDamage);
    void setPosition(int newX, int newY);
    int getX() const;
    int getY() const;
    bool isAlive() const;
    void printStatus() const;

    virtual std::string getType() const = 0;
    virtual Unit* clone() const = 0;
};

class Infantry : public Unit {
public:
    using Unit::Unit;
};

class Archer : public Unit {
public:
    using Unit::Unit;
};

class Cavalry : public Unit {
public:
    using Unit::Unit;
};

class Swordsman : public Infantry {
public:
    Swordsman(int startX, int startY);
    std::string getType() const override;
    Unit* clone() const override;
};

class Spearman : public Infantry {
public:
    Spearman(int startX, int startY);
    std::string getType() const override;
    Unit* clone() const override;
};

class Longbowman : public Archer {
public:
    Longbowman(int startX, int startY);
    std::string getType() const override;
    Unit* clone() const override;
};

class Crossbowman : public Archer {
public:
    Crossbowman(int startX, int startY);
    std::string getType() const override;
    Unit* clone() const override;
};

class HorseLancer : public Cavalry {
public:
    HorseLancer(int startX, int startY);
    std::string getType() const override;
    Unit* clone() const override;
};

class HorseMorningstar : public Cavalry {
public:
    HorseMorningstar(int startX, int startY);
    std::string getType() const override;
    Unit* clone() const override;
};