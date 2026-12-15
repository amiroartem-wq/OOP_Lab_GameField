#include "GameMediator.h"
#include "Base.h"
#include <cstdlib>
#include <sstream>
#include <stdexcept>

using std::string;
using std::to_string;

namespace {
    const int chestX = 1;
    const int chestY = 1;
    const int healCost = 5;

    string position(int x, int y) {
        return "(" + to_string(x) + ", " + to_string(y) + ")";
    }

    Result missingUnit(UnitId id) {
        return {false, "На поле нет живого бойца #" + to_string(id) + "."};
    }
}

GameMediator::GameMediator() {
    if (!field.placeBase(0, 0, 200, 12, 10, 150) ||
        !field.setTerrain(2, 1, TerrainKind::Forest) ||
        !field.setTerrain(4, 1, TerrainKind::Swamp) ||
        !field.placeObject(chestX, chestY, std::make_unique<TreasureChest>()) ||
        !field.placeObject(0, 2, std::make_unique<Trap>()) ||
        !field.placeObject(1, 2, std::make_unique<EnergySource>()) ||
        !field.placeObject(2, 2, std::make_unique<Altar>())) {
        throw std::runtime_error("Не удалось подготовить поле.");
    }
}

Result GameMediator::createUnit(const string& type, int x, int y) {
    return recruit(type, x, y, 0);
}

Result GameMediator::recruit(const string& type, int x, int y, int buildingId) {
    UnitFactory* factory = nullptr;
    int number = 1;
    if (type == "swordsman" || type == "infantry") {
        factory = &infantry;
    } else if (type == "spearman") {
        factory = &infantry;
        number = 2;
    } else if (type == "longbowman" || type == "archer") {
        factory = &archers;
    } else if (type == "crossbowman") {
        factory = &archers;
        number = 2;
    } else if (type == "horselancer" || type == "cavalry") {
        factory = &cavalry;
    } else if (type == "horsemorningstar") {
        factory = &cavalry;
        number = 2;
    } else {
        return {false, "Неизвестный тип бойца. Список есть в help."};
    }

    Base* base = field.getBase();
    if (!field.isFree(x, y)) {
        return {false, "Клетка занята или находится за границей поля."};
    }
    Unit* unit = base->createUnit(*factory, number, x, y, buildingId);
    if (!unit) {
        return {false, "Наём отклонён. Проверьте ландшафт, лимит и запас ресурсов (нужно 10)."};
    }
    return {true, unit->getType() + " #" + to_string(unit->getId()) + " в " +
        position(x, y) + ". Атака " + to_string(unit->getEffectiveAttack()) +
        ". Казна " + to_string(base->getResources()) + ".", unit->getId()};
}

Result GameMediator::moveUnit(UnitId id, int x, int y) {
    Unit* unit = field.findUnit(id);
    if (!unit) return missingUnit(id);
    if (unit->getMovementDelay() > 0) {
        return {false, "До перемещения осталось ходов: " + to_string(unit->getMovementDelay()) +
            ". Введите turn."};
    }
    if (!field.moveUnit(unit->getX(), unit->getY(), x, y)) {
        return {false, "Вход запрещён или клетка недоступна. Боец остался в " +
            position(unit->getX(), unit->getY()) + "."};
    }
    return {true, "Боец #" + to_string(id) + " в " + position(x, y) +
        ". Защита " + to_string(unit->getEffectiveArmor()) +
        ", задержка " + to_string(unit->getMovementDelay()) + "."};
}

Result GameMediator::attack(UnitId id, UnitId targetId) {
    const Unit* attacker = field.findUnit(id);
    const Unit* target = field.findUnit(targetId);
    if (!attacker) return missingUnit(id);
    if (!target) return missingUnit(targetId);

    const int before = target->getHealth().getCurrent();
    const int x = target->getX();
    const int y = target->getY();
    if (!field.attackUnit(attacker->getX(), attacker->getY(), x, y)) {
        return {false, "Для атаки нужны два бойца на соседних по стороне клетках."};
    }
    // Поле могло удалить погибшего. Заново проверяем клетку.
    target = field.getUnit(x, y);
    const int after = target ? target->getHealth().getCurrent() : 0;
    string message = "Цель #" + to_string(targetId) + " потеряла " + to_string(before - after) +
        " HP. Осталось " + to_string(after) + " HP.";
    if (!target) message += " Боец погиб, место в отряде свободно.";
    return {true, message};
}

