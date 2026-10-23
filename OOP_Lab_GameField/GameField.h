#pragma once
#include <vector>
#include "Units.h"

class UnitFactory;
class GameFieldIterator;

class GameField {
    friend class GameFieldIterator;

private:
    int width;
    int height;
    int maxUnits;
    int currentUnitsCount;
    std::vector<std::vector<Unit*>> grid;

public:
    GameField(int w, int h, int maxU);
    ~GameField();

    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept;
    GameField& operator=(GameField&& other) noexcept;

    bool addUnit(Unit* unit);
    void display() const;
    bool removeUnit(int x, int y);
    Unit* getUnit(int x, int y) const;
    int getSize() const;
    bool isEmpty() const;
    void clear();
    bool moveUnit(int fromX, int fromY, int toX, int toY);
    void spawnFromFactory(UnitFactory* factory, int unitType, int x, int y);

    GameFieldIterator begin() const;
    GameFieldIterator end() const;
};

class GameFieldIterator {
private:
    const GameField* field;
    int currX;
    int currY;

    void moveToNext();

public:
    GameFieldIterator(const GameField* f, int startX, int startY);

    Unit* operator*() const;
    GameFieldIterator& operator++();
    bool operator!=(const GameFieldIterator& other) const;
};