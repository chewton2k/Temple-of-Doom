
#ifndef PLAYER_H
#define PLAYER_H
#include "Actor.h"
#include "Temple.h"
#include <string> 
#include <vector>


class Temple;

class GameObject; 

class Player : public Actor {
public:
    Player(Temple* level, int r, int c);

    ~Player();  

    //mutators 
    bool readScroll();
    bool wield(); 
    bool cheat(); 
    bool displayInventory(); 
    std::vector<GameObject*>& returnInventory(); 
    void move(char dir) override; 
    bool isAlive() const; 
    bool attack(); 





private:
    std::vector <GameObject*> m_inventory;
    Temple* m_temple;
    Weapon* m_weapons; 
};

#endif