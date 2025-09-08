#include "MeleeWarrior.h"

MeleeWarrior::MeleeWarrior(std::string name, int health, int power, int speed, int armor):  Player(name, health, power, speed), armor(armor)
{

}

MeleeWarrior::MeleeWarrior(const MeleeWarrior& other): Player(other), armor(other.armor)
{

}

MeleeWarrior& MeleeWarrior::operator=(const MeleeWarrior& other)
{
    if (this == &other)
        return *this;
    Player::operator=(other);
    armor = other.armor;
    return *this;
}

Player* MeleeWarrior::clone() const
{
    return new MeleeWarrior(*this);
}

MeleeWarrior::~MeleeWarrior()
{

}

MeleeWarrior::operator std::string() const
{
    std::stringstream ss;
    ss << "MeleeWarrior:" << Player::operator std::string() << ",armor=" << armor;
    return ss.str();
}

void MeleeWarrior::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), damage = 0;
        if (diceRoll == 20)
            damage = 3 * power;
        else if (diceRoll >= 13)
            damage = 2 * power;
        else if (diceRoll >= 6)
            damage = power;
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void MeleeWarrior::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), damage = 0;
        if (diceRoll == 20)
            damage = 3 * power;
        else if (diceRoll >= 13)
            damage = 2 * power;
        else if (diceRoll >= 6)
            damage = power;
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        otherParty[i % otherParty.getNumMembers()]->changeHealth(-damage);
    }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void MeleeWarrior::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll == 20)
            std::cout << name << " rolled a " << diceRoll << " and powered up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to power up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void MeleeWarrior::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        Player* supportTarget = otherParty[i % otherParty.getNumMembers()];
        if (diceRoll == 20)
        {
            std::cout << name << " rolled a " << diceRoll << " and powered up " << supportTarget->getName() << std::endl;
            supportTarget->changePower(1);
        }
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to power up " << supportTarget->getName() << std::endl;
    }
}

void MeleeWarrior::changeHealth(int change)
{
    if (change > 0)
        health += change;
    else if (-change > armor)
        health += change + armor;
}