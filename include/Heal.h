#ifndef HEAL_H
#define HEAL_H

#include "Skill.h"

class Heal : public Skill
{
  public:
    Heal();
    void execute(Character& user, Character& target) override;
    Skill* clone() const override;
};

#endif
