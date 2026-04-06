#include "Slash.h"
#include "Character.h"

Slash::Slash()
  : Skill("Slash", "A swift sword strike dealing 18 damage.")
{
}

void Slash::execute(Character& user, Character& target)
{
  int raw_damage = 18 + user.getAttack();
  int damage = raw_damage - target.getDefense() / 2;
  if (damage < 1)
    damage = 1;
  std::cout << user.getName() << " slashes " << target.getName()
            << " for " << damage << " damage!" << std::endl;
  target.takeDamage(damage);
}

Skill* Slash::clone() const
{
  return new Slash();
}
