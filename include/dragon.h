#pragma once
#include "npc.h"

struct Dragon : public NPC
{
    Dragon(const std::string& name, int x, int y);
    Dragon(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Princess> other) override;
    bool fight(std::shared_ptr<Knight> other) override;
    bool fight(std::shared_ptr<Dragon> other) override;
    friend std::ostream &operator<<(std::ostream &os, Dragon &dragon);

    static constexpr NPCParams PARAMS{50, 30}; // move 50, kill 30

    const NPCParams& params() const override { return PARAMS; }
};