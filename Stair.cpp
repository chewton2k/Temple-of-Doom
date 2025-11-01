#include "Stair.h"

Stair::Stair(std::string name, int r, int c)
{
	setName(name);
	setR(r);
	setC(c);
	setCharacterObj('>'); 
}

Stair::~Stair()
{
}
