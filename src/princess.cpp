#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"
#include "../include/npc.h"
#include <memory>

Princess::Princess(const std::string& name, int x, int y) : NPC(PrincessType, name, x, y) {}
Princess::Princess(std::istream &is) : NPC(PrincessType, is) {}

void Princess::print()
{
    my_print() << *this;
}

bool Princess::accept(std::shared_ptr<NPC> attacker)
{
    FightVisitor visitor(attacker);
    return visitor.visit(std::static_pointer_cast<Princess>(shared_from_this()));
}

bool Princess::fight(std::shared_ptr<Princess> other) 
{
    fight_notify(other, false);
    return false;
}

bool Princess::fight(std::shared_ptr<Knight> other) 
{
    fight_notify(other, false);
    return false;
}

bool Princess::fight(std::shared_ptr<Dragon> other) 
{
    fight_notify(other, false);
    return false;
}

void Princess::save(std::ostream &os) 
{
    os << "princess ";
    NPC::save(os);
}

std::ostream &operator<<(std::ostream &os, Princess &princess)
{
    os << "princess: " << *static_cast<NPC *>(&princess) << std::endl;
    return os;
}