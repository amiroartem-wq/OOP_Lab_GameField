#include "LabChecks.h"
#include "Base.h"
#include "Factories.h"
#include "GameField.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
    void check(bool passed, const char* condition, int line) {
        if (!passed) {
            throw std::runtime_error("LabChecks.cpp:" + std::to_string(line) + " " + condition);
        }
    }
    // Keep checks active in Release builds as well.
#define CHECK(condition) check((condition), #condition, __LINE__)

    struct EventCounter final : IObserver {
        int created = 0;
        int damaged = 0;
        int destroyed = 0;
        int removed = 0;
        int detached = 0;
        int totalDamage = 0;
        UnitId lastId = 0;
        void onUnitEvent(const UnitEvent& event) noexcept override {
            lastId = event.unitId;
            switch (event.type) {
                case UnitEventType::Created: ++created; break;
                case UnitEventType::Damaged: ++damaged; totalDamage += event.damage; break;
                case UnitEventType::Destroyed: ++destroyed; break;
                case UnitEventType::Detached: ++detached; break;
                case UnitEventType::Removed: ++removed; break;
            }
        }
    };

    void attributesAndFactories() {
        Health hp(10);
        hp.decrease(-5);
        CHECK(hp.getCurrent() == 10);
        hp.decrease(30);
        CHECK(hp.getCurrent() == 0);
        hp.increase(std::numeric_limits<int>::max());
        CHECK(hp.getCurrent() == 10);
        CHECK(Health(-1).getMax() == 0 && Armor(-1).getValue() == 0);
        CHECK(Attack(-9).calculateDamage(3) == 0 && Attack(20).calculateDamage(7) == 13);

        InfantryFactory barracks;
        ArcherFactory range;
        CavalryFactory stable;
        UnitFactory* factories[] = {&barracks, &range, &stable};
        const char* names[][2] = {{"Swordsman", "Spearman"}, {"Longbowman", "Crossbowman"},
                                  {"HorseLancer", "HorseMorningstar"}};
        GameField field(3, 2, 6);
        for (int x = 0; x < 3; ++x) {
            for (int y = 0; y < 2; ++y) {
                field.spawnFromFactory(factories[x], y + 1, x, y);
                CHECK(field.getUnit(x, y) && field.getUnit(x, y)->getType() == names[x][y]);
            }
            CHECK(factories[x]->createUnit(3, 0, 0) == nullptr);
        }
        CHECK(field.getSize() == 6);
        CHECK(GameField(0, 5, 6).isEmpty());
    }

    void baseAndEvents() {
        InfantryFactory barracks;
        GameField field(4, 2, 2);
        auto* base = field.placeBase(0, 0, 200, 10, 2, 30);
        CHECK(base && !field.placeBase(3, 1, 100, 2, 1, 99));
        CHECK(!base->createUnit(barracks, 1, 0, 0));
        CHECK(!base->createUnit(barracks, 3, 1, 0));
        CHECK(!base->createUnit(barracks, 1, -1, 0));
        CHECK(!field.placeObject(0, 0, std::make_unique<Altar>()));
        Unit* first = base->createUnit(barracks, 1, 1, 0);
        CHECK(first && !base->createUnit(barracks, 1, 1, 0));
        CHECK(base->getUnitCount() == 1 && base->getResources() == 20);
        CHECK(base->createUnit(barracks, 2, 2, 0));
        CHECK(!base->createUnit(barracks, 1, 3, 0));
        auto counter = std::make_shared<EventCounter>();
        first->subscribe(counter);
        first->subscribe(counter);
        first->takeDamage(25);
        CHECK(counter->damaged == 1 && counter->totalDamage == 10);
        first->unsubscribe(*counter);
        CHECK(counter->detached == 1);
        first->takeDamage(25);
        CHECK(counter->damaged == 1);
        first->subscribe(counter);
        first->subscribe(std::make_shared<EventCounter>());
        const auto id = first->getId();
        first->takeDamage(999);
        first->takeDamage(999);
        first->heal(500);
        CHECK(!first->isAlive() && !field.getUnit(1, 0));
        CHECK(counter->destroyed == 1 && counter->lastId == id && counter->totalDamage == 110);
        CHECK(base->getUnitCount() == 1 && field.getSize() == 1 && !base->removeUnit(id));
        auto* replacement = base->createUnit(barracks, 1, 1, 0);
        CHECK(replacement && replacement->getId() != id);
        CHECK(base->removeUnit(replacement->getId()));
        CHECK(!base->createUnit(barracks, 1, 1, 0) && base->getResources() == 0);
        base->takeDamage(20);
        CHECK(base->getHealth().getCurrent() == 190);
        field.clear();
        CHECK(base->getUnitCount() == 0 && field.isEmpty());

        auto unit = std::make_unique<Spearman>(2, 1);
        unit->subscribe(counter);
        CHECK(field.addUnit(unit.get()));
        unit.release();
        CHECK(counter->created == 1);
        CHECK(field.removeUnit(2, 1) && counter->removed == 1);
        CHECK(counter->destroyed == 1);

        GameField detachment(3, 1, 2);
        auto* owner = detachment.placeBase(0, 0, 100, 5, 1, 20);
        Unit* independent = owner->createUnit(barracks, 1, 1, 0);
        CHECK(independent && owner->getUnitCount() == 1);
        independent->unsubscribe(*owner);
        CHECK(owner->getUnitCount() == 0 && detachment.getSize() == 1);
        CHECK(owner->createUnit(barracks, 2, 2, 0));
        independent->takeDamage(999);
        CHECK(owner->getUnitCount() == 1 && detachment.getSize() == 1);
    }

    void terrainAndCombat() {
        GameField field(5, 2, 4);
        ArcherFactory range;
        CavalryFactory stable;
        InfantryFactory barracks;
        field.spawnFromFactory(&range, 1, 0, 0);
        field.spawnFromFactory(&stable, 1, 1, 1);
        field.spawnFromFactory(&barracks, 1, 2, 0);
        Unit* bow = field.getUnit(0, 0);
        Unit* horse = field.getUnit(1, 1);
        const TerrainMap& map = field.getTerrainMap();
        CHECK(bow && horse && map.getTerrainAt(0, 0)->speedMultiplier(*bow) == 1.0);
        CHECK(!map.getTerrainAt(5, 0) && !map.getNeutralObjectAt(-1, 0));
        CHECK(field.setTerrain(1, 0, TerrainKind::Forest));
        CHECK(field.setTerrain(4, 1, TerrainKind::Swamp));
        CHECK(!field.moveUnit(1, 1, 1, 0) && !field.moveUnit(1, 1, -1, 0));
        CHECK(horse->getX() == 1 && horse->getY() == 1 && horse->getMovementDelay() == 0);
        CHECK(!field.setTerrain(1, 1, TerrainKind::Forest));
        CHECK(field.moveUnit(0, 0, 1, 0) && bow->getMovementDelay() == 1);
        const Terrain& forest = *map.getTerrainAt(1, 0);
        CHECK(forest.speedMultiplier(*bow) == 0.75 && forest.defenseBonus(*bow) == 8);
        CHECK(forest.defenseBonus(*bow) == 8 && bow->getArmor().getValue() == 5);
        CHECK(!field.attackUnit(1, 0, 1, 0) && !field.attackUnit(2, 0, 1, 1));
        CHECK(field.attackUnit(2, 0, 1, 0));
        CHECK(bow->getHealth().getCurrent() == 58); // 70 - (25 - 5 - 8)
        bow->takeDamage(15);
        CHECK(bow->getHealth().getCurrent() == 56); // Direct damage uses the same cell.
        CHECK(!field.moveUnit(1, 0, 0, 0));
        field.advanceTurn();
        CHECK(field.moveUnit(1, 0, 0, 0) && bow->getEffectiveArmor() == 5);
        CHECK(field.moveUnit(1, 1, 4, 1));
        for (int remaining = 3; remaining > 0; --remaining) {
            CHECK(horse->getMovementDelay() == remaining && !field.moveUnit(4, 1, 3, 1));
            field.advanceTurn();
        }
        CHECK(field.moveUnit(4, 1, 3, 1));
    }

    void neutralObjects() {
        Swordsman sword(0, 0);
        Longbowman bow(0, 0);
        HorseLancer horse(0, 0);
        TreasureChest chest;
        Trap trap;
        EnergySource spring;
        Altar altar;
        CHECK(chest.collect(sword) && !chest.collect(bow) && sword.getResources() == 25);
        CHECK(trap.trigger(sword) && !trap.trigger(sword));
        CHECK(sword.getHealth().getCurrent() == 35);
        CHECK(spring.heal(sword) && sword.getHealth().getCurrent() == 75);
        CHECK(spring.heal(sword) && spring.heal(sword) && !spring.heal(sword));
        CHECK(sword.getHealth().getCurrent() == 120);
        CHECK(altar.empower(sword) && altar.empower(bow) && altar.empower(horse));
        CHECK(sword.getEffectiveArmor() == 25 && bow.getEffectiveAttack() == 50);
        CHECK(horse.getEffectiveArmor() == 25 && sword.getEffectiveAttack() == 25);
        CHECK(altar.empower(bow) && bow.getEffectiveAttack() == 50);
        bow.advanceTurn();
        CHECK(bow.getBuffTurns() == 1 && bow.getEffectiveAttack() == 50);
        bow.advanceTurn();
        CHECK(bow.getBuffTurns() == 0 && bow.getEffectiveAttack() == 35);

        GameField field(2, 1, 1);
        ArcherFactory range;
        auto* base = field.placeBase(0, 0, 100, 5, 1, 20);
        CHECK(field.placeObject(1, 0, std::make_unique<Trap>()));
        CHECK(!field.placeObject(1, 0, std::make_unique<Altar>()));
        CHECK(base->createUnit(range, 1, 1, 0));
        CHECK(field.interactAt(1, 0) && field.isEmpty() && base->getUnitCount() == 0);
        CHECK(base->createUnit(range, 1, 1, 0) && !field.interactAt(1, 0));
        CHECK(field.getUnit(1, 0)->getHealth().getCurrent() == 70);
    }

    void copiesAndIteration() {
        ArcherFactory range;
        GameField field(3, 2, 1);
        Base* base = field.placeBase(0, 0, 150, 2, 2, 50);
        Unit* bow = base->createUnit(range, 1, 1, 0);
        CHECK(bow && !base->createUnit(range, 2, 2, 0)); // field limit reached first
        CHECK(base->getUnitCount() == 1 && base->getResources() == 40);
        auto external = std::make_shared<EventCounter>();
        bow->subscribe(external);
        CHECK(field.placeObject(1, 0, std::make_unique<TreasureChest>()));
        CHECK(field.setTerrain(2, 0, TerrainKind::Forest));
        GameField copy(field);
        Unit* clone = copy.getUnit(1, 0);
        CHECK(clone && clone != bow && clone->getId() != bow->getId());
        CHECK(copy.getBase()->getUnitCount() == 1);
        CHECK(copy.interactAt(1, 0) && bow->getResources() == 0 && field.interactAt(1, 0));
        CHECK(copy.moveUnit(1, 0, 2, 0) && bow->getX() == 1);
        clone->takeDamage(15);
        CHECK(external->damaged == 0 && bow->getHealth().getCurrent() == 70);
        CHECK(copy.getBase()->removeUnit(clone->getId()) && base->getUnitCount() == 1);
        GameField assigned(0, 0, 0);
        assigned = field;
        CHECK(assigned.getSize() == 1 && !assigned.interactAt(1, 0));
        field.clear();
        CHECK(base->getUnitCount() == 0 && assigned.getSize() == 1);
        GameField moved(std::move(assigned));
        CHECK(assigned.isEmpty() && !assigned.getTerrainMap().getTerrainAt(0, 0));
        copy = std::move(moved);
        CHECK(moved.isEmpty() && copy.getBase()->getUnitCount() == 1);
        int visited = 0;
        for (const Unit* unit : copy) {
            ++visited;
            CHECK(copy.getBase()->removeUnit(unit->getId()));
        }
        CHECK(visited == 1 && copy.isEmpty());
        CHECK(copy.getBase()->createUnit(range, 2, 2, 0));
    }
}

void runChecks() {
    struct Test { const char* name; void (*run)(); };
    const Test tests[] = {
        {"Атрибуты и шесть продуктов прежних фабрик", attributesAndFactories},
        {"База, лимиты и жизненный цикл подписки", baseAndEvents},
        {"Ландшафт, перемещение и бой", terrainAndCombat},
        {"Нейтральные объекты и выбор стратегии", neutralObjects},
        {"Копирование, перемещение и итератор", copiesAndIteration}
    };
    for (const auto& test : tests) {
        test.run();
        std::cout << "[OK] " << test.name << '\n';
    }
}
