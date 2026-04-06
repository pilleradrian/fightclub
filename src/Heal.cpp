#include "Heal.h"
#include "Character.h"

Heal::Heal()
  : Skill("Heal", "Restores 30 HP to yourself.")
{
}

void Heal::execute(Character& user, [[maybe_unused]] Character& target)
{
  int heal_amount = 30;
  std::cout << user.getName() << " heals for " << heal_amount << " HP!" << std::endl;
  user.heal(heal_amount);
}

Skill* Heal::clone() const
{
  return new Heal();
}
