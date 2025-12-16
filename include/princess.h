#pragma once
#include "npc.h"

struct Princess : public NPC
{
    Princess(const std::string& name, int x, int y);
    Princess(std::istream &is);

    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Princess> other) override;
    bool fight(std::shared_ptr<Knight> other) override;
    bool fight(std::shared_ptr<Dragon> other) override;
    friend std::ostream &operator<<(std::ostream &os, Princess &princess);

    static constexpr NPCParams PARAMS{1, 1}; // move 1, kill 1

    const NPCParams& params() const override { return PARAMS; }
};