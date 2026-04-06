#include "Fireball.h"
#include "Character.h"

Fireball::Fireball()
  : Skill("Fireball", "Deals 25 fire damage to the target.")
{
}

void Fireball::execute(Character& user, Character& target)
{
  int raw_damage = 25 + user.getAttack() / 2;
  int damage = raw_damage - target.getDefense() / 3;
  if (damage < 1)
    damage = 1;
  std::cout << user.getName() << " hurls a Fireball at " << target.getName()
            << " for " << damage << " damage!" << std::endl;
  target.takeDamage(damage);
}

Skill* Fireball::clone() const
{
  return new Fireball();
}
