#include "Weapon.h"

Weapon::Weapon(std::string name, int r, int c)
{
	setName(name);
	setR(r);
	setC(c);
	setCharacterObj(')');
	setType(1); 

}

Weapon::~Weapon()
{
}


void Weapon::setDamage(int damage) 
{
	m_damage = damage; 
}

int Weapon::getDamage() const
{
	return m_damage; 
}

void Weapon::setWeaponDexterity(int dexterity)
{
	m_weapondexterity = dexterity; 
}

int Weapon::getWeaponDexterity() const
{
	return m_weapondexterity; 
}
