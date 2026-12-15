#pragma once
#include "GameFacade.h"


class Command {
public:
    virtual ~Command() = default;
    virtual Result execute(GameFacade& game) const = 0;
};

class CreateUnitCommand final : public Command {
    std::string type;
    int x;
    int y;

public:
    CreateUnitCommand(const std::string& type, int x, int y)
        : type(type), x(x), y(y) {}
    Result execute(GameFacade& game) const override {
        return game.createUnit(type, x, y);
    }
};

class MoveUnitCommand final : public Command {
    UnitId id;
    int x;
    int y;

public:
    MoveUnitCommand(UnitId id, int x, int y)
        : id(id), x(x), y(y) {}
    Result execute(GameFacade& game) const override {
        return game.moveUnit(id, x, y);
    }
};

class AttackCommand final : public Command {
    UnitId id;
    UnitId targetId;

public:
    AttackCommand(UnitId id, UnitId targetId)
        : id(id), targetId(targetId) {}
    Result execute(GameFacade& game) const override {
        return game.attack(id, targetId);
    }
};

class HealCommand final : public Command {
    UnitId id;
    UnitId targetId;

public:
    HealCommand(UnitId id, UnitId targetId)
        : id(id), targetId(targetId) {}
    Result execute(GameFacade& game) const override {
        return game.heal(id, targetId);
    }
};

class CollectResourceCommand final : public Command {
    UnitId id;
    int chestId;

public:
    CollectResourceCommand(UnitId id, int chestId)
        : id(id), chestId(chestId) {}
    Result execute(GameFacade& game) const override {
        return game.collectResource(id, chestId);
    }
};

class DepositCommand final : public Command {
    UnitId id;

public:
    explicit DepositCommand(UnitId id)
        : id(id) {}
    Result execute(GameFacade& game) const override {
        return game.deposit(id);
    }
};

class InteractCommand final : public Command {
    UnitId id;

public:
    explicit InteractCommand(UnitId id)
        : id(id) {}
    Result execute(GameFacade& game) const override {
        return game.interact(id);
    }
};

class BuildBuildingCommand final : public Command {
    std::string type;
    int x;
    int y;

public:
    BuildBuildingCommand(const std::string& type, int x, int y)
        : type(type), x(x), y(y) {}
    Result execute(GameFacade& game) const override {
        return game.buildBuilding(type, x, y);
    }
};

class ResearchCommand final : public Command {
    std::string technology;

public:
    explicit ResearchCommand(const std::string& technology)
        : technology(technology) {}
    Result execute(GameFacade& game) const override {
        return game.research(technology);
    }
};

class DistributeResourcesCommand final : public Command {
    std::string resource;
    int buildingId;
    int amount;

public:
    DistributeResourcesCommand(const std::string& resource, int buildingId, int amount)
        : resource(resource), buildingId(buildingId), amount(amount) {}
    Result execute(GameFacade& game) const override {
        return game.distributeResources(resource, buildingId, amount);
    }
};

class ProduceUnitCommand final : public Command {
    std::string type;
    int buildingId;

public:
    ProduceUnitCommand(const std::string& type, int buildingId)
        : type(type), buildingId(buildingId) {}
    Result execute(GameFacade& game) const override {
        return game.produceUnit(type, buildingId);
    }
};

class StatsCommand final : public Command {
    std::string section;

public:
    explicit StatsCommand(const std::string& section)
        : section(section) {}
    Result execute(GameFacade& game) const override {
        return game.getStats(section);
    }
};

class TurnCommand final : public Command {
public:
    Result execute(GameFacade& game) const override {
        return game.nextTurn();
    }
};

class HelpCommand final : public Command {
public:
    Result execute(GameFacade& game) const override {
        return game.help();
    }
};

class ExitCommand final : public Command {
public:
    Result execute(GameFacade& game) const override {
        return game.exitGame();
    }
};
