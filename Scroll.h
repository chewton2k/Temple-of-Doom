#ifndef SCROLL_H
#define SCROLL_H
#include "GameObject.h"
#include "Player.h"


class Player; 

class Scroll : public GameObject {
public: 
	Scroll(std::string name, int r, int c); 
	virtual ~Scroll(); 


};




#endif
