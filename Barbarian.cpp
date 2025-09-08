#include "Barbarian.h"

Barbarian::Barbarian(std::string name, int health, int power, int speed, int armor): MeleeWarrior(name, health, power, speed, armor), rageMeters(new int[speed])
{
    for (int i = 0; i < speed; i++)
        rageMeters[i] = 0;
}

Barbarian::Barbarian(const Barbarian& other): MeleeWarrior(other), rageMeters(new int[other.speed])
{
    for (int i = 0; i < other.speed; i++)
        rageMeters[i] = other.rageMeters[i];
}

Barbarian& Barbarian::operator=(const Barbarian& other)
{
    if (this == &other)
        return *this;
    MeleeWarrior::operator=(other);
    delete[] rageMeters;
    rageMeters = new int[other.speed];
    for (int i = 0; i < speed; i++)
        rageMeters[i] = other.rageMeters[i];
    return *this;
}

Player* Barbarian::clone() const
{
    return new Barbarian(*this);
}

Barbarian::~Barbarian()
{
    if (rageMeters)
        delete[] rageMeters;
}

Barbarian::operator std::string() const
{
    std::stringstream ss;
    ss << "Barbarian:" << MeleeWarrior::operator std::string() << ",rageMeters=[";
    for (int i = 0; i < speed; i++)
    {
        ss << rageMeters[i];
        if (i < speed - 1)
            ss << ',';
    }
    ss << ']';
    return ss.str();
}

void Barbarian::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    Barbarian newB(*this);
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), rageValue = 0, damage = power;
        for (int j = 0; j < newB.speed; j++)
            if (newB.rageMeters[j] > 0)
                rageValue += newB.rageMeters[j];
        if (diceRoll == 20)
            damage *= 4 * rageValue;
        else if (diceRoll >= 13) 
            damage *= 3 * rageValue;
        else if (diceRoll >= 6) 
            damage *= 2 * rageValue;
        else 
            damage *= rageValue;
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        for (int j = 0; j < newB.speed; j++)
            newB.rageMeters[j] += dice->nextInt() / 4 - 2; 
    }
}

void Barbarian::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), rageValue = 0, damage = power;
        for (int j = 0; j < speed; j++)
            if (rageMeters[j] > 0)
                rageValue += rageMeters[j];
        if (diceRoll == 20)
            damage *= 4 * rageValue;
        else if (diceRoll >= 13) 
            damage *= 3 * rageValue;
        else if (diceRoll >= 6) 
            damage *= 2 * rageValue;
        else 
            damage *= rageValue;
        otherParty[i % otherParty.getNumMembers()]->changeHealth(-damage);
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        for (int j = 0; j < speed; j++)
            rageMeters[j] += dice->nextInt() / 4 - 2;
    }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void Barbarian::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll >= 15)
            std::cout << name << " rolled a " << diceRoll << " and powered up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to power up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Barbarian::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll >= 15)
        {
            std::cout << name << " rolled a " << diceRoll << " and powered up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            otherParty[i % otherParty.getNumMembers()]->changePower(1);
        }
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to power up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}