#pragma once

class Unit;

enum class TerrainKind { Plain, Forest, Swamp };

class Terrain {
public:
    virtual ~Terrain() = default;
    virtual bool canEnter(const Unit& unit) const noexcept = 0;
    virtual double speedMultiplier(const Unit& unit) const noexcept = 0;
    virtual int defenseBonus(const Unit& unit) const noexcept = 0;
    virtual bool canBuild() const noexcept { return false; }
    virtual char symbol() const noexcept = 0;
};

class TerrainProxy final : public Terrain {
public:
    explicit TerrainProxy(const Terrain& terrain) : terrain(&terrain) {}
    bool canEnter(const Unit& unit) const noexcept override;
    double speedMultiplier(const Unit& unit) const noexcept override;
    int defenseBonus(const Unit& unit) const noexcept override;
    bool canBuild() const noexcept override { return terrain->canBuild(); }
    char symbol() const noexcept override;

private:
    const Terrain* terrain;
};

const Terrain& terrainFor(TerrainKind kind);
