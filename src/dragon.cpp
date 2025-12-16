#include "../include/dragon.h"
#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/npc.h"

Dragon::Dragon(const std::string& name, int x, int y) : NPC(DragonType, name, x, y) {}
Dragon::Dragon(std::istream &is) : NPC(DragonType, is) {}
void Dragon::print()
{
    my_print() << *this;
}

bool Dragon::accept(std::shared_ptr<NPC> attacker) {
    FightVisitor visitor(attacker);
    return visitor.visit(std::static_pointer_cast<Dragon>(shared_from_this()));
}

void Dragon::save(std::ostream &os)
{
    os << "dragon ";
    NPC::save(os);
}

bool Dragon::fight(std::shared_ptr<Princess> other)
{
    fight_notify(other, true);
    return true;
}

bool Dragon::fight(std::shared_ptr<Knight> other)
{
    fight_notify(other, true);
    return true;
}

bool Dragon::fight(std::shared_ptr<Dragon> other)
{
    fight_notify(other, false);
    return false;
}

std::ostream &operator<<(std::ostream &os, Dragon &dragon)
{
    os << "dragon: " << *static_cast<NPC *>(&dragon) << std::endl;
    return os;
}