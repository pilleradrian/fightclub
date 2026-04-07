#ifndef GAME_H
#define GAME_H

#include "Character.h"

class Game
{
  private:
    Character** characters_;
    int character_count_;
    int character_capacity_;

    void resizeIfNeeded();
    void addCharacter(Character* character);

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

  public:
    Game();
    ~Game();

    Game(const Game& other) = delete;
    Game& operator=(const Game& other) = delete;

    void run();
};

#endif
