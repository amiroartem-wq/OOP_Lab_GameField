#include "GameFacade.h"
#include "LabChecks.h"
#include <iostream>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#endif

using std::cout;
using std::string;

namespace {
    Result runCommand(GameFacade& game, const string& input) {
        cout << "> " << input << '\n';
        Result result = game.processInput(input);
        if (!result.ok) cout << "Отказ. ";
        cout << result.message << '\n';
        return result;
    }

    
    Result show(GameFacade& game, const string& input, bool expected = true) {
        Result result = runCommand(game, input);
        if (result.ok != expected) {
            throw std::runtime_error("Неожиданный результат команды " + input);
        }
        return result;
    }

    void demonstrate(GameFacade& game) {
        cout << "\n1. База и наём через прежние фабрики\n";
        show(game, "stats base");
        const string sword = std::to_string(show(game, "create unit swordsman at 1,0").id);
        const string bow = std::to_string(show(game, "create unit longbowman at 3,1").id);
        const string horse = std::to_string(show(game, "create unit horselancer at 4,0").id);
        show(game, "stats units");

        cout << "\n2. Лес, бой и лечение. Для конницы лес закрыт.\n";
        show(game, "move unit " + horse + " to 2,1", false);
        show(game, "move unit " + bow + " to 2,1");
        show(game, "move unit " + sword + " to 1,1");
        show(game, "attack unit " + sword + " target " + bow);
        show(game, "heal unit " + sword + " target " + bow);
        show(game, "turn");
        show(game, "move unit " + bow + " to 2,2");
        show(game, "interact unit " + bow);

        cout << "\n3. Строительство, исследование и производство\n";
        const string barracks = std::to_string(show(game, "build barracks at 3,3").id);
        show(game, "research attack_upgrade");
        show(game, "produce spearman in " + barracks);

        cout << "\n4. Сундук, передача добычи и снабжение казармы\n";
        show(game, "collect unit " + sword + " from 1");
        show(game, "collect unit " + sword + " from 1", false);
        show(game, "deposit unit " + sword);
        show(game, "distribute wood to " + barracks + " 50");
        show(game, "produce infantry in " + barracks);
        show(game, "stats");
    }

    void play(GameFacade& game) {
        cout << "\nРучное управление. Введите help для справки, stats для просмотра игры, exit для выхода.\n";
        string input;
        while (true) {
            cout << "\nКоманда: ";
            if (!std::getline(std::cin, input)) break;
            Result result = runCommand(game, input);
            if (result.quit) break;
        }
    }
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        const string mode = argc > 1 ? argv[1] : "";
        if (argc > 2) {
            std::cerr << "Укажите только один режим запуска.\n";
            return 2;
        }
        if (argc == 1 || mode == "--demo" || mode == "--play") {
            cout << "Лабораторная работа № 3. Управление игровым полем\n";
            GameFacade game;
            if (mode != "--play") demonstrate(game);
            if (mode != "--demo") play(game);
        } else if (mode == "--lab1") {
            runLab1();
        } else if (mode == "--lab2") {
            runLab2();
        } else if (mode == "--test") {
            runChecks();
            runLab3Checks();
        } else {
            std::cerr << "Запуск: gamefield [--demo | --play | --test | --lab1 | --lab2]\n";
            return 2;
        }
    } catch (const std::exception& error) {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
