#include "Support.h"

Support::Support(std::string name, int health, int power, int speed, int mana):  Player(name, health, power, speed), mana(mana)
{

}

Support::Support(const Support& other): Player(other), mana(other.mana)
{

}

Support& Support::operator=(const Support& other)
{
    if (this == &other)
        return *this;
    Player::operator=(other);
    mana = other.mana;
    return *this;
}

Player* Support::clone() const
{
    return new Support(*this);
}

Support::~Support()
{

}

Support::operator std::string() const
{
    std::stringstream ss;
    ss << "Support:" << Player::operator std::string() << ",mana=" << mana;
    return ss.str();
}

void Support::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), damage = 0;
        if (diceRoll == 20)
            damage = 2 * power;
        else if (diceRoll >= 6)
            damage = power;
        std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}

void Support::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), damage = 0;
        if (diceRoll == 20)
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

void Support::operator<<(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    int tempMana = mana;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), healing = 0;
        if (diceRoll == 20)
            healing = 3 * power;
        else if (diceRoll >= 11)
            healing = 2 * power;
        else if (diceRoll >= 2)
            healing = power;
        if (tempMana > 0)
        {
            std::cout << name << " rolled a " << diceRoll << " and heals " << otherParty[i % otherParty.getNumMembers()]->getName() << " by " << healing << std::endl;
            tempMana--;
        }
        else
        {
            std::cout << name << " rolled a " << diceRoll << " and restored " << diceRoll / 4 + 1 << " mana" << std::endl;
            tempMana = diceRoll / 4 + 1;
        }
    }
}

void Support::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), healing = 0;
        if (diceRoll == 20)
            healing = 3 * power;
        else if (diceRoll >= 11)
            healing = 2 * power;
        else if (diceRoll >= 2)
            healing = power;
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