Result GameMediator::heal(UnitId id, UnitId targetId) {
    const Unit* helper = field.findUnit(id);
    Unit* target = field.findUnit(targetId);
    if (!helper) return missingUnit(id);
    if (!target) return missingUnit(targetId);
    const int distance = std::abs(helper->getX() - target->getX()) +
                         std::abs(helper->getY() - target->getY());
    if (distance != 1) return {false, "Помочь можно соседу по стороне."};
    const Health& hp = target->getHealth();
    const int before = hp.getCurrent();
    if (before == hp.getMax()) return {false, "У бойца уже полное здоровье."};
    if (!field.getBase()->spend(healCost)) return {false, "На лечение нужно 5 ресурсов."};
    target->heal(30);
    return {true, "Боец #" + to_string(targetId) + " восстановил " +
        to_string(hp.getCurrent() - before) + " HP. Теперь " + to_string(hp.getCurrent()) +
        "/" + to_string(hp.getMax()) + " HP."};
}

Result GameMediator::collectResource(UnitId id, int chestId) {
    const Unit* unit = field.findUnit(id);
    if (!unit) return missingUnit(id);
    if (chestId != 1) return {false, "На карте есть только сундук #1."};
    if (unit->getX() != chestX || unit->getY() != chestY) {
        return {false, "Сначала встаньте на клетку сундука #1 " + position(chestX, chestY) + "."};
    }
    if (!field.interactAt(chestX, chestY)) return {false, "Сундук уже пуст."};
    return {true, "Личный запас бойца #" + to_string(id) + " теперь " +
        to_string(unit->getResources()) + ". Для передачи базе введите deposit unit " + to_string(id) + "."};
}

Result GameMediator::deposit(UnitId id) {
    Unit* unit = field.findUnit(id);
    if (!unit) return missingUnit(id);
    Base* base = field.getBase();
    const auto amount = unit->getResources();
    if (!base->deposit(*unit)) return {false, "Нет добычи для передачи базе."};
    return {true, "Базе передано " + to_string(amount) + ". Казна " + to_string(base->getResources()) + "."};
}

Result GameMediator::interact(UnitId id) {
    Unit* unit = field.findUnit(id);
    if (!unit) return missingUnit(id);
    const int x = unit->getX();
    const int y = unit->getY();
    if (x == chestX && y == chestY) return collectResource(id, 1);
    if (!field.interactAt(x, y)) return {false, "На этой клетке нет доступного эффекта."};
    unit = field.getUnit(x, y);
    if (!unit) return {true, "Боец погиб в ловушке."};
    return {true, "Боец #" + to_string(id) + " после взаимодействия: HP " +
        to_string(unit->getHealth().getCurrent()) + ", атака " + to_string(unit->getEffectiveAttack()) +
        ", защита " + to_string(unit->getEffectiveArmor()) + "."};
}

Result GameMediator::buildBuilding(const string& type, int x, int y) {
    if (type != "barracks") return {false, "Доступное здание — barracks."};
    Base* base = field.getBase();
    if (base->getResources() < Base::buildCost) return {false, "Для строительства нужно 30 ресурсов."};
    const Building* building = base->buildBarracks(x, y);
    if (!building) return {false, "Для казармы нужна пустая клетка равнины."};
    return {true, "Построена казарма #" + to_string(building->id) + " в " + position(x, y) +
        ". Казна " + to_string(base->getResources()) + ".", static_cast<UnitId>(building->id)};
}

Result GameMediator::research(const string& technology) {
    if (technology != "attack_upgrade") return {false, "Доступно исследование attack_upgrade."};
    Base* base = field.getBase();
    if (base->hasAttackUpgrade()) return {false, "Улучшение атаки уже изучено."};
    if (!base->researchAttack()) return {false, "На исследование нужно 20 ресурсов."};
    return {true, "Атака нынешних и будущих бойцов увеличена на 5. Казна " +
        to_string(base->getResources()) + "."};
}

