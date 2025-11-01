#ifndef STAIR_H
#define STAIR_H
#include "GameObject.h"
#include "Player.h"




class Stair : public GameObject {
public:
	Stair(std::string name, int r, int c);
	virtual ~Stair();


};




#endif
