#include "GoldenIdol.h"

GoldenIdol::GoldenIdol(std::string name, int r, int c)
{
	setName(name);
	setR(r);
	setC(c);
	setCharacterObj('&');
}

GoldenIdol::~GoldenIdol()
{
}
