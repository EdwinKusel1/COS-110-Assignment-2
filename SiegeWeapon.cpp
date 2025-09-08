#include "SiegeWeapon.h"

SiegeWeapon::SiegeWeapon(std::string name, int health, int power, int speed, int numShots): Ranger(name, health, power, speed, numShots), ammo(new int*[numShots])
{
    for (int i = 0; i < numShots; i++)
        ammo[i] = NULL;
}

SiegeWeapon::SiegeWeapon(const SiegeWeapon& other): Ranger(other), ammo(new int*[other.numShots])
{
    for (int i = 0; i < numShots; i++)
        if (other.ammo[i])
            ammo[i] = new int(*other.ammo[i]);
        else
            ammo[i] = NULL;
}

SiegeWeapon& SiegeWeapon::operator=(const SiegeWeapon& other)
{
    if (this == &other)
        return *this;
    if (ammo)
    {
        for (int i = 0; i < numShots; i++)
            if (ammo[i])
                delete ammo[i];
        delete[] ammo;
    }
    Ranger::operator=(other);
    ammo = new int*[other.numShots];
    for (int i = 0; i < numShots; i++)
        if (other.ammo[i])
            ammo[i] = new int(*other.ammo[i]);
        else
            ammo[i] = NULL;
    return *this;
}

Player* SiegeWeapon::clone() const
{
    return new SiegeWeapon(*this);
}

SiegeWeapon::~SiegeWeapon()
{
    if (ammo)
    {
        for (int i = 0; i < numShots; i++)
            if (ammo[i])
                delete ammo[i];
        delete[] ammo;
    }
}

SiegeWeapon::operator std::string() const
{
    std::stringstream ss;
    ss << "SiegeWeapon:" << Ranger::operator std::string() << ",ammo=[";
    for (int i = 0; i < numShots; i++)
    {
        if (ammo[i])
            ss << *ammo[i];
        else
            ss << '-';
        if (i < numShots - 1)
            ss << ',';
    }
    ss << ']';
    return ss.str();
}

void SiegeWeapon::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    SiegeWeapon newS(*this);
    for (int i = 0; i < speed; i++)
    {
        int ammoIndex = 0;
        bool found = false;
        while (ammoIndex < newS.numShots && !found)
            if (newS.ammo[ammoIndex]) 
                found = true;
            else 
                ammoIndex++;
        if (!found)
        {
            int diceRoll = dice->nextInt(), a = diceRoll / 4 + 1, b = (21 - diceRoll) / 8 + 1, index = 0, count = 0;
            (a < newS.numShots)? index = a : index = newS.numShots;
            for (int j = 0; j < index; j++)
                if (!newS.ammo[j])
                {
                    newS.ammo[j] = new int(b);
                    count++;
                }
            std::cout << name << " rolled a " << diceRoll << " and refilled " << count << " ammo" << std::endl;
        }
        else
        {   
            int diceRoll = dice->nextInt(), damage = 0;
            if (diceRoll == 20)
                damage = 3 * power * (*newS.ammo[ammoIndex]);
            else if (diceRoll >= 17 && diceRoll <= 19)
                damage = 2 * power * (*newS.ammo[ammoIndex]);
            else if (diceRoll >= 6 && diceRoll <= 16)
                damage = power * (*newS.ammo[ammoIndex]);
            for (int j = 0; j < otherParty.getNumMembers(); j++)
                std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[j]->getName() << std::endl;
            delete newS.ammo[ammoIndex];
            newS.ammo[ammoIndex] = NULL;
        }
    }
}

void SiegeWeapon::operator>>=(Party& otherParty) 
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int ammoIndex = 0;
        bool found = false;
        while (ammoIndex < numShots && !found)
            if (ammo[ammoIndex]) 
                found = true;
            else 
                ammoIndex++;
        if (!found)
        {
            int diceRoll = dice->nextInt(), a = diceRoll / 4 + 1, b = (21 - diceRoll) / 8 + 1;
            int index = 0;
            (a < numShots)? index = a : index = numShots;
            for (int j = 0; j < index; j++)
                if (!ammo[j])
                    ammo[j] = new int(b);
            std::cout << name << " rolled a " << diceRoll << " and refilled " << a << " ammo" << std::endl;
        }
        else
        {   
            int diceRoll = dice->nextInt(), damage = 0;
            if (diceRoll == 20)
                damage = 3 * power * (*ammo[ammoIndex]);
            else if (diceRoll >= 17 && diceRoll <= 19)
                damage = 2 * power * (*ammo[ammoIndex]);
            else if (diceRoll >= 6 && diceRoll <= 16)
                damage = power * (*ammo[ammoIndex]);
            for (int j = 0; j < otherParty.getNumMembers(); j++)
            {
                if (otherParty[j])
                {
                    std::cout << name << " rolled a " << diceRoll << " and does " << damage << " damage to " << otherParty[j]->getName() << std::endl;
                    otherParty[j]->changeHealth(-damage);
                }
            }
            delete ammo[ammoIndex];
            ammo[ammoIndex] = NULL;
        }
    }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void SiegeWeapon::operator<<(const Party& otherParty) const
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

void SiegeWeapon::operator<<=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt();
        if (diceRoll >= 13)
        {
            std::cout << name << " rolled a " << diceRoll << " and sped up " <<  otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
            otherParty[i % otherParty.getNumMembers()]->changeSpeed(1);
        }
        else
            std::cout << name << " rolled a " << diceRoll << " and failed to speed up " <<  otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
    }
}