Result GameMediator::distributeResources(const string& resource, int buildingId, int amount) {
    if (resource != "wood") return {false, "Единственный ресурс — wood."};
    Base* base = field.getBase();
    if (buildingId == 0) {
        if (base->getBuildings().size() != 1) return {false, "Укажите номер существующей казармы."};
        buildingId = 1;
    }
    const Building* building = base->getBuilding(buildingId);
    if (!building) return {false, "Казарма не найдена."};
    if (!base->distributeResources(buildingId, amount)) {
        return {false, "Сумма должна быть положительной и не превышать запас базы."};
    }
    return {true, "В казарме #" + to_string(buildingId) + " теперь " +
        to_string(building->supplies) + ". Казна " + to_string(base->getResources()) + "."};
}

Result GameMediator::produceUnit(const string& type, int buildingId) {
    const Building* building = field.getBase()->getBuilding(buildingId);
    if (!building) return {false, "Казарма не найдена."};

   
    const int dx[] = {1, 0, -1, 0};
    const int dy[] = {0, 1, 0, -1};
    for (int i = 0; i < 4; ++i) {
        const int x = building->x + dx[i];
        const int y = building->y + dy[i];
        if (field.isEmptyPlain(x, y)) {
            return recruit(type, x, y, buildingId);
        }
    }
    return {false, "Рядом с казармой нет свободной равнины."};
}

Result GameMediator::nextTurn() {
    field.advanceTurn();
    return {true, "Начался следующий ход."};
}

Result GameMediator::getStats(const string& section) const {
    const Base* base = field.getBase();
    std::ostringstream out;
    const bool all = section.empty();
    if (all || section == "base") {
        out << "База " << position(base->getX(), base->getY()) << " | HP " << base->getHealth().getCurrent()
            << " | защита " << base->getDefenseLevel()
            << " | бойцов " << base->getUnitCount() << "/" << base->getMaxUnits() << '\n';
    }
    if (all || section == "units") {
        out << "Бойцы (ID, тип, клетка, характеристики)\n";
        if (field.isEmpty()) out << "  Отряд пуст.\n";
        for (const Unit* unit : field) {
            out << "  #" << unit->getId() << " " << unit->getType() << " "
                << position(unit->getX(), unit->getY())
                << " | HP " << unit->getHealth().getCurrent() << "/" << unit->getHealth().getMax()
                << " | атака " << unit->getEffectiveAttack() << " | защита " << unit->getEffectiveArmor()
                << " | задержка " << unit->getMovementDelay() << " | эффект " << unit->getBuffTurns()
                << " | добыча " << unit->getResources() << '\n';
        }
    }
    if (all || section == "buildings") {
        out << "Здания\n";
        if (base->getBuildings().empty()) out << "  Пока нет зданий.\n";
        for (const Building& building : base->getBuildings()) {
            out << "  Казарма #" << building.id << " " << position(building.x, building.y)
                << " | запас " << building.supplies << '\n';
        }
    }
    if (all || section == "resources") {
        std::int64_t stored = 0;
        for (const Building& building : base->getBuildings()) stored += building.supplies;
        out << "Ресурсы (wood) | казна " << base->getResources() << " | в казармах " << stored
            << " | всего у базы " << base->getResources() + stored << '\n';
    }
    if (all || section == "research") {
        out << "Исследование attack_upgrade | "
            << (base->hasAttackUpgrade() ? "изучено (+5)" : "доступно") << '\n';
    }
    if (all || section == "map") {
        out << "Карта 7 x 6. Начало (0, 0) слева сверху.\n";
        field.display(out);
        out << "B база, K казарма, . равнина, * лес, ~ болото, C сундук, T ловушка, E источник, A алтарь.\n";
    }
    string message = out.str();
    if (message.empty()) return {false, "Неизвестный раздел stats. Введите help."};
    message.pop_back();
    return {true, message};
}
