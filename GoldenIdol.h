#ifndef GOLDENIDOL_H
#define GOLDENIDOL_H
#include "GameObject.h"
#include "Player.h"




class GoldenIdol : public GameObject {
public:
	GoldenIdol(std::string name, int r, int c);
	virtual ~GoldenIdol();


};




#endif
