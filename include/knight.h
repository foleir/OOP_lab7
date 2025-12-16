#pragma once
#include "npc.h"

struct Knight : public NPC
{
    Knight(const std::string& name, int x, int y); 
    Knight(std::istream &is);
    
    void print() override;
    void save(std::ostream &os) override;

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Princess> other) override;
    bool fight(std::shared_ptr<Knight> other) override;
    bool fight(std::shared_ptr<Dragon> other) override;
    friend std::ostream &operator<<(std::ostream &os, Knight &knight);

    static constexpr NPCParams PARAMS{30, 10}; // move 30, kill 10

    const NPCParams& params() const override { return PARAMS; }
};