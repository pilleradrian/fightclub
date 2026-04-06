#ifndef DRAINLIFE_H
#define DRAINLIFE_H

#include "Skill.h"

class DrainLife : public Skill
{
  public:
    DrainLife();
    void execute(Character& user, Character& target) override;
    Skill* clone() const override;
};

#endif
