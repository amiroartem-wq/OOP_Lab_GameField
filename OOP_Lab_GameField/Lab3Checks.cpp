#include "LabChecks.h"
#include "GameFacade.h"
#include "Base.h"
#include <iostream>
#include <stdexcept>

using std::string;
using std::to_string;

namespace {
    void check(bool passed, const string& description) {
        if (!passed) throw std::runtime_error("ЛР3: " + description);
    }

    Result run(GameFacade& game, const string& line) {
        Result result = game.processInput(line);
        check(result.ok, line + " — " + result.message);
        return result;
    }

   
    void reject(GameFacade& game, const string& line, const string& reason = "") {
        const string before = run(game, "stats").message;
        const Result result = game.processInput(line);
        check(!result.ok && !result.quit, "ожидался отказ на " + line);
        check(result.message.find(reason) != string::npos, "другая причина отказа на " + line);
        check(run(game, "stats").message == before, "отказ изменил состояние на " + line);
    }

    void inputChecks() {
        GameFacade game;
        reject(game, "", "Пустая");
        reject(game, "movee unit 1 to 2,2", "Неизвестная команда");
        for (const char* line : {"move", "move unit 1 to -1,2", "move unit 1 to 2,3abc",
             "move unit 1 to 1,2,3", "attack unit 1 target 0", "heal unit -1 target 2",
             "create unit infantry at 1,2 extra", "build barracks at 99999999999,0",
             "research", "distribute wood to 1 -10", "produce archer in 0",
             "collect unit 1 from", "deposit unit 18446744073709551616", "stats units extra",
             "turn now", "exit now", "help me"}) {
            reject(game, line, "Неверные аргументы");
        }
        reject(game, "stats something", "раздел");
        reject(game, "move unit 99999 to 0,1", "нет живого");
        reject(game, "create unit mage at 5,5");
        reject(game, "create unit infantry at 7,5");
        reject(game, "create unit cavalry at 2,1");
        run(game, "  create   unit infantry at 5,5  ");
        run(game, "help");
        check(run(game, "exit").quit, "выход");
    }

    void combatChecks() {
        GameFacade game;
        const string sword = to_string(run(game, "create unit swordsman at 1,1").id);
        const string bow = to_string(run(game, "create unit archer at 3,1").id);
        const string attack = "attack unit " + sword + " target " + bow;
        const string heal = "heal unit " + sword + " target " + bow;
        reject(game, attack);
        reject(game, heal);
        run(game, "move unit " + bow + " to 2,1");
        reject(game, "move unit " + bow + " to 2,2", "ходов");
        check(run(game, attack).message.find("58 HP") != string::npos, "укрытие в лесу");
        check(run(game, heal).message.find("70/70") != string::npos, "предел здоровья");
        reject(game, heal);
        run(game, "turn");
        run(game, "move unit " + bow + " to 2,2");
        run(game, "interact unit " + bow);
        run(game, "research attack_upgrade");
        const string boosted = run(game, "stats units").message;
        check(boosted.find("атака 55") != string::npos, "алтарь и исследование");
        check(run(game, "stats units").message == boosted, "повторное чтение статистики");
        reject(game, "research attack_upgrade");
        run(game, "turn");
        run(game, "turn");
        check(run(game, "stats units").message.find("атака 40") != string::npos, "конец усиления");
        run(game, "move unit " + bow + " to 0,2");
        run(game, "interact unit " + bow);
        reject(game, "interact unit " + bow);
        check(run(game, "stats base").message.find("1/10") != string::npos, "освобождение места");
    }

    void economyChecks() {
        GameFacade game;
        const string id = to_string(run(game, "create unit infantry at 1,1").id);
        const string collect = "collect unit " + id + " from 1";
        reject(game, "collect unit " + id + " from 2");
        run(game, collect);
        reject(game, collect, "пуст");
        check(run(game, "stats resources").message.find("казна 140") != string::npos, "личная добыча");
        run(game, "deposit unit " + id);
        reject(game, "deposit unit " + id);
        for (const char* cell : {"0,0", "1,1", "2,1", "4,1", "0,2", "8,0"}) {
            reject(game, string("build barracks at ") + cell);
        }
        reject(game, "produce infantry in 1");
        run(game, "build barracks at 3,3");
        reject(game, "create unit infantry at 3,3");
        reject(game, "move unit " + id + " to 3,3");
        reject(game, "build barracks at 3,3");
        reject(game, "distribute wood to 2 50");
        reject(game, "distribute wood to 1 136");
        run(game, "research attack_upgrade");
        run(game, "distribute wood to barracks 4");
        run(game, "produce spearman in 1");
        check(run(game, "stats units").message.find("атака 35") != string::npos,
              "технология для нового бойца");
        check(run(game, "stats resources").message.find("казна 105 | в казармах 0") != string::npos,
              "оплата из двух запасов");
        run(game, "distribute wood to 1 105");
        reject(game, "build barracks at 6,5");
        reject(game, "create unit infantry at 4,4");
        run(game, "produce archer in 1");
        run(game, "produce cavalry in 1");
        run(game, "produce crossbowman in 1");
        reject(game, "produce infantry in 1", "нет свободной равнины");
        check(run(game, "stats buildings").message.find("запас 75") != string::npos, "запас казармы");
    }

    void limitChecks() {
        GameFacade game;
        run(game, "build barracks at 3,3");
        run(game, "build barracks at 5,4");
        reject(game, "distribute wood to barracks 10");
        run(game, "distribute wood to 2 90");
        reject(game, "produce infantry in 1");
        reject(game, "research attack_upgrade");
        run(game, "produce infantry in 2");
        check(run(game, "stats resources").message.find("в казармах 80") != string::npos,
              "деньги другой казармы защищены");

        GameFacade full;
        run(full, "build barracks at 3,3");
        for (int x = 1; x <= 5; ++x) {
            run(full, "create unit infantry at " + to_string(x) + ",0");
            run(full, "create unit horsemorningstar at " + to_string(x) + ",5");
        }
        run(full, "distribute wood to 1 10");
        reject(full, "produce cavalry in 1");
        reject(full, "create unit archer at 6,5");
    }

    void buildingCopyChecks() {
        GameField original(4, 3, 5);
        Base* base = original.placeBase(0, 0, 100, 5, 4, 100);
        check(base && base->buildBarracks(1, 0) && base->distributeResources(1, 15), "казарма");
        check(base->researchAttack(), "исследование");
        GameField copy = original;
        InfantryFactory factory;
        Unit* unit = copy.getBase()->createUnit(factory, 1, 1, 1, 1);
        check(unit && unit->getEffectiveAttack() == 30, "наём в копии");
        check(copy.getBase()->getBuilding(1)->supplies == 5 && base->getBuilding(1)->supplies == 15,
              "независимость запасов");
        check(!copy.moveUnit(1, 1, 1, 0) && original.isEmpty(), "независимость полей");
    }
}

void runLab3Checks() {
    inputChecks();
    std::cout << "[OK] Цепочка, команды и ошибки ввода\n";
    combatChecks();
    std::cout << "[OK] Перемещение, бой, лечение, алтарь и гибель\n";
    economyChecks();
    std::cout << "[OK] Добыча, казна, строительство, исследование и производство\n";
    limitChecks();
    std::cout << "[OK] Раздельные запасы казарм и лимит отряда\n";
    buildingCopyChecks();
    std::cout << "[OK] Независимость казармы и исследования в копии поля\n";
}
