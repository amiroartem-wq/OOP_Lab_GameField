#include "Handler.h"
#include "Commands.h"
#include <sstream>

using std::make_unique;
using std::string;
using std::unique_ptr;

namespace {
    
    bool digits(const string& text) {
        return !text.empty() && text.find_first_not_of("0123456789") == string::npos;
    }

    bool readId(const string& text, UnitId& id) {
        std::istringstream input(text);
        return digits(text) && (input >> id) && id > 0;
    }

    bool readNumber(const string& text, int& number) {
        std::istringstream input(text);
        return digits(text) && (input >> number) && number >= 0;
    }

    bool coordinates(const string& text, int& x, int& y) {
        const auto comma = text.find(',');
        if (comma == string::npos) return false;
        return readNumber(text.substr(0, comma), x) && readNumber(text.substr(comma + 1), y);
    }

    unique_ptr<Command> wrongFormat(string& error, const string& example) {
        error = "Неверные аргументы. Пример: " + example;
        return nullptr;
    }
}

unique_ptr<Command> Handler::handle(const Words& words, string& error) const {
    if (words.empty()) {
        error = "Пустая команда. Введите help.";
        return nullptr;
    }
    auto command = parse(words, error);
    
    if (command || !error.empty()) return command;
    if (next) return next->handle(words, error);
    error = "Неизвестная команда «" + words[0] + "». Введите help.";
    return nullptr;
}

unique_ptr<Command> UnitHandler::parse(const Words& words, string& error) const {
    const string& action = words[0];
    UnitId id = 0;
    UnitId target = 0;
    int x = 0, y = 0;
    if (action == "create") {
        if (words.size() != 5 || words[1] != "unit" || words[3] != "at" ||
            !coordinates(words[4], x, y)) {
            return wrongFormat(error, "create unit swordsman at 1,0");
        }
        return make_unique<CreateUnitCommand>(words[2], x, y);
    }
    if (action == "move") {
        if (words.size() != 5 || words[1] != "unit" || !readId(words[2], id) ||
            words[3] != "to" || !coordinates(words[4], x, y)) {
            return wrongFormat(error, "move unit 1 to 1,1");
        }
        return make_unique<MoveUnitCommand>(id, x, y);
    }
    if (action == "attack" || action == "heal") {
        if (words.size() != 5 || words[1] != "unit" || !readId(words[2], id) ||
            words[3] != "target" || !readId(words[4], target)) {
            return wrongFormat(error, action + " unit 1 target 2");
        }
        if (action == "attack") return make_unique<AttackCommand>(id, target);
        return make_unique<HealCommand>(id, target);
    }
    if (action == "collect") {
        int chest = 0;
        if (words.size() != 5 || words[1] != "unit" || !readId(words[2], id) ||
            words[3] != "from" || !readNumber(words[4], chest) || chest == 0) {
            return wrongFormat(error, "collect unit 1 from 1");
        }
        return make_unique<CollectResourceCommand>(id, chest);
    }
    if (action == "interact" || action == "deposit") {
        if (words.size() != 3 || words[1] != "unit" || !readId(words[2], id)) {
            return wrongFormat(error, action + " unit 1");
        }
        if (action == "interact") return make_unique<InteractCommand>(id);
        return make_unique<DepositCommand>(id);
    }
    return nullptr;
}

unique_ptr<Command> BaseHandler::parse(const Words& words, string& error) const {
    const string& action = words[0];
    int building = 0;
    if (action == "build") {
        int x = 0, y = 0;
        if (words.size() != 4 || words[2] != "at" || !coordinates(words[3], x, y)) {
            return wrongFormat(error, "build barracks at 3,3");
        }
        return make_unique<BuildBuildingCommand>(words[1], x, y);
    }
    if (action == "research") {
        if (words.size() != 2) return wrongFormat(error, "research attack_upgrade");
        return make_unique<ResearchCommand>(words[1]);
    }
    if (action == "distribute") {
        int amount = 0;
        if (words.size() != 5 || words[2] != "to" || !readNumber(words[4], amount) || amount == 0) {
            return wrongFormat(error, "distribute wood to 1 50");
        }
        
        if (words[3] != "barracks" && (!readNumber(words[3], building) || building == 0)) {
            return wrongFormat(error, "distribute wood to 1 50");
        }
        return make_unique<DistributeResourcesCommand>(words[1], building, amount);
    }
    if (action == "produce") {
        if (words.size() != 4 || words[2] != "in" || !readNumber(words[3], building) || building == 0) {
            return wrongFormat(error, "produce infantry in 1");
        }
        return make_unique<ProduceUnitCommand>(words[1], building);
    }
    return nullptr;
}

unique_ptr<Command> InfoHandler::parse(const Words& words, string& error) const {
    const string& action = words[0];
    if (action == "stats") {
        if (words.size() > 2) return wrongFormat(error, "stats units");
        if (words.size() == 1) return make_unique<StatsCommand>("");
        return make_unique<StatsCommand>(words[1]);
    }
    if (action == "turn" || action == "help" || action == "exit") {
        if (words.size() != 1) return wrongFormat(error, action);
        if (action == "turn") return make_unique<TurnCommand>();
        if (action == "help") return make_unique<HelpCommand>();
        return make_unique<ExitCommand>();
    }
    return nullptr;
}
