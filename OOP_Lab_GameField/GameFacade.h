#pragma once
#include "GameMediator.h"
#include "Handler.h"

class GameFacade {
public:
    GameFacade();
    // Обработчики связаны адресами своих соседей внутри этого объекта.
    GameFacade(const GameFacade&) = delete;
    GameFacade& operator=(const GameFacade&) = delete;

    Result processInput(const std::string& input);
    Result createUnit(const std::string& type, int x, int y) {
        return mediator.createUnit(type, x, y);
    }
    Result moveUnit(UnitId id, int x, int y) {
        return mediator.moveUnit(id, x, y);
    }
    Result attack(UnitId id, UnitId targetId) {
        return mediator.attack(id, targetId);
    }
    Result heal(UnitId id, UnitId targetId) {
        return mediator.heal(id, targetId);
    }
    Result collectResource(UnitId id, int chestId) {
        return mediator.collectResource(id, chestId);
    }
    Result deposit(UnitId id) {
        return mediator.deposit(id);
    }
    Result interact(UnitId id) {
        return mediator.interact(id);
    }
    Result buildBuilding(const std::string& type, int x, int y) {
        return mediator.buildBuilding(type, x, y);
    }
    Result research(const std::string& technology) {
        return mediator.research(technology);
    }
    Result distributeResources(const std::string& resource, int buildingId, int amount) {
        return mediator.distributeResources(resource, buildingId, amount);
    }
    Result produceUnit(const std::string& type, int buildingId) {
        return mediator.produceUnit(type, buildingId);
    }
    Result getStats(const std::string& section) const {
        return mediator.getStats(section);
    }
    Result nextTurn() {
        return mediator.nextTurn();
    }
    Result help() const;
    Result exitGame() const;

private:
    GameMediator mediator;
    UnitHandler units;
    BaseHandler base;
    InfoHandler info;
};
