#include "Player.h"
#include "Party.h"

Party::Party():numMembers(0), members(NULL)
{

}

Party::Party(const Player& player): numMembers(1), members(new Player*[1])
{
    members[0] = player.clone();
}

Party::Party(const Party& other): numMembers(other.numMembers), members(new Player*[other.numMembers])
{
    for (int i = 0; i < numMembers; i++)
        members[i] = other.members[i]->clone();
}

Party& Party::operator=(const Party& other)
{
    if (this == &other)
        return *this;
    for (int i = 0; i < numMembers; i++)
        delete members[i];
    delete[] members;
    numMembers = other.numMembers;
    members = new Player*[numMembers];
    for (int i = 0; i < numMembers; i++)
        members[i] = other.members[i]->clone();
    return *this;
}

Party::~Party()
{
    for (int i = 0; i < numMembers; i++)
        delete members[i];
    delete[] members;
}

std::ostream& operator<<(std::ostream& os, const Party& party)
{
    for (int i = 0; i < party.getNumMembers(); i++)
    {
        if (i != 0)
            os << std::endl;
        os << *party.members[i];
    }
    return os;
}

int Party::getNumMembers() const
{
    return numMembers;
}

Player* Party::operator[](int index) const
{
    if (index < 0 || index >= numMembers)
        return NULL;
    return members[index];
}

Player* Party::operator[](int index)
{
    if (index < 0 || index >= numMembers)
        return NULL;
    return members[index];
}

Party Party::operator+(Player& player) const
{
    Party tempParty(*this);
    tempParty += player;
    return tempParty;
}

Party& Party::operator+=(Player& player)
{
    Player** tempMembers = new Player*[numMembers + 1];
    for (int i = 0; i < numMembers; i++)
        tempMembers[i] = members[i];
    tempMembers[numMembers] = player.clone();
    numMembers++;
    delete[] members;
    members = tempMembers;
    return *this;
}

Party Party::operator-(int index) const
{
    Party tempParty(*this);
    tempParty -= index;
    return tempParty;
}

Party& Party::operator-=(int index)
{
    if (index < 0 || index >= numMembers || numMembers == 0)
        return *this;
    delete members[index];
    Player** newMembers = new Player*[numMembers - 1];
    for (int i = 0; i < index; i++)
        newMembers[i] = members[i];
    for (int i = index + 1; i < numMembers; i++)
        newMembers[i - 1] = members[i];  
    delete[] members;
    members = newMembers;
    numMembers--;
    return *this;
}

Party Party::operator>>(const Party& otherParty) const
{
    Party tempParty(*this);
    for (int i = 0; i < numMembers; i++)
        *tempParty.members[i] >> otherParty;
    return tempParty;
}

Party& Party::operator>>=(Party& otherParty)
{
    for (int i = 0; i < numMembers; i++)
        *members[i] >>= otherParty;
    return *this;
}

Party Party::operator<<(const Party& otherParty) const
{
    Party tempParty(*this);
    for (int i = 0; i < numMembers; i++)
        *tempParty.members[i] << otherParty;
    return tempParty;
}

Party& Party::operator<<=(Party& otherParty)
{
    for (int i = 0; i < numMembers; i++)
        *members[i] <<= otherParty;
    return *this;
}