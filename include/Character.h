#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <iostream>
#include "Skill.h"

class Character
{
  public:
    Character(const std::string& name, int max_hp, int attack, int defense, Skill* skill_1, Skill* skill_2);
    Character(const Character& other);
    ~Character();

    Character& operator=(const Character& other) = delete;

    const std::string& getName() const;
    int getHp() const;
    int getMaxHp() const;
    int getAttack() const;
    int getDefense() const;
    int getWins() const;
    int getLosses() const;
    Skill* getSkill1() const;
    Skill* getSkill2() const;

    void takeDamage(int amount);
    void heal(int amount);
    bool isAlive() const;
    void addWin();
    void addLoss();
    void resetHp();

    void printStatus() const;

  private:
    std::string name_;
    int max_hp_;
    int hp_;
    int attack_;
    int defense_;
    Skill* skill_1_;
    Skill* skill_2_;
    int wins_;
    int losses_;
};

#endif
