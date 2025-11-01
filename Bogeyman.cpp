#include "Bogeyman.h"


Bogeyman::Bogeyman(Temple* level, int r, int c)
    : Monster(level, r, c ) {
    setHp(randInt(5,10)); // hit points
    setStrength(randInt(2,3)); // strength
    setDexterity(randInt(2,3)); // dexterity
    setArmor(2); // armor
    setSmell(5); // smell distance
    setCharacter('B'); // character
    setName("Bogeyman"); 
    if (level == nullptr) {
        exit(1);
    }
}

Bogeyman::~Bogeyman() {}

int Bogeyman::chanceOfDrop()
{
    return randInt(1, 10);;
}



