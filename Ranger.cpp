#include "Ranger.h"

Ranger::Ranger(std::string name, int health, int power, int speed, int numShots): Player(name, health, power, speed), numShots(numShots)
{
    
}

Ranger::Ranger(const Ranger& other): Player(other), numShots(other.numShots)
{

}

Ranger& Ranger::operator=(const Ranger& other)
{
    if (this == &other)
        return *this;
    Player::operator=(other);
    numShots = other.numShots;
    return *this;
}

Player* Ranger::clone() const
{
    return new Ranger(*this);
}

Ranger::~Ranger()
{

}

Ranger::operator std::string() const
{
    std::stringstream ss;
    ss << "Ranger:" << Player::operator std::string() << ",numShots=" << numShots;
    return ss.str();
}

void Ranger::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < numShots * speed; i++)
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

void Ranger::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < numShots * speed; i++)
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

void Ranger::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll == 20)
            std::cout << name << " rolled a " << diceRoll << " and sped up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to speed up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Ranger::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll == 20)
        {
            std::cout << name << " rolled a " << diceRoll << " and sped up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            otherParty[i % otherParty.getNumMembers()]->changeSpeed(1);
        }
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to speed up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}