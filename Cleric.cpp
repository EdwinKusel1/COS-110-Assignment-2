#include "Cleric.h"

Cleric::Cleric(std::string name, int health, int power, int speed, int mana, int faith): Support(name, health, power, speed, mana), faith(faith)
{

}

Cleric::Cleric(const Cleric& other): Support(other), faith(other.faith)
{

}

Cleric& Cleric::operator=(const Cleric& other)
{
    if (this == &other)
        return *this;
    Support::operator=(other);
    faith = other.faith;
    return *this;
}

Player* Cleric::clone() const
{
    return new Cleric(*this);
}

Cleric::~Cleric()
{

}

Cleric::operator std::string() const
{
    std::stringstream ss;
    ss << "Cleric:" << Support::operator std::string() << ",faith=" << faith;
    return ss.str();
}

void Cleric::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), damage = power;
        if (diceRoll == 20)
            damage *= 4 ;
        else if (diceRoll >= 13)
            damage *= 3;
        else if (diceRoll >= 6)
            damage *= 2;
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Cleric::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), damage = power;
        if (diceRoll == 20)
            damage *= 4 ;
        else if (diceRoll >= 13)
            damage *= 3;
        else if (diceRoll >= 6)
            damage *= 2;
        otherParty[i % otherParty.getNumMembers()]->changeHealth(-damage);
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void Cleric::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    int tempMana = mana;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), healing = faith;
        if (diceRoll == 20)
            healing *= 4 * power;
        else if (diceRoll >= 11)
            healing *= 3 *power;
        else if (diceRoll >= 2)
            healing *= 2 * power;
        if (tempMana > 0)
        {
            std::cout << name << " rolled a " << diceRoll << " and heals " << otherParty[i % otherParty.getNumMembers()]->getName() << " by " << healing << std::endl;
            tempMana--;
        }
        else
        {
            std::cout << name << " rolled a " << diceRoll << " and restored " << diceRoll / 4 + 1 << " mana" << std::endl;
            tempMana += diceRoll / 4 + 1;
        }
    }
}

void Cleric::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), healing = faith;
        if (diceRoll == 20)
            healing *= 4 * power;
        else if (diceRoll >= 11)
            healing *= 3 *power;
        else if (diceRoll >= 2)
            healing *= 2 * power;
        if (mana > 0)
        {
            otherParty[i % otherParty.getNumMembers()]->changeHealth(healing);
            std::cout << name << " rolled a " << diceRoll << " and heals " << otherParty[i % otherParty.getNumMembers()]->getName() << " by " << healing << std::endl;
            mana--;
        }
        else
        {
            std::cout << name << " rolled a " << diceRoll << " and restored " << diceRoll / 4 + 1 << " mana" << std::endl;
            mana += diceRoll / 4 + 1;
        }
    }
}