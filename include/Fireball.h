#ifndef FIREBALL_H
#define FIREBALL_H

#include "Skill.h"

class Fireball : public Skill
{
  public:
    Fireball();
    void execute(Character& user, Character& target) override;
    Skill* clone() const override;
};

#endif
