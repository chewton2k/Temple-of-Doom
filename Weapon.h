#ifndef WEAPON_H
#define WEAPON_H
#include "GameObject.h"
#include "Temple.h"

class Temple;  

class Weapon : public GameObject {
public: 
	Weapon(std::string , int r, int c);
	virtual ~Weapon(); 

	void setDamage(int damage); 
	int getDamage() const; 
	void setWeaponDexterity(int dexterity); 
	int getWeaponDexterity() const; 

private: 
	int m_damage; 
	int m_weapondexterity; 
};



#endif 
