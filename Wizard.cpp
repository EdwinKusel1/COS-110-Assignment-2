#include "Wizard.h"

Wizard::Wizard(std::string name, int health, int power, int speed, int numShots, int mana): Ranger(name, health, power, speed, numShots), mana(mana)
{

}

Wizard::Wizard(const Wizard& other): Ranger(other), mana(other.mana)
{

}

Wizard& Wizard::operator=(const Wizard& other)
{
    if (this == &other)
        return *this;
    Ranger::operator=(other);
    mana = other.mana;
    return *this;
}

Player* Wizard::clone() const
{
    return new Wizard(*this);
}

Wizard::~Wizard()
{
    
}

Wizard::operator std::string() const
{
    std::stringstream ss;
    ss << "Wizard:" << Ranger::operator std::string() << ",mana=" << mana;
    return ss.str();
}

void Wizard::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    int tempMana = mana;
    for (int i = 0; i < speed * numShots; i++)
    {
        int diceRoll = dice->nextInt();
        if (tempMana > 0)
        {
            int damage = power;
            if (diceRoll == 20)
                damage *= 4;
            else if (diceRoll >= 13)
                damage *= 3;
            else if (diceRoll >= 6)
                damage *= 2;
            std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            tempMana--;
        }
        else if (tempMana == 0)
        {
            std::cout << name << " rolled a " << diceRoll << " and restored " << diceRoll / 4 + 1 << " mana" << std::endl;
            tempMana += diceRoll / 4 + 1;
        }
    }
}

void Wizard::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed * numShots; i++)
    {
        int diceRoll = dice->nextInt();
        if (mana > 0)
        {
            int damage = power;
            if (diceRoll == 20)
                damage *= 4;
            else if (diceRoll >= 13)
                damage *= 3;
            else if (diceRoll >= 6)
                damage *= 2;
            std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            otherParty[i % otherParty.getNumMembers()]->changeHealth(-damage);
            mana--;
        }
        else if (mana == 0)
        {
            std::cout << name << " rolled a " << diceRoll << " and restored " << diceRoll / 4 + 1 << " mana" << std::endl;
            mana += diceRoll / 4 + 1;
        }
    }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void Wizard::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll >= 13)
            std::cout << name << " rolled a " << diceRoll << " and sped up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to speed up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Wizard::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll >= 13)
        {
            std::cout << name << " rolled a " << diceRoll << " and sped up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            otherParty[i % otherParty.getNumMembers()]->changeSpeed(1);
        }
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to speed up " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}