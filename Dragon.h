#ifndef DRAGON_H
#define DRAGON_H
#include "Monster.h"
#include "Actor.h"
#include "Temple.h"
#include "Weapon.h"



class Dragon : public Monster {
public:
	Dragon(Temple* temple, int r, int c);
	~Dragon();

	void move(char dir); 

	int chanceOfDrop() override;

private:
};


#endif 