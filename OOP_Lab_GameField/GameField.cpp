#include "GameField.h"
#include "Factories.h"
#include <iostream>
#include <utility>

GameField::GameField(int w, int h, int maxU) {
    width = w;
    height = h;
    maxUnits = maxU;
    currentUnitsCount = 0;

    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].resize(width, nullptr);
    }
}

GameField::~GameField() {
    clear();
}

GameField::GameField(const GameField& other) {
    width = other.width;
    height = other.height;
    maxUnits = other.maxUnits;
    currentUnitsCount = other.currentUnitsCount;

    grid.resize(height);
    for (int y = 0; y < height; ++y) {
        grid[y].resize(width, nullptr);
    }

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (other.grid[y][x] != nullptr) {
                grid[y][x] = other.grid[y][x]->clone();
            }
        }
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this == &other) {
        return *this;
    }

    clear();

    width = other.width;
    height = other.height;
    maxUnits = other.maxUnits;
    currentUnitsCount = other.currentUnitsCount;

    grid.assign(height, std::vector<Unit*>(width, nullptr));

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (other.grid[y][x] != nullptr) {
                grid[y][x] = other.grid[y][x]->clone();
            }
        }
    }
    return *this;
}

GameField::GameField(GameField&& other) noexcept {
    width = other.width;
    height = other.height;
    maxUnits = other.maxUnits;
    currentUnitsCount = other.currentUnitsCount;
    grid = std::move(other.grid);

    other.width = 0;
    other.height = 0;
    other.currentUnitsCount = 0;
}

GameField& GameField::operator=(GameField&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    clear();

    width = other.width;
    height = other.height;
    maxUnits = other.maxUnits;
    currentUnitsCount = other.currentUnitsCount;
    grid = std::move(other.grid);

    other.width = 0;
    other.height = 0;
    other.currentUnitsCount = 0;

    return *this;
}

bool GameField::addUnit(Unit* unit) {
    if (currentUnitsCount >= maxUnits) {
        return false;
    }

    int x = unit->getX();
    int y = unit->getY();

    if (x >= 0 && x < width && y >= 0 && y < height) {
        if (grid[y][x] == nullptr) {
            grid[y][x] = unit;
            currentUnitsCount++;
            return true;
        }
    }

    return false;
}

void GameField::display() const {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (grid[y][x] == nullptr) {
                std::cout << ". ";
            }
            else {
                std::cout << grid[y][x]->getType()[0] << " ";
            }
        }
        std::cout << "\n";
    }
}

Unit* GameField::getUnit(int x, int y) const {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        return grid[y][x];
    }
    return nullptr;
}

bool GameField::removeUnit(int x, int y) {
    if (x >= 0 && x < width && y >= 0 && y < height) {
        if (grid[y][x] != nullptr) {
            delete grid[y][x];
            grid[y][x] = nullptr;
            currentUnitsCount--;
            return true;
        }
    }
    return false;
}

int GameField::getSize() const {
    return currentUnitsCount;
}

bool GameField::isEmpty() const {
    return currentUnitsCount == 0;
}

void GameField::clear() {
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            if (grid[y][x] != nullptr) {
                delete grid[y][x];
                grid[y][x] = nullptr;
            }
        }
    }
    currentUnitsCount = 0;
}

bool GameField::moveUnit(int fromX, int fromY, int toX, int toY) {
    if (fromX < 0 || fromX >= width || fromY < 0 || fromY >= height ||
        toX < 0 || toX >= width || toY < 0 || toY >= height) {
        return false;
    }

    if (grid[fromY][fromX] != nullptr && grid[toY][toX] == nullptr) {
        Unit* movingUnit = grid[fromY][fromX];
        movingUnit->setPosition(toX, toY);
        grid[toY][toX] = movingUnit;
        grid[fromY][fromX] = nullptr;
        return true;
    }

    return false;
}

void GameField::spawnFromFactory(UnitFactory* factory, int unitType, int x, int y) {
    Unit* newUnit = factory->createUnit(unitType, x, y);
    if (newUnit != nullptr) {
        bool success = addUnit(newUnit);
        if (!success) {
            delete newUnit;
        }
    }
}

GameFieldIterator GameField::begin() const {
    return GameFieldIterator(this, 0, 0);
}

GameFieldIterator GameField::end() const {
    return GameFieldIterator(this, 0, height);
}

GameFieldIterator::GameFieldIterator(const GameField* f, int startX, int startY)
    : field(f), currX(startX), currY(startY) {
    if (currY < field->height && field->grid[currY][currX] == nullptr) {
        moveToNext();
    }
}

void GameFieldIterator::moveToNext() {
    while (currY < field->height) {
        currX++;
        if (currX >= field->width) {
            currX = 0;
            currY++;
        }
        if (currY < field->height && field->grid[currY][currX] != nullptr) {
            break;
        }
    }
}

Unit* GameFieldIterator::operator*() const {
    return field->grid[currY][currX];
}

GameFieldIterator& GameFieldIterator::operator++() {
    moveToNext();
    return *this;
}

bool GameFieldIterator::operator!=(const GameFieldIterator& other) const {
    return (this->currX != other.currX) || (this->currY != other.currY) || (this->field != other.field);
}