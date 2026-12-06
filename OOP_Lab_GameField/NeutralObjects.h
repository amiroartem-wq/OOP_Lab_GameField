#pragma once
#include <memory>

class Unit;

class IInteractionStrategy {
public:
    virtual ~IInteractionStrategy() = default;
    virtual void apply(Unit& unit) const noexcept = 0;
};

class NeutralObject {
public:
    virtual ~NeutralObject() = default;
    virtual bool interact(Unit& unit) noexcept = 0;
    virtual std::unique_ptr<NeutralObject> clone() const = 0;
    virtual char symbol() const = 0;

protected:
    explicit NeutralObject(const IInteractionStrategy& strategy) : strategy(strategy) {}
    const IInteractionStrategy& strategy;
};

class TreasureChest final : public NeutralObject {
public:
    TreasureChest();
    bool collect(Unit& unit) noexcept;
    bool interact(Unit& unit) noexcept override;
    std::unique_ptr<NeutralObject> clone() const override;
    char symbol() const override { return collected ? '-' : 'C'; }

private:
    bool collected = false;
};

class Trap final : public NeutralObject {
public:
    Trap();
    bool trigger(Unit& unit) noexcept;
    bool interact(Unit& unit) noexcept override;
    std::unique_ptr<NeutralObject> clone() const override;
    char symbol() const override { return triggered ? '-' : 'T'; }

private:
    bool triggered = false;
};

class Altar final : public NeutralObject {
public:
    Altar();
    bool empower(Unit& unit) noexcept;
    bool interact(Unit& unit) noexcept override;
    std::unique_ptr<NeutralObject> clone() const override;
    char symbol() const override { return 'A'; }
};

class EnergySource final : public NeutralObject {
public:
    EnergySource();
    bool heal(Unit& unit) noexcept;
    bool interact(Unit& unit) noexcept override;
    std::unique_ptr<NeutralObject> clone() const override;
    char symbol() const override { return 'E'; }
};
