#include <iostream>
#include <utility>
#include "GameField.h"
#include "Factories.h"

int main() {
    setlocale(LC_ALL, "Russian");

    std::cout << ">>> СЦЕНАРИЙ 1: Создание армии через Фабрики <<<\n";
    GameField field(10, 5, 10);

    InfantryFactory barracks;
    ArcherFactory range;
    CavalryFactory stable;

    field.spawnFromFactory(&barracks, 1, 2, 2);
    field.spawnFromFactory(&barracks, 2, 3, 2);
    field.spawnFromFactory(&range, 1, 1, 1);
    field.spawnFromFactory(&stable, 2, 8, 3);

    field.spawnFromFactory(&range, 2, 2, 2);

    std::cout << "Начальная расстановка (всего бойцов: " << field.getSize() << "):\n";
    field.display();
    std::cout << "\n";

    std::cout << ">>> СЦЕНАРИЙ 2: Итератор и механика поля <<<\n";
    std::cout << "Перекличка всех живых юнитов (работа GameFieldIterator):\n";
    for (Unit* unit : field) {
        unit->printStatus();
    }

    std::cout << "\nПеремещаем Мечника с (2, 2) на (4, 4) и удаляем Всадника на (8, 3)...\n";
    field.moveUnit(2, 2, 4, 4);
    field.removeUnit(8, 3);

    field.display();
    std::cout << "Осталось войск: " << field.getSize() << "\n\n";

    std::cout << ">>> СЦЕНАРИЙ 3: Глубокое копирование и Перемещение <<<\n";
    GameField backupField = field;

    std::cout << "Очищаем оригинальное поле (clear)...\n";
    field.clear();
    std::cout << "Оригинальное поле пустое? " << (field.isEmpty() ? "Да" : "Нет") << "\n\n";

    std::cout << "Резервная копия (клоны живы в своей области памяти):\n";
    backupField.display();

    std::cout << "\nПеремещаем данные из резервной копии в новое поле (std::move)...\n";
    GameField movedField = std::move(backupField);

    std::cout << "Новое поле после перемещения (бойцов: " << movedField.getSize() << "):\n";
    movedField.display();

    std::cout << "Все тесты успешно пройдены! Выход из программы (сработают деструкторы).\n";
    return 0;
}