#pragma once

class Health {
private:
    int current;
    int max;

public:
    Health(int hp);
    void decrease(int amount);
    void increase(int amount);
    int getCurrent() const;
    int getMax() const;
    bool isAlive() const;
};

class Armor {
private:
    int value;

public:
    Armor(int arm);
    int getValue() const;
};

class Attack {
private:
    int value;

public:
    Attack(int att);
    int getValue() const;
    int calculateDamage(int targetArmor) const;
};
