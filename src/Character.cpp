#include "Character.h"

Character::Character(const std::string& name, int max_hp, int attack, int defense,
                     Skill* skill_1, Skill* skill_2)
    : name_(name), max_hp_(max_hp), hp_(max_hp), attack_(attack), defense_(defense),
      skill_1_(skill_1), skill_2_(skill_2), wins_(0), losses_(0)
{
}

Character::Character(const Character& other)
    : name_(other.name_), max_hp_(other.max_hp_), hp_(other.max_hp_),
      attack_(other.attack_), defense_(other.defense_),
      skill_1_(other.skill_1_->clone()), skill_2_(other.skill_2_->clone()),
      wins_(0), losses_(0)
{
}

Character::~Character()
{
    delete skill_1_;
    delete skill_2_;
}

const std::string& Character::getName() const
{
    return name_;
}
int Character::getHp() const
{
    return hp_;
}
int Character::getMaxHp() const
{
    return max_hp_;
}
int Character::getAttack() const
{
    return attack_;
}
int Character::getDefense() const
{
    return defense_;
}
int Character::getWins() const
{
    return wins_;
}
int Character::getLosses() const
{
    return losses_;
}
Skill* Character::getSkill1() const
{
    return skill_1_;
}
Skill* Character::getSkill2() const
{
    return skill_2_;
}

void Character::takeDamage(int amount)
{
    hp_ -= amount;
    if (hp_ < 0)
        hp_ = 0;
}

void Character::heal(int amount)
{
    hp_ += amount;
    if (hp_ > max_hp_)
        hp_ = max_hp_;
}

bool Character::isAlive() const
{
    return hp_ > 0;
}

void Character::addWin()
{
    wins_++;
}
void Character::addLoss()
{
    losses_++;
}

void Character::resetHp()
{
    hp_ = max_hp_;
}

void Character::printStatus() const
{
    std::cout << name_ << " [HP: " << hp_ << "/" << max_hp_
              << " | ATK: " << attack_ << " | DEF: " << defense_ << "]" << std::endl;
}
