#pragma once
#include "Units.h"

class UnitFactory {
public:
    virtual ~UnitFactory() = default;
    virtual Unit* createUnit(int type, int x, int y) = 0;
};

class InfantryFactory : public UnitFactory {
public:
    Unit* createUnit(int type, int x, int y) override;
};

class ArcherFactory : public UnitFactory {
public:
    Unit* createUnit(int type, int x, int y) override;
};

class CavalryFactory : public UnitFactory {
public:
    Unit* createUnit(int type, int x, int y) override;
};