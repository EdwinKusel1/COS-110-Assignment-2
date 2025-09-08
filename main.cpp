#include <cstdio>
#include <iostream>

#include "RandomNumberGenerator.h"
//
#include "Party.h"
//
#include "Player.h"
//
#include "MeleeWarrior.h"
#include "Ranger.h"
#include "Support.h"
//
#include "Barbarian.h"
#include "Cleric.h"
#include "Druid.h"
#include "Rogue.h"
#include "SiegeWeapon.h"
#include "Wizard.h"

int main(int argc, char* argv[]) {
    SiegeWeapon siege1("SiegeWeapon1", 100, 2, 2, 5);
    Party p1(siege1);

    Druid druid1("Druid1", 50, 5, 2, 20);
    Party p2(druid1);

    Barbarian barbarian1("Barbarian1", 150, 3, 3, 8);
    Party p3(barbarian1);

    Cleric cleric1("Cleric1", 60, 5, 6, 4, 2);
    Party p4(cleric1);

    Rogue rogue1("Rogue1", 40, 6, 5, 2, 3);
    Party p5(rogue1);

    Wizard wizard1("Wizard1", 125, 4, 4, 7, 20);
    Party p6(wizard1);

    Ranger ranger1("Ranger1", 80, 2, 3, 6);
    Party p7(ranger1);

    MeleeWarrior meleeWarrior1("MeleeWarrior1", 110, 3, 3, 7);
    Party p8(meleeWarrior1);

    Support support1("Support1", 90, 5, 2, 5);
    Party p9(support1);

    std::cout << "Original parties:\nParty 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    std::cout << "\nTesting party's + and += operator:" << std::endl;
    p1 = p1 + rogue1;
    p2 = p2 + cleric1;
    p3 = p3 + wizard1;
    p4 = p4 + meleeWarrior1;
    p5 = p5 + ranger1;
    p6 = p6 + siege1;
    p7 = p7 + support1;
    p8 = p8 + barbarian1;
    p9 = p9 + druid1;
    std::cout << "Party 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    std::cout << "\nTesting party's - and -= operator:" << std::endl;
    p1 = p1 - 0;
    p2 = p2 - 0;
    p3 = p3 - 0;
    p4 = p4 - 0;
    p5 = p5 - 0;
    p6 = p6 - 0;
    p7 = p7 - 0;
    p8 = p8 - 0;
    p9 = p9 - 0;
    std::cout << "Party 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    std::cout << "\nTesting << operator:" << std::endl;
    p1 << p5;
    p2 << p4;
    p3 << p6;
    p4 << p8;
    p5 << p7;
    p6 << p1;
    p7 << p9;
    p8 << p3;
    p9 << p2;
    std::cout << "Party 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    std::cout << "\nTesting <<= operator:" << std::endl;
    p1 <<= p5;
    p2 <<= p4;
    p3 <<= p6;
    p4 <<= p8;
    p5 <<= p7;
    p6 <<= p1;
    p7 <<= p9;
    p8 <<= p3;
    p9 <<= p2;
    std::cout << "Party 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    std::cout << "\nTesting >> operator:" << std::endl;
    p1 >> p5;
    p2 >> p4;
    p3 >> p6;
    p4 >> p8;
    p5 >> p7;
    p6 >> p1;
    p7 >> p9;
    p8 >> p3;
    p9 >> p2;
    std::cout << "Party 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    std::cout << "\nTesting >>= operator:" << std::endl;
    p1 >>= p5;
    p2 >>= p4;
    p3 >>= p6;
    p4 >>= p8;
    p5 >>= p7;
    p6 >>= p1;
    p7 >>= p9;
    p8 >>= p3;
    p9 >>= p2;
    std::cout << "Party 1 : " << p1 << std::endl << "Party 2 : " << p2 << std::endl << "Party 3 : " << p3 << std::endl << "Party 4 : " << p4 << std::endl << "Party 5 : " << p5 << std::endl << "Party 6 : " << p6 << std::endl << "Party 7 : " << p7 << std::endl << "Party 8 : " << p8 << std::endl << "Party 9 : " << p9 << std::endl;

    return 0;
}