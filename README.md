# Игровое поле и иерархия юнитов на C++

Лабораторная работа по ООП: класс игрового поля `GameField` с глубоким копированием и семантикой перемещения (Правило пяти), трёхуровневая иерархия боевых юнитов, паттерн «Фабричный метод» для создания войск и собственный итератор для обхода живых бойцов на поле.

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![Сборка](https://img.shields.io/badge/MSVC%20%2F%20g%2B%2B-success-brightgreen)
![Memory](https://img.shields.io/badge/RAII%20%2B%20Rule%20of%20Five-без%20утечек-brightgreen)

## Содержание

1. [Цель и задача](#цель-и-задача)
2. [Структура проекта](#структура-проекта)
3. [Сборка и запуск](#сборка-и-запуск)
4. [Архитектура и UML](#архитектура-и-uml)
5. [Паттерн «Фабричный метод»](#паттерн-фабричный-метод)
6. [Паттерн «Итератор»](#паттерн-итератор)
7. [Правило пяти](#правило-пяти)
8. [Демонстрационные сценарии](#демонстрационные-сценарии)
9. [Тестирование](#тестирование)
10. [Соответствие критериям оценки](#соответствие-критериям-оценки)
11. [Выводы](#выводы)

---

## Цель и задача

**Цель.** Освоить основные принципы ООП (инкапсуляция, наследование, полиморфизм, абстракция) на примере ядра тактической игры: разработать контейнер игрового поля, иерархию юнитов с классами-атрибутами, реализовать паттерн «Фабричный метод» для спавна бойцов и собственный итератор для обхода непустых клеток поля.

**Что реализовано.**

| Компонент | Описание |
|---|---|
| `GameField` | Двумерное игровое поле с лимитом юнитов, добавлением, удалением, перемещением по координатам, спавном через фабрики, глубоким копированием и перемещением |
| `Unit` | Абстрактный базовый класс бойца: имя, координаты `(x, y)`, композиция классов характеристик, виртуальные методы `getType()` и `clone()` |
| Специализации и юниты | 3 боевых класса × 2 реализации: `Infantry` (`Swordsman`, `Spearman`), `Archer` (`Longbowman`, `Crossbowman`), `Cavalry` (`HorseLancer`, `HorseMorningstar`) |
| Классы-атрибуты | `Health`, `Armor`, `Attack` с инкапсуляцией логики расчёта урона и защитой здоровья от ухода в минус |
| `UnitFactory` и 3 фабрики | Паттерн «Фабричный метод» (`InfantryFactory`, `ArcherFactory`, `CavalryFactory`) |
| `GameFieldIterator` | Собственный итератор для обхода только занятых клеток (пропускает `nullptr`), совместимый с range-based `for` |
| `main.cpp` | Набор демонстрационных сценариев работы всех систем |

---

## Структура проекта

```text
.
├── Attributes.h / Attributes.cpp     классы характеристик: Health, Armor, Attack
├── Units.h / Units.cpp               абстрактный класс Unit, специализации и 6 классов бойцов
├── Factories.h / Factories.cpp       интерфейс UnitFactory и фабрики родов войск
├── GameField.h / GameField.cpp       класс поля GameField и итератор GameFieldIterator
├── main.cpp                          демонстрационные сценарии (Этапы 1–5)
├── .gitignore                        исключает служебные папки Visual Studio (.vs, x64, Debug) и *.exe
├── run.bat                           скрипт сборки и запуска программы в Windows
└── README.md                         документация и отчёт по лабораторной работе
```

Заголовочные файлы защищены директивой `#pragma once`, глобальное `using namespace std` не используется, строковые параметры передаются по константной ссылке `const std::string&`.

---

## Сборка и запуск

Проект использует стандарт C++17 и не требует сторонних библиотек.

### Вариант 1. Visual Studio
Откройте проект в Visual Studio и нажмите `Ctrl + F5` (Запуск без отладки).

### Вариант 2. Командная строка (g++)
Из корня проекта выполните команду сборки:

```bash
g++ -std=c++17 main.cpp Attributes.cpp Units.cpp Factories.cpp GameField.cpp -o gamefield.exe
```

Для запуска в Windows используйте `run.bat` или выполните `./gamefield.exe`.

---

## Архитектура и UML

### Общая диаграмма

```mermaid
classDiagram
    class GameField {
        -int width
        -int height
        -int maxUnits
        -int currentUnitsCount
        -vector~vector~Unit*~~ grid
        +GameField(int w, int h, int maxU)
        +~GameField()
        +addUnit(Unit* unit) bool
        +removeUnit(int x, int y) bool
        +moveUnit(int fromX, int fromY, int toX, int toY) bool
        +getUnit(int x, int y) Unit*
        +getSize() int
        +isEmpty() bool
        +clear() void
        +display() void
        +spawnFromFactory(UnitFactory* factory, int unitType, int x, int y) void
        +begin() GameFieldIterator
        +end() GameFieldIterator
    }
    class GameFieldIterator {
        -const GameField* field
        -int currX
        -int currY
        -moveToNext() void
        +operator++() GameFieldIterator
        +operator*() Unit*
        +operator!=(GameFieldIterator) bool
    }
    class Unit {
        <<abstract>>
        #string name
        #int x
        #int y
        #Health health
        #Armor armor
        #Attack attack
        +takeDamage(int rawDamage) void
        +setPosition(int newX, int newY) void
        +getX() int
        +getY() int
        +isAlive() bool
        +printStatus() void
        +getType()* string
        +clone()* Unit*
    }
    class Health {
        -int current
        -int max
        +decrease(int amount) void
        +getCurrent() int
        +getMax() int
        +isAlive() bool
    }
    class Armor {
        -int value
        +getValue() int
    }
    class Attack {
        -int value
        +getValue() int
        +calculateDamage(int targetArmor) int
    }
    class UnitFactory {
        <<abstract>>
        +createUnit(int type, int x, int y)* Unit*
    }
    GameField "1" *-- "0..*" Unit : владеет указателями в grid
    GameField ..> GameFieldIterator : создаёт
    GameFieldIterator ..> Unit : обходит непустые клетки
    Unit *-- Health
    Unit *-- Armor
    Unit *-- Attack
    GameField ..> UnitFactory : spawnFromFactory
    UnitFactory ..> Unit : создаёт
```

### Иерархия юнитов

Построена трёхуровневая иерархия наследования: базовый абстрактный класс `Unit`, три промежуточных класса специализаций (`Infantry`, `Archer`, `Cavalry`) и шесть конечных классов конкретных бойцов.

```mermaid
classDiagram
    class Unit {
        <<abstract>>
    }
    class Infantry {
        using Unit::Unit
    }
    class Archer {
        using Unit::Unit
    }
    class Cavalry {
        using Unit::Unit
    }
    Unit <|-- Infantry
    Unit <|-- Archer
    Unit <|-- Cavalry
    Infantry <|-- Swordsman
    Infantry <|-- Spearman
    Archer <|-- Longbowman
    Archer <|-- Crossbowman
    Cavalry <|-- HorseLancer
    Cavalry <|-- HorseMorningstar
```

Промежуточные классы используют директиву `using Unit::Unit;` для наследования конструктора базового класса без дублирования кода, а конечные классы задают конкретные характеристики здоровья, брони и атаки.

### Классы-атрибуты

Характеристики бойца выделены в отдельные классы (композиция), которые инкапсулируют данные и бизнес-логику их изменения.

| Класс | Поля | Правило и логика |
|---|---|---|
| `Health` | `current`, `max` (`int`) | Метод `decrease(amount)` уменьшает здоровье, но не даёт ему опуститься ниже `0`. Метод `isAlive()` проверяет `current > 0` |
| `Armor` | `value` (`int`) | Хранит показатель защиты юнита и предоставляет геттер `getValue()` |
| `Attack` | `value` (`int`) | Метод `calculateDamage(targetArmor)` вычисляет итоговый урон по формуле `value - targetArmor` (если результат `< 0`, возвращает `0`) |

### Ключевые проектные решения

| Решение | Как реализовано | Зачем |
|---|---|---|
| Хранение поля | `std::vector<std::vector<Unit*>> grid` | Позволяет обращаться к любой клетке `(x, y)` за $O(1)$ и хранить полиморфные объекты разных типов |
| Защита памяти при спавне | Проверка результата `addUnit()` внутри `spawnFromFactory()` | Если клетка занята или превышен лимит поля, созданный фабрикой юнит немедленно удаляется через `delete`, исключая утечку памяти |
| Глубокое копирование | Виртуальный метод `clone()` в каждом классе бойца (`new Swordsman(*this)`) | При копировании `GameField` создаются независимые копии солдат того же динамического типа |
| Отображение сетки | Вывод первой буквы типа `grid[y][x]->getType()[0]` | Сохраняет ровную геометрию матрицы в консоли при полиморфном вызове |
| Передача параметров | Константные ссылки `const std::string&` и `const GameField&` | Избегает лишнего копирования объектов в памяти |

---

## Паттерн «Фабричный метод»

**Идея.** Класс игрового поля `GameField` не знает о конкретных классах бойцов (`Swordsman`, `Crossbowman` и др.) и не вызывает оператор `new` напрямую. Он обращается к абстрактному интерфейсу `UnitFactory`, делегируя создание объекта конкретной фабрике.

### Роли в паттерне

| Роль | Класс |
|---|---|
| Создатель (Creator) | `UnitFactory` с чисто виртуальным методом `createUnit(int type, int x, int y)` |
| Конкретные создатели | `InfantryFactory`, `ArcherFactory`, `CavalryFactory` |
| Продукт (Product) | Абстрактный класс `Unit` |
| Конкретные продукты | `Swordsman`, `Spearman`, `Longbowman`, `Crossbowman`, `HorseLancer`, `HorseMorningstar` |

### Диаграмма

```mermaid
classDiagram
    class UnitFactory {
        <<abstract>>
        +createUnit(int type, int x, int y)* Unit*
        +~UnitFactory()
    }
    class Unit {
        <<abstract>>
    }
    UnitFactory <|-- InfantryFactory
    UnitFactory <|-- ArcherFactory
    UnitFactory <|-- CavalryFactory
    InfantryFactory ..> Swordsman : type == 1
    InfantryFactory ..> Spearman : type == 2
    ArcherFactory ..> Longbowman : type == 1
    ArcherFactory ..> Crossbowman : type == 2
    CavalryFactory ..> HorseLancer : type == 1
    CavalryFactory ..> HorseMorningstar : type == 2
    Unit <|-- Swordsman
    Unit <|-- Spearman
    Unit <|-- Longbowman
    Unit <|-- Crossbowman
    Unit <|-- HorseLancer
    Unit <|-- HorseMorningstar
```

### Реализация

Интерфейс фабрики (`Factories.h`):

```cpp
class UnitFactory {
public:
    virtual ~UnitFactory() {}
    virtual Unit* createUnit(int type, int x, int y) = 0;
};
```

Конкретная фабрика пехоты (`Factories.cpp`):

```cpp
Unit* InfantryFactory::createUnit(int type, int x, int y) {
    if (type == 1) return new Swordsman(x, y);
    if (type == 2) return new Spearman(x, y);
    return nullptr;
}
```

### Как создаётся и размещается юнит

```mermaid
sequenceDiagram
    participant M as main.cpp
    participant GF as GameField
    participant F as InfantryFactory
    participant S as Swordsman
    M->>GF: spawnFromFactory(&barracks, 1, 2, 2)
    GF->>F: createUnit(1, 2, 2)
    F->>S: new Swordsman(2, 2)
    S-->>F: указатель Unit*
    F-->>GF: указатель Unit*
    GF->>GF: addUnit(newUnit) — проверка границ, лимита и свободы клетки
    alt Клетка свободна и лимит не превышен
        GF->>GF: Записать Unit* в grid[2][2], увеличить счётчик
    else Ошибка размещения (клетка занята)
        GF->>S: delete newUnit (предотвращение утечки)
    end
```

---

## Паттерн «Итератор»

**Идея.** Игровое поле представляет собой разреженную матрицу, где большинство клеток пусты (`nullptr`). `GameFieldIterator` инкапсулирует логику двумерного поиска и позволяет обходить **только живых бойцов** с помощью стандартного цикла `for (Unit* unit : field)`.

### Операции итератора

| Метод / Оператор | Что делает |
|---|---|
| `GameField::begin()` | Создаёт итератор на стартовую позицию `(0, 0)` (если клетка пуста, конструктор сразу вызывает `moveToNext()`) |
| `GameField::end()` | Возвращает итератор-границу с координатами `(0, height)` |
| `moveToNext()` | Внутренний метод: шагает по столбцам и строкам матрицы, пока не найдёт клетку `!= nullptr` или не дойдёт до конца поля |
| `operator++` | Вызывает `moveToNext()` и переводит итератор на следующего бойца |
| `operator*` | Возвращает указатель `Unit*` из текущей клетки `field->grid[currY][currX]` |
| `operator!=` | Сравнивает координаты и указатели на поле для проверки достижения `end()` |

```cpp
void GameFieldIterator::moveToNext() {
    while (currY < field->height) {
        currX++;
        if (currX >= field->width) {
            currX = 0;
            currY++;
        }
        if (currY < field->height && field->grid[currY][currX] != nullptr) {
            break;
        }
    }
}
```

### Как работает `for (Unit* unit : field)`

```mermaid
flowchart TD
    A["it = field.begin() (поиск первого юнита)"] --> B{"it != field.end() ?"}
    B -- да --> C["unit = *it (получаем Unit*)"]
    C --> D["тело цикла (например, unit->printStatus())"]
    D --> E["++it (moveToNext прыгает через nullptr)"]
    E --> B
    B -- нет --> F["конец обхода"]
```

---

## Правило пяти

Поскольку `GameField` управляет динамической памятью (указателями `Unit*`), стандартное поверхностное копирование привело бы к тому, что два поля указывали бы на одних и тех же бойцов, вызывая двойное удаление (`double free`) в деструкторе. Поэтому в `GameField` явно реализовано «Правило пяти».

| Функция | Сигнатура | Что делает |
|---|---|---|
| Деструктор | `~GameField()` | Вызывает `clear()`, удаляя каждого бойца через `delete` |
| Конструктор копирования | `GameField(const GameField& other)` | Создаёт новую сетку и глубоко клонирует каждого юнита через виртуальный `other.grid[y][x]->clone()` |
| Оператор присваивания копированием | `GameField& operator=(const GameField& other)` | Проверяет самоприсваивание (`this == &other`), очищает старых бойцов через `clear()` и клонирует новых |
| Конструктор перемещения | `GameField(GameField&& other) noexcept` | Забирает матрицу `grid` у объекта-донора через `std::move` за $O(1)$ без клонирования юнитов; обнуляет размеры и счётчик у `other` |
| Оператор присваивания перемещением | `GameField& operator=(GameField&& other) noexcept` | Проверяет самоприсваивание, очищает свои ресурсы, переносит вектор через `std::move` и обнуляет донора |

---

## Демонстрационные сценарии

В файле `main.cpp` последовательно выполняются три комплексных сценария, проверяющих все механизмы проекта.

### Сценарий 1. Создание поля, работа Фабрик и защита клеток
Создаётся поле `10x5`, через три разные фабрики спавнятся 4 бойца, а также проверяется попытка поставить пятого бойца в уже занятую клетку `(2, 2)`:

```text
>>> СЦЕНАРИЙ 1: Создание армии через Фабрики <<<
Начальная расстановка (всего бойцов: 4):
. . . . . . . . . . 
. L . . . . . . . . 
. . S S . . . . . . 
. . . . . . . . H . 
. . . . . . . . . . 
```

### Сценарий 2. Обход итератором, перемещение и удаление
Итератор `GameFieldIterator` находит ровно 4 живых бойцов из 50 клеток, выводит их статус, после чего Мечник перемещается на `(4, 4)`, а Всадник удаляется с поля:

```text
>>> СЦЕНАРИЙ 2: Итератор и механика поля <<<
Перекличка всех живых юнитов (работа GameFieldIterator):
[Longbowman] Длинный лук (X:1, Y:1) | HP: 70/70 | Armor: 5 | Attack: 35
[Swordsman] Мечник (X:2, Y:2) | HP: 120/120 | Armor: 15 | Attack: 25
[Spearman] Копейщик (X:3, Y:2) | HP: 100/100 | Armor: 10 | Attack: 30
[HorseMorningstar] Конный моргенштерн (X:8, Y:3) | HP: 160/160 | Armor: 20 | Attack: 40

Перемещаем Мечника с (2, 2) на (4, 4) и удаляем Всадника на (8, 3)...
. . . . . . . . . . 
. L . . . . . . . . 
. . . S . . . . . . 
. . . . . . . . . . 
. . . . S . . . . . 
Осталось войск: 3
```

### Сценарий 3. Правило пяти (Глубокое копирование и Перемещение)
Создаётся глубокая копия `backupField = field`, после чего оригинальное поле полностью очищается. Клоны в резервной копии остаются нетронутыми, а затем перемещаются в `movedField` через `std::move`:

```text
>>> СЦЕНАРИЙ 3: Глубокое копирование и Перемещение <<<
Очищаем оригинальное поле (clear)...
Оригинальное поле пустое? Да

Резервная копия (клоны живы в своей области памяти):
. . . . . . . . . . 
. L . . . . . . . . 
. . . S . . . . . . 
. . . . . . . . . . 
. . . . S . . . . . 

Перемещаем данные из резервной копии в новое поле (std::move)...
Новое поле после перемещения (бойцов: 3):
. . . . . . . . . . 
. L . . . . . . . . 
. . . S . . . . . . 
. . . . . . . . . . 
. . . . S . . . . . 
Старая резервная копия теперь пуста (бойцов: 0)

Все тесты успешно пройдены! Выход из программы (сработают деструкторы).
```

---

## Тестирование

| Область | Что проверено | Результат |
|---|---|---|
| Классы-атрибуты | Расчёт урона с учётом брони (`Attack::calculateDamage`), защита от отрицательного урона и падения здоровья ниже `0` (`Health::decrease`) | пройдено |
| Фабрики | Создание всех 6 типов бойцов через `InfantryFactory`, `ArcherFactory`, `CavalryFactory`, возврат `nullptr` при неизвестном типе | пройдено |
| Защита поля | Контроль границ матрицы, лимита `maxUnits`, запрет спавна и перемещения в занятую клетку с автоматическим освобождением памяти | пройдено |
| Правило пяти | Независимость глубокой копии после вызова `clear()` на оригинале, корректность `std::move`, защита от самоприсваивания | пройдено |
| Итератор | Пропуск пустых клеток `nullptr`, корректная работа в цикле `for (Unit* unit : field)`, остановка на `end()` | пройдено |

---

## Соответствие критериям оценки

| № | Критерий | Баллы | Где реализовано |
|---|---|---|---|
| 1 | Класс `GameField`: создание, ограничение размера, добавление/удаление, перемещение, очистка | 20 | `GameField.h`, `GameField.cpp` |
| 2 | Иерархия юнитов (3 типа × 2 реализации, общий интерфейс `Unit`) | 15 | `Units.h`, `Units.cpp` |
| 3 | Классы атрибутов `Health`, `Armor`, `Attack` | 10 | `Attributes.h`, `Attributes.cpp` |
| 4 | Конструкторы копирования и перемещения (Правило пяти) | 10 | `GameField::GameField(const GameField&)`, `GameField::GameField(GameField&&)` и операторы `=` |
| 5 | Паттерн «Фабричный метод» | 25 | `Factories.h`, `Factories.cpp`, `GameField::spawnFromFactory` |
| 6 | Итератор для игрового поля | 15 | `GameFieldIterator` в `GameField.h` и `GameField.cpp` |
| 7 | Программа разбита на файлы | 5 | Пары `.h` / `.cpp` по логическим модулям |
| **Итого** | | **100** | |

---

## Выводы

- Разработана расширяемая архитектура тактического игрового поля с трёхуровневой иерархией классов юнитов и композицией классов характеристик.
- Применение паттерна «Фабричный метод» изолировало логику инстанцирования конкретных бойцов от класса `GameField`, позволив добавлять новые виды войск без изменения кода поля.
- Реализация собственного итератора `GameFieldIterator` скрыла внутреннюю двумерную структуру хранения и обеспечила удобный обход только живых объектов через range-based `for`.
- Полная реализация «Правила пяти» с полиморфным методом `clone()` гарантировала отсутствие утечек памяти и безопасность при копировании и перемещении состояния игры.