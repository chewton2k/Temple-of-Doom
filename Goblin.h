#ifndef GOBLIN_H
#define GOBLIN_H
#include "Monster.h"
#include "Actor.h"
#include "Temple.h"
#include "Weapon.h"


class Goblin : public Monster {
public:
	Goblin(Temple* temple, int r, int c);
	~Goblin();
	void move(char dir);

	int chanceOfDrop() override;

private:
};


#endif 