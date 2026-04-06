#include "Skill.h"

Skill::Skill(const std::string& name, const std::string& description)
  : name_(name), description_(description)
{
}

const std::string& Skill::getName() const
{
  return name_;
}

const std::string& Skill::getDescription() const
{
  return description_;
}
