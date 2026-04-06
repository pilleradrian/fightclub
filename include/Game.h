#ifndef GAME_H
#define GAME_H

#include "Character.h"
#include <vector>

class Game
{
  public:
    Game();
    ~Game();

    Game(const Game& other) = delete;
    Game& operator=(const Game& other) = delete;

    void run();

  private:
    std::vector<Character*> characters_;

    void printSkillList() const;
    Skill* chooseSkill(int skill_number) const;
    int readInt(const std::string& prompt, int min, int max) const;
    std::string readString(const std::string& prompt) const;

    Character* selectOrCreateCharacter(int player_number);
    Character* selectExistingCharacter(int player_number);
    Character* createCharacter();
    void fight(Character* player_1, Character* player_2);
    void executeTurn(Character* attacker, Character* defender);
    void printStatistics() const;
};

#endif
