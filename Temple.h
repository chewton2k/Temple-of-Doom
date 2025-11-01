#ifndef TEMPLE_H
#define TEMPLE_H

#include <iostream>
#include <string>
#include <iostream>
#include <cstdlib>
#include <vector>
#include "Monster.h"
#include "utilities.h"
#include "Player.h"
#include "Weapon.h"
#include "Scroll.h"
#include "GoldenIdol.h"
#include "Stair.h"




class Player;
class Monster;
class GameObject; 
class Weapon; 
class Scroll;



struct Position {
    int r, c;
    Position(int row, int col) : r(row), c(col) {}
};

class Temple {
public:
    // constructors/destructors 
    Temple(int goblinsmell);
    ~Temple(); 

    //accessors
    void display(); 
    int level() const; 
    Player* player() const; 
    Monster* monster(int i) const; 
    GameObject* Gameobjects(int i) const; 

    //mutators
    void generate();
    void setLevel(int level); 
    bool addPlayer();
   bool addMonster();
   bool addObjects(); 
    void setMonsterCount(int level); 
    int getMonsterCount(); 
    void setObjectCount(int count); 
    int getObjectCount(); 

    bool newPosi(int& r, int& c, char dir);
    void setMap(); 
    bool isMonsterAt(int row, int col) const; 
    void generateRooms(); 
    bool isValidRoom(int row, int col, int width, int height) const; 
    void goToNextLevel(); 
            // set level up by 1 and have a while loop to generate new coordinates for player until they are within the bounds 

    std::vector<std::string> &returnmessage(); // to return messages at the end; 
    void pickUp(); 
    void removeMonster(Monster* monster); 

    bool goblinBFS(int sr, int sc, int er, int ec, int smellDistance, std::vector<std::string>& path); 
    int getgoblinsmell(); 

    //helper function 
    bool isInBounds(int row, int col) const;


private:
    char m_map[18][70];
    int m_goblinsmell; 
    std::vector<std::string> m_message; 
    int m_rows;
    int m_cols;
    int m_nMonsters; 
    int m_levelNumber; 
    std::vector<Monster*> m_monsters;
    int m_objectcount; 
    std::vector<int> m_rooms; 
    Player* m_player;
    std::vector<GameObject*> m_objects;

};

#endif // TEMPLE_H