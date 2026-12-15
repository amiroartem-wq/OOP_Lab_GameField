#pragma once
#include <string>
#include <vector>
#include "Attributes.h"
#include "UnitEvents.h"

enum class UnitCategory { Infantry, Archer, Cavalry };

class GameField;
class Terrain;

class Unit : public IObservable {
    friend class GameField;

public:
    Unit(const std::string& unitName, int startX, int startY, int hp, int arm, int att);
    Unit& operator=(const Unit&) = delete;
    ~Unit() override = default;

    void takeDamage(int rawDamage) noexcept;
    void heal(int amount) noexcept;
    void addResources(int amount) noexcept;
    std::int64_t takeResources() noexcept;
    void improveAttack(int amount) noexcept;
    void applyBuff(int attackBonus, int defenseBonus, int turns) noexcept;
    void advanceTurn() noexcept;

    // Once placed, only GameField may change the unit's position.
    void setPosition(int newX, int newY);
    UnitId getId() const { return id; }
    int getX() const { return x; }
    int getY() const { return y; }
    const Health& getHealth() const { return health; }
    const Armor& getArmor() const { return armor; }
    const Attack& getAttack() const { return attack; }
    std::int64_t getResources() const { return resources; }
    int getEffectiveAttack() const;
    int getEffectiveArmor() const;
    int getBuffTurns() const { return buff.turns; }
    int getMovementDelay() const { return movementDelay; }
    bool isAlive() const { return health.isAlive(); }
    void printStatus() const;

    void subscribe(const std::shared_ptr<IObserver>& observer) override;
    void unsubscribe(const IObserver& observer) noexcept override;

    virtual UnitCategory getCategory() const = 0;
    virtual std::string getType() const = 0;
    virtual Unit* clone() const = 0;

protected:
    Unit(const Unit& other);
    void notify(UnitEventType type, int damage = 0) noexcept override;

private:
    struct Buff {
        int attack = 0;
        int defense = 0;
        int turns = 0;
    };

    const UnitId id;
    std::string name;
    int x;
    int y;
    Health health;
    Armor armor;
    Attack attack;
    std::int64_t resources = 0;
    Buff buff;
    int movementDelay = 0;
    const Terrain* standingOn = nullptr;
    std::vector<std::weak_ptr<IObserver>> observers;
};

class Infantry : public Unit {
public:
    using Unit::Unit;
    UnitCategory getCategory() const override { return UnitCategory::Infantry; }
};

class Archer : public Unit {
public:
    using Unit::Unit;
    UnitCategory getCategory() const override { return UnitCategory::Archer; }
};

class Cavalry : public Unit {
public:
    using Unit::Unit;
    UnitCategory getCategory() const override { return UnitCategory::Cavalry; }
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
