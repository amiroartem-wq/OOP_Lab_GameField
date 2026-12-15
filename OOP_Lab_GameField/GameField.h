#pragma once
#include <iosfwd>
#include <memory>
#include <vector>
#include "TerrainMap.h"
#include "Units.h"

class Base;
class UnitFactory;
class GameFieldIterator;

class GameField {
    friend class Base;
    friend class GameFieldIterator;

public:
    GameField(int w, int h, int maxUnits);
    ~GameField();

    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    // On success the field takes ownership. On failure ownership stays with the caller.
    bool addUnit(Unit* unit);
    void display() const;
    void display(std::ostream& out) const;
    Unit* findUnit(UnitId id) const;
    bool isEmptyPlain(int x, int y) const;
    bool isFree(int x, int y) const;
    bool removeUnit(int x, int y);
    Unit* getUnit(int x, int y) const;
    int getSize() const;
    bool isEmpty() const;
    void clear();
    bool moveUnit(int fromX, int fromY, int toX, int toY);
    void spawnFromFactory(UnitFactory* factory, int unitType, int x, int y);

    Base* placeBase(int x, int y, int hp, int defenseLevel, int limit, int resources);
    Base* getBase() { return base.get(); }
    const Base* getBase() const { return base.get(); }
    bool setTerrain(int x, int y, TerrainKind kind);
    const TerrainMap& getTerrainMap() const { return terrain; }
    bool placeObject(int x, int y, std::unique_ptr<NeutralObject> object);
    bool interactAt(int x, int y);
    bool attackUnit(int fromX, int fromY, int toX, int toY);
    void advanceTurn();

    GameFieldIterator begin() const;
    GameFieldIterator end() const;

private:
    bool buildingAt(int x, int y) const;
    bool baseAt(int x, int y) const;
    bool canAddUnit(const Unit& unit) const;
    void placeUnit(std::unique_ptr<Unit> unit) noexcept;
    void removeIfDead(int x, int y) noexcept;

    TerrainMap terrain;
    int maxUnits;
    std::shared_ptr<Base> base;
    std::vector<std::vector<std::unique_ptr<Unit>>> grid;
};

class GameFieldIterator {
public:
    GameFieldIterator(const GameField* f, int startX, int startY);

    Unit* operator*() const;
    GameFieldIterator& operator++();
    bool operator!=(const GameFieldIterator& other) const;

private:
    void skipEmpty();

    const GameField* field;
    int currX;
    int currY;
};
