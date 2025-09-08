#include "Druid.h"

Druid::Druid(std::string name, int health, int power, int speed, int mana): Support(name, health, power, speed, mana),numTreeants(0), treeants(NULL)
{

}

Druid::Druid(const Druid& other): Support(other), numTreeants(other.numTreeants), treeants(new int[other.numTreeants])
{
    for (int i = 0; i < numTreeants; i++)
        treeants[i] = other.treeants[i];
}

Druid& Druid::operator=(const Druid& other)
{
    if (this == &other)
        return *this;
    Support::operator=(other);
    numTreeants = other.numTreeants;
    delete[] treeants;
    treeants = new int[numTreeants];
    for (int i = 0; i < numTreeants; i++)
        treeants[i] = other.treeants[i];
    return *this;
}

Player* Druid::clone() const
{
    return new Druid(*this);
}

Druid::~Druid()
{
    if (treeants)
        delete[] treeants;
}

Druid::operator std::string() const
{
    std::stringstream ss;
    ss << "Druid:" <<  Support::operator std::string() << ",treeants=[";
    for (int i = 0; i < numTreeants; i++)
    {
        ss << treeants[i];
        if (i < numTreeants - 1)
            ss << ',';
    }
    ss << ']';
    return ss.str();
}

void Druid::operator>>(const Party& otherParty) const
{
    if (otherParty.getNumMembers() == 0)
        return;
    int tempNumTreeants = numTreeants;
    int* tempTreeants = new int[numTreeants];
    for (int i = 0; i < numTreeants; i++)
        tempTreeants[i] = treeants[i];
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), a = diceRoll / 8 + 1;
        std::cout << name << " rolled a " << diceRoll << " and summons " << a  << " treeants with a lifetime of " << mana << std::endl;
        int* newTempTreeants = new int[tempNumTreeants + a];
        for (int j = 0; j < tempNumTreeants; j++)
            newTempTreeants[j] = tempTreeants[j];
        for (int j = 0; j < a; j++)
            newTempTreeants[tempNumTreeants + j] = mana;
        delete[] tempTreeants;
        tempTreeants = newTempTreeants;
        tempNumTreeants += a;
    }
    for (int i = 0; i < tempNumTreeants; i++)
    {
        int damage = power * tempTreeants[i]; 
        std::cout << name << ": treeant " << i << " does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        tempTreeants[i]--;
    }
    delete[] tempTreeants;
}

void Druid::operator>>=(Party& otherParty)
{
    if (otherParty.getNumMembers() == 0)
        return;
    for (int i = 0; i < speed; i++) 
    {
        int diceRoll = dice->nextInt(), a = diceRoll / 8 + 1;  
        int* newTreeants = new int[numTreeants + a];  
        std::cout << name << " rolled a " << diceRoll << " and summons " << a << " treeants with a lifetime of " << mana << std::endl;
        for (int j = 0; j < numTreeants; j++) 
            newTreeants[j] = treeants[j];
        for (int j = 0; j < a; j++) 
            newTreeants[j + numTreeants] = mana;
        numTreeants += a;
        delete[] treeants;  
        treeants = newTreeants;  
    }
    for (int i = 0; i < numTreeants; i++)
    {
        int damage = power * treeants[i];   
        otherParty[i % otherParty.getNumMembers()]->changeHealth(-damage);  
        std::cout << name << ": treeant " << i << " does " << damage << " damage to " << otherParty[i % otherParty.getNumMembers()]->getName() << std::endl;
        treeants[i]--;
    }
    for (int i = 0; i < numTreeants; i++)
        if (treeants[i] == 0)
        {
            for (int j = i; j < numTreeants - 1; j++) 
                treeants[j] = treeants[j + 1]; 
            numTreeants--; 
            i--;  
        }
    for (int i = 0; i < otherParty.getNumMembers(); i++) 
        if (otherParty[i]->getHealth() <= 0)
            otherParty -= i--;
}

void Druid::operator<<(const Party& otherParty) const {
   if (otherParty.getNumMembers() == 0)
        return;   
    Druid newD(*this);
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), a = diceRoll / 8 + 1; 
        std::cout << newD.name << " rolled a " << diceRoll << " and summons " << a << " treeants with a lifetime of " << newD.mana << std::endl;
        int* newTreeants = new int[newD.numTreeants + a];
        for (int j = 0; j < newD.numTreeants; j++) 
            newTreeants[j] = newD.treeants[j];  
        for (int j = 0; j < a; j++) 
            newTreeants[newD.numTreeants + j] = newD.mana;  
        newD.numTreeants += a; 
        delete[] newD.treeants;  
        newD.treeants = newTreeants;  
    }
    for (int i = 0; i < newD.numTreeants; i++)
        std::cout << newD.name << ": treeant " << i << " heals " << otherParty[i % otherParty.getNumMembers()]->getName() << " by " << newD.power * newD.treeants[i] << std::endl;
        
}

void Druid::operator<<=(Party& otherParty) {
    if (otherParty.getNumMembers() == 0)
        return;   
    for (int i = 0; i < speed; i++)
    {
        int diceRoll = dice->nextInt(), a = diceRoll / 8 + 1; 
        int* newTreeants = new int[numTreeants + a];
        std::cout << name << " rolled a " << diceRoll << " and summons " << a << " treeants with a lifetime of " << mana << std::endl;
        for (int j = 0; j < numTreeants; j++) 
            newTreeants[j] = treeants[j];  
        for (int j = 0; j < a; j++) 
            newTreeants[numTreeants + j] = mana;  
        numTreeants += a; 
        delete[] treeants;  
        treeants = newTreeants;  
    }
    for (int i = 0; i < numTreeants; i++)
    {
        int healing = power * treeants[i];
        otherParty[i % otherParty.getNumMembers()]->changeHealth(healing);
        std::cout << name << ": treeant " << i << " heals " << otherParty[i % otherParty.getNumMembers()]->getName() << " by " << healing << std::endl;
        treeants[i]--;
    }
    int treeantsDead = 0;
    for (int i = 0; i < numTreeants; i++)
        if (treeants[i] <= 0)
            treeantsDead++;
    int* tempTreeants = new int[numTreeants - treeantsDead];
    for (int i = 0, j = 0; i < numTreeants; i++)
        if (treeants[i] != 0)
            tempTreeants[j++] = treeants[i];
    delete[] treeants;
    treeants = tempTreeants;
    numTreeants -= treeantsDead;
}