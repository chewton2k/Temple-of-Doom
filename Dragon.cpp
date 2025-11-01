#include "Dragon.h"

Dragon::Dragon(Temple* temple, int r, int c) : Monster(temple, r, c)
{
    setHp(randInt(20,25)); // hit points
    setStrength(4); // strength
    setDexterity(4); // dexterity
    setArmor(4); // armor
    setCharacter('D');
    setName("Dragon"); 
    if (temple == nullptr) {
        exit(1);
    }
}

Dragon::~Dragon()
{
}

void Dragon::move(char dir)
{
    if (dir == ARROW_UP || dir == ARROW_DOWN || dir == ARROW_LEFT || dir == ARROW_RIGHT) {
        int chance = randInt(1, 10);
        if (chance % 10 == 0 && hp() + 1 <= randInt(20, 25)) { //if the current hp is less than what is started with 
            setHp(hp() + 1);
            return;
        }
        else {
            return;
        }
    }
    return;

}


int Dragon::chanceOfDrop()
{
    return 1; 
}
