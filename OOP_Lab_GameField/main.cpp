#include "Base.h"
#include "Factories.h"
#include "GameField.h"
#include "LabChecks.h"
#include <iostream>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

namespace {
    void require(bool success, const char* operation) {
        if (!success) {
            throw std::runtime_error(operation);
        }
    }

    void demonstrate() {
        InfantryFactory barracks;
        ArcherFactory range;
        CavalryFactory stable;
        GameField field(6, 3, 5);

        std::cout << "1. База и прежние фабрики\n";
        Base* base = field.placeBase(0, 0, 200, 12, 3, 80);
        require(base, "placeBase");
        Unit* sword = base->createUnit(barracks, 1, 1, 0);
        Unit* bow = base->createUnit(range, 1, 2, 0);
        Unit* horse = base->createUnit(stable, 1, 3, 0);
        require(sword && bow && horse, "createUnit");
        const UnitId swordId = sword->getId();
        const bool full = !base->createUnit(barracks, 2, 5, 0);
        require(full, "base limit");
        std::cout << "После трёх наймов в запасе " << base->getResources()
                  << ". Четвёртый наём отклонён.\n";

        require(field.setTerrain(4, 0, TerrainKind::Forest), "forest");
        require(field.setTerrain(3, 1, TerrainKind::Swamp), "swamp");
        require(field.placeObject(1, 0, std::make_unique<TreasureChest>()), "chest");
        require(field.placeObject(1, 1, std::make_unique<Trap>()), "trap");
        require(field.placeObject(1, 2, std::make_unique<EnergySource>()), "source");
        require(field.placeObject(2, 1, std::make_unique<Altar>()), "altar");
        field.display();

        std::cout << "\n2. Проход и задержка движения\n";
        require(!field.moveUnit(3, 0, 4, 0), "forest must block cavalry");
        std::cout << "Лес отклонил всадника. Координаты (" << horse->getX()
                  << ", " << horse->getY() << ").\n";
        require(field.moveUnit(2, 0, 4, 0), "archer enters forest");
        const Terrain& forest = *field.getTerrainMap().getTerrainAt(4, 0);
        std::cout << "Лучник в лесу. Скорость ×" << forest.speedMultiplier(*bow)
                  << ", защита " << bow->getEffectiveArmor() << ".\n";
        require(field.moveUnit(3, 0, 3, 1), "cavalry enters swamp");
        require(!field.moveUnit(3, 1, 3, 2), "swamp delay");
        std::cout << "Всадник в болоте ждёт " << horse->getMovementDelay() << " хода.\n";
        while (horse->getMovementDelay() > 0) {
            field.advanceTurn();
        }
        require(field.moveUnit(3, 1, 3, 2), "cavalry leaves swamp");

        std::cout << "\n3. Четыре нейтральных объекта\n";
        require(field.interactAt(1, 0) && !field.interactAt(1, 0), "one-shot chest");
        std::cout << "Сундук. Личные ресурсы мечника " << sword->getResources() << ".\n";
        require(field.moveUnit(1, 0, 1, 1) && field.interactAt(1, 1), "trap interaction");
        std::cout << "Ловушка. У мечника " << sword->getHealth().getCurrent() << " HP.\n";
        require(field.moveUnit(1, 1, 1, 2) && field.interactAt(1, 2), "source interaction");
        std::cout << "Источник. У мечника " << sword->getHealth().getCurrent() << " HP.\n";
        require(field.moveUnit(1, 2, 2, 1) && field.interactAt(2, 1), "first altar strategy");
        require(field.moveUnit(2, 1, 2, 2), "free altar");
        require(field.moveUnit(4, 0, 2, 1) && field.interactAt(2, 1), "second altar strategy");
        std::cout << "Один алтарь. Защита мечника " << sword->getEffectiveArmor()
                  << ", атака лучника " << bow->getEffectiveAttack() << ".\n";

        std::cout << "\n4. Поединок на соседних клетках и освобождение лимита\n";
        for (int turn = 1; field.getUnit(2, 2); ++turn) {
            std::cout << "Ход " << turn << '\n';
            require(field.attackUnit(2, 1, 2, 2), "adjacent attack");
            field.advanceTurn();
        }
        require(!base->removeUnit(swordId), "already released");
        std::cout << "После гибели бойцов у базы " << base->getUnitCount() << ".\n";
        require(base->createUnit(barracks, 2, 2, 2), "replacement recruit");
        std::cout << "После найма копейщика " << base->getUnitCount()
                  << " бойца. Остаток казны " << base->getResources() << ".\n";
        field.display();
    }
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        const std::string mode = argc > 1 ? argv[1] : "";
        if (argc == 1) {
            demonstrate();
        } else if (argc == 2 && mode == "--lab1") {
            runLab1();
        } else if (argc == 2 && mode == "--test") {
            runChecks();
        } else {
            std::cerr << "Запуск: gamefield [--test | --lab1]\n";
            return 2;
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
