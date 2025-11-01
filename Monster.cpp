#include "Monster.h"
#include "Temple.h"

Monster::Monster(Temple* level, int r, int c)
{
    setTemple(level);       //initializing everything inside monster 
    m_temple = level;
    setR(r);   
    setC(c);
    setSleep(0); 
    if (level == nullptr) {
        exit(1);
    }
}

Monster::~Monster()
{
}

void Monster::move(char dir)
{
    int newC = cols();
    int newR = rows();
    if (m_temple->newPosi(newR, newC, dir) == true ) { //if new position is allowed 
        setR(newR);
        setC(newC);
    }
}

bool Monster::attack()
{
    int weaponDexterity(0); 
    int damage(0); 
    int sleeptime(0); 
    int sleepchance(0); 
    if (getCharacterMonster() == 'S') { //snakewoman
        weaponDexterity = 3; 
        damage = 2; 
        sleepchance = randInt(1, 5); //chance to put to sleep 
        if (sleepchance == 1) {
            // chance equal to 
            sleeptime = randInt(2, 6);
            if (m_temple->player()->sleep() == 0) {   //if sleep time was not set the first time; 
                sleeptime = randInt(2, 6);
                m_temple->player()->setSleep(sleeptime); 
            }
            else if (sleeptime > m_temple->player()->sleep()) {    //if sleeptime is longer than what the player is put to sleep then set to sleep 
                m_temple->player()->setSleep(sleeptime);
            }
        }
    }
    else if (getCharacterMonster() == 'B') {    //bogeyman
        weaponDexterity = 5; 
        damage = 5; 
    }
    else if (getCharacterMonster() == 'G') {    //goblin
        weaponDexterity = 0; 
        damage = 2; 
    }
    else if (getCharacterMonster() == 'D') {    //dragon
        weaponDexterity = 0; 
        damage = 4; 
    }


    int attackerpoints = dexterity() + weaponDexterity;
    int defenderpoints = m_temple->player()->dexterity() + m_temple->player()->armor();

    if (randInt(1, attackerpoints) >= randInt(1, defenderpoints)) {     //if attack goes through and does damage
        int damagepoints = randInt(2, strength() + damage - 1); 

        //subtract damagepoints from hp 
        int playerCurrentHp = m_temple->player()->hp();
        int newHp = playerCurrentHp - damagepoints; 

        m_temple->player()->setHp(newHp);
        if (!m_temple->player()->isAlive()) {
            if (this->getCharacterMonster() == 'S')
                m_temple->returnmessage().push_back("the Snakewoman strikes magic fangs at Player dealing the final blow.");
            else if (this->getCharacterMonster() == 'B')
                m_temple->returnmessage().push_back("the Bogeyman chops magic axe at Player dealing the final blow.");
            else if (this->getCharacterMonster() == 'G')
                m_temple->returnmessage().push_back("the Goblin slashes short sword at Player dealing the final blow.");
            else if (this->getCharacterMonster() == 'D')
                m_temple->returnmessage().push_back("the Dragon slashes long sword at Player dealing the final blow.");
            return true; 
        }
        if (getCharacterMonster() == 'S') { //snakewoman
            if (sleeptime > 0) {
                m_temple->returnmessage().push_back("the Snakewoman strikes magic fangs at Player and hits, putting Player to sleep."); 
            }
            else {
                m_temple->returnmessage().push_back("the Snakewoman strikes magic fangs at Player and hits."); 
            }

        }
        else if (getCharacterMonster() == 'B') {    //bogeyman
            m_temple->returnmessage().push_back("the Bogeyman chops magic axe at Player and hits.");
        }
        else if (getCharacterMonster() == 'G') {    //goblin
            m_temple->returnmessage().push_back("the Goblin slashes short sword at Player and hits.");
        }
        else if (getCharacterMonster() == 'D') {    //dragon
            m_temple->returnmessage().push_back("the Dragon slashes long sword at Player and hits.");
        }
        return true;
    }
    else {  //if attack does not go through then use the misses
        if (getCharacterMonster() == 'S') { //snakewoman
            m_temple->returnmessage().push_back("the Snakewoman strikes magic fangs at Player and misses.");
        }
        else if (getCharacterMonster() == 'B') {    //bogeyman
            m_temple->returnmessage().push_back("the Bogeyman chops magic axe at Player and misses.");
        }
        else if (getCharacterMonster() == 'G') {    //goblin
            m_temple->returnmessage().push_back("the Goblin slashes short sword at Player and misses.");
        }
        else if (getCharacterMonster() == 'D') {    //dragon
            m_temple->returnmessage().push_back("the Dragon slashes long sword at Player and misses.");
        }
        return true; 
    }
    return false;
}

void Monster::action()
{

    if (!isAlive()) {   //if monster is not alive then delete the monster and push in the messages of final blows 
        m_temple->returnmessage().pop_back(); 
        if (m_temple->player()->weapons()->name() == "magic fangs of sleep")
                m_temple->returnmessage().push_back("the Player strikes magic fangs at " + this->getName() + " dealing a final blow.");
        else if (m_temple -> player() ->weapons() -> name() == "magic axe")
            m_temple->returnmessage().push_back("the Player chops " + m_temple->player()->weapons()->name() +  " at " + this->getName() + " dealing a final blow.");
        else if (m_temple->player()->weapons()->name() == "mace")
            m_temple->returnmessage().push_back("the Player swings " + m_temple->player()->weapons()->name() + " at " + this->getName() + " dealing a final blow.");
        else
            m_temple->returnmessage().push_back("the Player slashes " + m_temple -> player() -> weapons() -> name() + " at " + this->getName() + " dealing a final blow.");
        m_temple->removeMonster(this);
        return;
    } 



    int playerR = m_temple->player()->rows();
    int playerC = m_temple->player()->cols();

    int monsterR = rows();
    int monsterC = cols();

    // calculate the distance to the player
    int distance = abs(monsterR - playerR) + abs(monsterC - playerC);

    if (distance == 1) {    //if the player gets into attacking range 
        attack();
        return;
    }
    else if (distance <= getSmell()) {  // if the distnace is close enough for the smell range 
        //each if statement checks where the monster needs to move, if theres a monster where the monster needs to move, and if the direction is possible (aka not barriers in the way) 
        if (playerR < monsterR && m_temple->isMonsterAt(monsterR - 1, monsterC) == false && m_temple -> newPosi(monsterR, monsterC, ARROW_UP) == true){ 
            move(ARROW_UP);
            return;
        }
        if (playerR > monsterR && m_temple->isMonsterAt(monsterR + 1, monsterC) == false && m_temple -> newPosi(monsterR, monsterC, ARROW_DOWN) == true) {
            move(ARROW_DOWN);
            return;
        }
        if (playerC < monsterC && m_temple->isMonsterAt(monsterR, monsterC - 1) == false && m_temple->newPosi(monsterR, monsterC, ARROW_LEFT) == true) {
            move(ARROW_LEFT);
            return;
        }
        if (playerC > monsterC && m_temple->isMonsterAt(monsterR, monsterC + 1) == false && m_temple->newPosi(monsterR, monsterC, ARROW_RIGHT) == true) {
            move(ARROW_RIGHT);
            return;
        }

    }

}

void Monster::setSmell(int distance)
{
    m_smellDistance = distance;
}

int Monster::getSmell() const
{
    return m_smellDistance;
}

void Monster::setCharacter(char input)
{
    m_character = input; 
}

char Monster::getCharacterMonster() const
{
    return m_character; 
}

bool Monster::isAlive()
{
    return hp() > 0; 
}



