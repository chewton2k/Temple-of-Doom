#include "Snakewoman.h"

Snakewoman::Snakewoman(Temple* temple, int r, int c)
    : Monster(temple, r, c) {
    setHp(randInt(3, 6)); // random integer from 3 to 6 //randInt(3,6)
    setStrength(2);
    setDexterity(3);
    setArmor(3);
    setSmell(3); // snakewomen can smell the player from a distance of 3 or less
    setCharacter('S'); 
    setName("Snakewoman");
    if (temple == nullptr) {
        exit(1);
    }
}

Snakewoman::~Snakewoman() {
}

int Snakewoman::chanceOfDrop()
{
    return randInt(1, 3); 
}


