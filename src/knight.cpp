#include "../include/knight.h"
#include "../include/dragon.h"
#include "../include/princess.h"
#include "../include/npc.h"
#include <memory>

Knight::Knight(const std::string& name, int x, int y) : NPC(KnightType, name, x, y) {}
Knight::Knight(std::istream &is) : NPC(KnightType, is) {}

void Knight::print()
{
    my_print() << *this;
}

bool Knight::accept(std::shared_ptr<NPC> attacker)
{
    FightVisitor visitor(attacker);
    return visitor.visit(std::static_pointer_cast<Knight>(shared_from_this()));
}

void Knight::save(std::ostream &os)
{
    os << "knight ";
    NPC::save(os);
}

bool Knight::fight(std::shared_ptr<Princess> other)
{
    fight_notify(other, true);
    return true;
}

bool Knight::fight(std::shared_ptr<Knight> other)
{
    fight_notify(other, false);
    return false;
}

bool Knight::fight(std::shared_ptr<Dragon> other)
{
    fight_notify(other, true);
    return true;
}

std::ostream &operator<<(std::ostream &os, Knight &knight)
{
    os << "knight: " << *static_cast<NPC *>(&knight) << std::endl;
    return os;
}