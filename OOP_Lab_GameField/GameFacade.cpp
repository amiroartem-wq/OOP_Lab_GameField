#include "GameFacade.h"
#include "Commands.h"
#include <sstream>

GameFacade::GameFacade() {
    units.setNext(base);
    base.setNext(info);
}

Result GameFacade::processInput(const std::string& input) {
    std::istringstream stream(input);
    Words words;
    std::string word;
    while (stream >> word) {
        words.push_back(word);
    }

    std::string error;
    std::unique_ptr<Command> command = units.handle(words, error);
    if (!command) {
        return {false, error};
    }
    return command->execute(*this);
}

Result GameFacade::help() const {
    return {true, R"(Команды пишутся маленькими английскими буквами. Вместо ID введите номер из stats.
  create unit TYPE at X,Y       нанять за 10
  move unit ID to X,Y           переместить бойца
  attack unit ID target ID      атаковать соседа по стороне
  heal unit ID target ID        вылечить соседа на 30 HP за 5
  collect unit ID from 1        открыть сундук на (1,1) один раз
  deposit unit ID               передать личную добычу базе
  interact unit ID              использовать объект под бойцом
  turn                          уменьшить задержки и сроки усилений на один ход
  build barracks at X,Y         построить казарму за 30 на пустой равнине
  research attack_upgrade       прибавить 5 к атаке отряда за 20, один раз
  distribute wood to ID N       передать N из казны в казарму с номером ID
  produce TYPE in ID            выпустить бойца за 10 рядом с казармой
  stats                         вся статистика и карта
  stats units / buildings / resources / research / base / map   один раздел
  help                          эта справка
  exit                          выйти
TYPE: swordsman, spearman, longbowman, crossbowman, horselancer, horsemorningstar.
Также infantry, archer, cavalry выбирают первый тип своей категории.
X от 0 до 6, Y от 0 до 5. Пример: create unit spearman at 5,5
Объекты: сундук (1,1), ловушка (0,2), источник (1,2), алтарь (2,2).
Вместо номера единственной казармы в distribute можно указать barracks.)"};
}

Result GameFacade::exitGame() const {
    return {true, "Игра завершена.", 0, true};
}
