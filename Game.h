
// Game.h
#ifndef GAME_INCLUDED
#define GAME_INCLUDED
#include "Actor.h"
#include "Temple.h"
#include "Monster.h"
#include "Player.h"
#include "Actor.h"
#include "utilities.h"
#include "Temple.h"

// You may add data members and other member functions to this class.


class Game
{
public:
    Game(int goblinSmellDistance); 
    ~Game(); 
    void play();

private:
    Temple* m_temple; 
    Player* m_player; 
    
};

#endif // GAME_INCLUDED


