#include "Rogue.h"

Rogue::Rogue(std::string name, int health, int power, int speed, int armor, int stealthTimer): MeleeWarrior(name, health, power, speed, armor), stealthTimer(stealthTimer)
{

}

Rogue::Rogue(const Rogue& other): MeleeWarrior(other), stealthTimer(other.stealthTimer)
{

}

Rogue& Rogue::operator=(const Rogue& other)
{
    if (this == &other)
        return *this;
    MeleeWarrior::operator=(other);
    stealthTimer = other.stealthTimer;
    return *this;
}

Player* Rogue::clone() const
{
    return new Rogue(*this);
}

Rogue::~Rogue()
{

}

Rogue::operator std::string() const
{
    std::stringstream ss;
    ss << "Rogue:" << MeleeWarrior::operator std::string() << ",stealthTimer=" << stealthTimer;
    return ss.str();
}

void Rogue::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    int tempStealthTimer = stealthTimer;
    for (int i = 0; i < speed; i++)
    {
        tempStealthTimer = (tempStealthTimer + 1) % (2 * speed);
        int diceRoll = dice->nextInt(), damage = power;
        if (diceRoll == 20)
            damage *= 4;
        else if (diceRoll >= 13) 
            damage *= 3;
        else if (diceRoll >= 6) 
            damage *= 2;
        if (tempStealthTimer <= speed)
            damage *= 2;
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Rogue::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        stealthTimer = (stealthTimer + 1) % (2 * speed);
        int diceRoll = dice->nextInt(), damage = power;
        if (diceRoll == 20)
            damage *= 4;
        else if (diceRoll >= 13) 
            damage *= 3;
        else if (diceRoll >= 6) 
            damage *= 2;
        if (stealthTimer <= speed)
            damage *= 2;
        otherParty[i % otherParty.getNumMembers()]->changeHealth(-damage);
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void Rogue::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    int tempStealthTimer = stealthTimer;
    for (int i = 0; i < speed; i++)
    {
        tempStealthTimer = (tempStealthTimer + 1) % (2 * speed);
        int diceRoll = dice->nextInt();
        if ((tempStealthTimer <= speed && diceRoll >= 10) || (tempStealthTimer > speed && diceRoll >= 15))
            std::cout << name << " rolled a " << diceRoll << " and powered up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to power up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Rogue::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        stealthTimer = (stealthTimer + 1) % (2 * speed);
        int diceRoll = dice->nextInt();
        if ((stealthTimer <= speed && diceRoll >= 10) || (stealthTimer > speed && diceRoll >= 15))
        {
            std::cout << name << " rolled a " << diceRoll << " and powered up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            otherParty[i % otherParty.getNumMembers()]->changePower(1);
        }  
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to power up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Rogue::changeHealth(int change)
{
    stealthTimer = (stealthTimer + 1) % (2 * speed);
    if (change > 0)
    {
        health += change;
        return;
    }
    if (stealthTimer <= speed)
        MeleeWarrior::changeHealth(change / 2);
    else
        MeleeWarrior::changeHealth(change);
}