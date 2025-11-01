#ifndef BOGEYMAN_H 
#define BOGEYMAN_H 
#include "Monster.h"
#include "Actor.h"
#include "Temple.h"
#include "Weapon.h"



class Bogeyman : public Monster {
public: 
	Bogeyman(Temple* temple, int r, int c); 
	~Bogeyman(); 

	//mutators: 
	int chanceOfDrop() override; 

private:
};


#endif 