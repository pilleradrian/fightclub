#include "DrainLife.h"
#include "Character.h"

DrainLife::DrainLife()
  : Skill("Drain Life", "Deals 15 damage and heals for half the damage dealt.")
{
}

void DrainLife::execute(Character& user, Character& target)
{
  int raw_damage = 15 + user.getAttack() / 3;
  int damage = raw_damage - target.getDefense() / 4;
  if (damage < 1)
    damage = 1;
  int healed = damage / 2;
  if (healed < 1)
    healed = 1;
  std::cout << user.getName() << " drains " << target.getName()
            << " for " << damage << " damage and heals " << healed << " HP!" << std::endl;
  target.takeDamage(damage);
  user.heal(healed);
}

Skill* DrainLife::clone() const
{
  return new DrainLife();
}
