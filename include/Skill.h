#ifndef SKILL_H
#define SKILL_H

#include <string>
#include <iostream>

class Character;

class Skill
{
  public:
    Skill(const std::string& name, const std::string& description);
    virtual ~Skill() = default;

    Skill(const Skill& other) = delete;
    Skill& operator=(const Skill& other) = delete;

    const std::string& getName() const;
    const std::string& getDescription() const;

    virtual void execute(Character& user, Character& target) = 0;
    virtual Skill* clone() const = 0;

  protected:
    std::string name_;
    std::string description_;
};

#endif
