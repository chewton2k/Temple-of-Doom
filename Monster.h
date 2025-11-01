#ifndef MONSTER_H
#define MONSTER_H 

#include "Actor.h"
#include "Temple.h"

class Temple;

// Monster Class
class Monster : public Actor {
public:
    Monster(Temple* level, int r, int c);
    virtual ~Monster(); // Use virtual destructor for base class

    // Mutators
    virtual void move(char dir); // ensure to match the signature
    virtual bool attack(); 
    virtual void action(); 
    virtual int chanceOfDrop() = 0; 

    // Accessors
    void setSmell(int distance);
    int getSmell() const;
    void setCharacter(char input);
    char getCharacterMonster() const;
    bool isAlive(); 

protected:
    Temple* m_temple;
    char m_character;
    int m_smellDistance;
};

#endif