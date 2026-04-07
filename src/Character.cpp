#include "Game.h"
#include <iostream>
#include <limits>
#include <cstdlib>
#include <ctime>

Game::Game()
    : characters_(nullptr), character_count_(0), character_capacity_(0)
{
    srand(time(nullptr));

    // pre-made characters
    addCharacter(new Character("Aldric the Brave", 120, 20, 10,
                               new Slash(), new Heal()));
    addCharacter(new Character("Morgana the Dark", 100, 25, 8,
                               new Fireball(), new DrainLife()));
}

Game::~Game()
{
    for (int i = 0; i < character_count_; i++)
    {
        delete characters_[i];
    }
    delete[] characters_;
}

void Game::resizeIfNeeded()
{
    if (character_count_ < character_capacity_)
        return;

    int new_capacity = (character_capacity_ == 0) ? 4 : character_capacity_ * 2;
    Character** new_array = new Character*[new_capacity];

    for (int i = 0; i < character_count_; i++)
    {
        new_array[i] = characters_[i];
    }

    delete[] characters_;
    characters_ = new_array;
    character_capacity_ = new_capacity;
}

void Game::addCharacter(Character* character)
{
    resizeIfNeeded();
    characters_[character_count_] = character;
    character_count_++;
}

int Game::readInt(const std::string& prompt, int min, int max) const
{
    int value;
    while (true)
    {
        std::cout << prompt;
        std::cin >> value;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number." << std::endl;
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (value < min || value > max)
        {
            std::cout << "Please enter a number between " << min << " and " << max << "." << std::endl;
            continue;
        }
        return value;
    }
}

std::string Game::readString(const std::string& prompt) const
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);

        if (input.empty())
        {
            std::cout << "Input cannot be empty. Try again." << std::endl;
            continue;
        }
        return input;
    }
}

void Game::printSkillList() const
{
    std::cout << "1) Fireball - Deals 25 fire damage." << std::endl;
    std::cout << "2) Slash - Swift strike dealing 18 damage (scales with ATK)." << std::endl;
    std::cout << "3) Heal - Restores 30 HP to yourself." << std::endl;
    std::cout << "4) Power Strike - Heavy blow dealing 15-40 random damage." << std::endl;
    std::cout << "5) Drain Life - Deals 15 damage and heals for half." << std::endl;
}

Skill* Game::chooseSkill(int skill_number) const
{
    switch (skill_number)
    {
    case 1:
        return new Fireball();
    case 2:
        return new Slash();
    case 3:
        return new Heal();
    case 4:
        return new PowerStrike();
    case 5:
        return new DrainLife();
    default:
        return nullptr;
    }
}

Character* Game::createCharacter()
{
    std::string name = readString("Enter character name: ");

    int hp = readInt("Enter max HP (50 - 200): ", 50, 200);
    int attack = readInt("Enter attack (5 - 30): ", 5, 30);
    int defense = readInt("Enter defense (0 - 20): ", 0, 20);

    std::cout << "\nChoose 2 skills:" << std::endl;
    printSkillList();

    int skill_1_choice = readInt("Skill 1: ", 1, 5);
    int skill_2_choice = readInt("Skill 2: ", 1, 5);

    while (skill_2_choice == skill_1_choice)
    {
        std::cout << "You must choose two different skills." << std::endl;
        skill_2_choice = readInt("Skill 2: ", 1, 5);
    }

    Character* new_character = new Character(name, hp, attack, defense,
            chooseSkill(skill_1_choice),
            chooseSkill(skill_2_choice));
    addCharacter(new_character);
    std::cout << name << " has been created!\n" << std::endl;
    return new_character;
}

Character* Game::selectExistingCharacter(int player_number)
{
    std::cout << "\nAvailable characters:" << std::endl;
    for (int i = 0; i < character_count_; i++)
    {
        std::cout << "  " << (i + 1) << ") ";
        characters_[i]->printStatus();
    }

    int choice = readInt("Player " + std::to_string(player_number) + ", choose a character: ",
                         1, character_count_);
    return characters_[choice - 1];
}

Character* Game::selectOrCreateCharacter(int player_number)
{
    std::cout << "\n--- Player " << player_number << " ---" << std::endl;
    std::cout << "1) Select existing character" << std::endl;
    std::cout << "2) Create new character" << std::endl;

    int choice = readInt("Your choice: ", 1, 2);

    if (choice == 1)
    {
        return selectExistingCharacter(player_number);
    }
    else
    {
        return createCharacter();
    }
}

void Game::executeTurn(Character* attacker, Character* defender)
{
    std::cout << "\n" << attacker->getName() << "'s turn!" << std::endl;
    attacker->printStatus();
    defender->printStatus();

    std::cout << "1) " << attacker->getSkill1()->getName() << " - "
              << attacker->getSkill1()->getDescription() << std::endl;
    std::cout << "2) " << attacker->getSkill2()->getName() << " - "
              << attacker->getSkill2()->getDescription() << std::endl;

    int choice = readInt("Choose a skill: ", 1, 2);

    if (choice == 1)
    {
        attacker->getSkill1()->execute(*attacker, *defender);
    }
    else
    {
        attacker->getSkill2()->execute(*attacker, *defender);
    }
}

void Game::fight(Character* player_1, Character* player_2)
{
    player_1->resetHp();
    player_2->resetHp();

    std::cout << "\n========================================" << std::endl;
    std::cout << "  FIGHT: " << player_1->getName() << " vs " << player_2->getName() << std::endl;
    std::cout << "========================================" << std::endl;

    int round = 1;
    while (player_1->isAlive() && player_2->isAlive())
    {
        std::cout << "\n--- Round " << round << " ---" << std::endl;

        executeTurn(player_1, player_2);
        if (!player_2->isAlive())
        {
            break;
        }

        executeTurn(player_2, player_1);

        round++;
    }

    std::cout << "\n========================================" << std::endl;
    if (!player_2->isAlive())
    {
        std::cout << player_1->getName() << " wins!" << std::endl;
        player_1->addWin();
        player_2->addLoss();
    }
    else
    {
        std::cout << player_2->getName() << " wins!" << std::endl;
        player_2->addWin();
        player_1->addLoss();
    }
    std::cout << "========================================\n" << std::endl;
}

void Game::printStatistics() const
{
    std::cout << "\n====== Statistics ======" << std::endl;
    for (int i = 0; i < character_count_; i++)
    {
        std::cout << characters_[i]->getName()
                  << " - Wins: " << characters_[i]->getWins()
                  << " | Losses: " << characters_[i]->getLosses() << std::endl;
    }
    std::cout << "========================\n" << std::endl;
}

void Game::run()
{
    std::cout << "=== Welcome to Fight Club ===" << std::endl;

    bool running = true;
    while (running)
    {
        std::cout << "\nMain Menu:" << std::endl;
        std::cout << "1) Start a fight" << std::endl;
        std::cout << "2) Show statistics" << std::endl;
        std::cout << "3) Quit" << std::endl;

        int choice = readInt("Your choice: ", 1, 3);

        switch (choice)
        {
        case 1:
        {
            Character* p1 = selectOrCreateCharacter(1);
            Character* p2 = selectOrCreateCharacter(2);

            while (p1 == p2)
            {
                std::cout << "Both players chose the same character. Player 2, choose again." << std::endl;
                p2 = selectOrCreateCharacter(2);
            }

            fight(p1, p2);
            break;
        }
        case 2:
            printStatistics();
            break;
        case 3:
            running = false;
            break;
        }
    }

}
