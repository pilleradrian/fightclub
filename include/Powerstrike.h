#ifndef POWERSTRIKE_H
#define POWERSTRIKE_H

#include "Skill.h"

class PowerStrike : public Skill
{
  public:
    PowerStrike();
    void execute(Character& user, Character& target) override;
    Skill* clone() const override;
};

#endif
