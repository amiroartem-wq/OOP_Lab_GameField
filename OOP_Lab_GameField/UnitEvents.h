#pragma once
#include <chrono>
#include <cstdint>
#include <memory>

using UnitId = std::uint64_t;

enum class UnitEventType { Created, Damaged, Destroyed, Removed, Detached };

struct UnitEvent {
    UnitEventType type;
    UnitId unitId;
    int damage;
    std::chrono::system_clock::time_point timestamp;
};

class IObserver {
public:
    virtual ~IObserver() = default;
    virtual void onUnitEvent(const UnitEvent& event) noexcept = 0;
};

class IObservable {
public:
    virtual ~IObservable() = default;
    virtual void subscribe(const std::shared_ptr<IObserver>& observer) = 0;
    virtual void unsubscribe(const IObserver& observer) noexcept = 0;

protected:
    virtual void notify(UnitEventType type, int damage = 0) noexcept = 0;
};
