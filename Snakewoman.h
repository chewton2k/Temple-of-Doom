#ifndef SNAKEWOMAN_H
#define SNAKEWOMAN_H

#include "Monster.h"
#include "Weapon.h"


class Snakewoman : public Monster {
public:
    Snakewoman(Temple* temple, int r, int c);
    ~Snakewoman();

    int chanceOfDrop() override;
};

#endif