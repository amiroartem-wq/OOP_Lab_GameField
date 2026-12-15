#pragma once
#include "GameField.h"
#include "Factories.h"
#include <string>

struct Result {
    bool ok;
    std::string message;
    UnitId id = 0;      
    bool quit = false;
};


class GameMediator {
public:
    GameMediator();

    Result createUnit(const std::string& type, int x, int y);
    Result moveUnit(UnitId id, int x, int y);
    Result attack(UnitId id, UnitId targetId);
    Result heal(UnitId id, UnitId targetId);
    Result collectResource(UnitId id, int chestId);
    Result deposit(UnitId id);
    Result interact(UnitId id);
    Result buildBuilding(const std::string& type, int x, int y);
    Result research(const std::string& technology);
    Result distributeResources(const std::string& resource, int buildingId, int amount);
    Result produceUnit(const std::string& type, int buildingId);
    Result getStats(const std::string& section) const;
    Result nextTurn();

private:
    Result recruit(const std::string& type, int x, int y, int buildingId);

    GameField field{7, 6, 12};
    InfantryFactory infantry;
    ArcherFactory archers;
    CavalryFactory cavalry;
};
