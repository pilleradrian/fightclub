#ifndef SLASH_H
#define SLASH_H

#include "Skill.h"

class Slash : public Skill
{
  public:
    Slash();
    void execute(Character& user, Character& target) override;
    Skill* clone() const override;
};

#endif
