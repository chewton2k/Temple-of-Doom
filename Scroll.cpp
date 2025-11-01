#include "Scroll.h"

Scroll::Scroll(std::string name, int r, int c)
{
	setName(name); 
	setR(r);
	setC(c);
	setCharacterObj('?');
	setType(2); 

}

Scroll::~Scroll()
{
}
