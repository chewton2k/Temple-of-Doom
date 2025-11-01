#include "Goblin.h"
#include <algorithm>
#include <cmath>
#include <vector>
#include <limits>
#include <functional>

Goblin::Goblin(Temple* temple, int r, int c) : Monster(temple, r, c)
{
    setHp(randInt(15, 20)); // hit points
    setStrength(3); // strength
    setDexterity(1); // dexterity
    setArmor(1); // armor
    setCharacter('G'); //character 
    setName("Goblin"); 
    if (temple == nullptr) {
        exit(1);
    }
}

Goblin::~Goblin()
{

}

void Goblin::move(char dir) {
   
}



int Goblin::chanceOfDrop()
{
    return randInt(1, 3); 
}


