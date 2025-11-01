#ifndef ACTOR_H
#define ACTOR_H
#include <iostream>


class Temple;
class Weapon; 
class Scroll; 


class Actor {
public:
    Actor(); 
    virtual ~Actor(); 


    //mutators
    virtual void move(char direction) = 0;
    virtual bool attack() = 0; 
    void setR(int r);
    void setC(int c); 
    void setTemple(Temple* temp); 
    bool setHp(int hp); 
    void setWeapon(Weapon* weapon); 
    void setArmor(int armor); 
    void setStrength(int strength); 
    void setDexterity(int dex); 
    void setName(std::string name); 
    void setSleep(int sleep);
    int sleep() const;

    void maxhp(int change); 
    int getmaxhp(); 
  


    //accessor 
    std::string getName(); 
    Temple* getTemple() const;
    int rows() const; 
    int cols() const; 
    int hp() const; 
    int armor() const; 
    int strength() const; 
    int dexterity() const; 
    Weapon* weapons() const; 
    Scroll* scrolls() const; 


    

private:
    int m_maxhp; 
    int m_sleep;
    Temple* m_temple; 
    int m_r; 
    int m_c; 
    char m_symbol;
    int m_hp; 
    int m_armor;
    int m_strength; 
    int m_dexterity; 
    std::string m_name; 
    std::string m_weapon;
    Weapon* m_weapons; 
    Scroll* m_scrolls; 
};


#endif