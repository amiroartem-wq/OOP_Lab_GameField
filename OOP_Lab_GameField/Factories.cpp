#include "Factories.h"

Unit* InfantryFactory::createUnit(int type, int x, int y) {
    if (type == 1) return new Swordsman(x, y);
    if (type == 2) return new Spearman(x, y);
    return nullptr;
}

Unit* ArcherFactory::createUnit(int type, int x, int y) {
    if (type == 1) return new Longbowman(x, y);
    if (type == 2) return new Crossbowman(x, y);
    return nullptr;
}

Unit* CavalryFactory::createUnit(int type, int x, int y) {
    if (type == 1) return new HorseLancer(x, y);
    if (type == 2) return new HorseMorningstar(x, y);
    return nullptr;
}