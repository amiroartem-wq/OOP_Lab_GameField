#pragma once
#include <memory>
#include <string>
#include <vector>

class Command;
using Words = std::vector<std::string>;

class Handler {
public:
    virtual ~Handler() = default;
    void setNext(Handler& handler) { next = &handler; }
    std::unique_ptr<Command> handle(const Words& words, std::string& error) const;

protected:
    virtual std::unique_ptr<Command> parse(const Words& words, std::string& error) const = 0;

private:
    const Handler* next = nullptr;
};

class UnitHandler final : public Handler {
    std::unique_ptr<Command> parse(const Words& words, std::string& error) const override;
};

class BaseHandler final : public Handler {
    std::unique_ptr<Command> parse(const Words& words, std::string& error) const override;
};

class InfoHandler final : public Handler {
    std::unique_ptr<Command> parse(const Words& words, std::string& error) const override;
};
