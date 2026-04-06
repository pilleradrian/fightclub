#include "PowerStrike.h"
#include "Character.h"
#include <cstdlib>

PowerStrike::PowerStrike()
  : Skill("Power Strike", "A heavy blow dealing 15-40 random damage.")
{
}

void PowerStrike::execute(Character& user, Character& target)
{
  int base = 15 + (rand() % 26);
  int damage = base + user.getAttack() / 2 - target.getDefense() / 3;
  if (damage < 1)
    damage = 1;
  std::cout << user.getName() << " lands a Power Strike on " << target.getName()
            << " for " << damage << " damage!" << std::endl;
  target.takeDamage(damage);
}

Skill* PowerStrike::clone() const
{
  return new PowerStrike();
}
