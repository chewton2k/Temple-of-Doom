#include "Temple.h"
#include "Snakewoman.h"
#include "Bogeyman.h"
#include "Dragon.h"
#include "Goblin.h"
#include "Weapon.h"
#include <iostream>
#include <queue> 
#include <map> 
#include <algorithm>

// Assume clearScreen() is a defined function
Temple::Temple(int goblinsmell)
{
    generate();
    m_goblinsmell = goblinsmell; 
}

Temple::~Temple() {
    for(int k = 0; k < m_monsters.size(); k++)
        delete m_monsters[k];
    for (int i = 0; i < m_objects.size(); i++)
        delete m_objects[i]; 
}

void Temple::display() {
    clearScreen(); 
    setMap(); 
    int r, c;

    for (r= 0; r < 18; r++) {
        for (c = 0; c < 70; c++) {
            // Print '#' for the boundary, space otherwise
            std::cout << m_map[r][c];
        }
        std::cout << std::endl;
    }





    std::cout << "Level: " << level() << " Hit Points: " <<  m_player -> hp() << " Armor: " << m_player->armor() << 
        " Strength: " << m_player -> strength() << " Dexterity: " << m_player ->dexterity() << std::endl;

    std::cout << std::endl; //new line 

   // std::cout << m_message.size() << std::endl; 
    for (std::string i : m_message)
        std::cout << i << std::endl; 
    m_message.clear(); 
 
  
    // std::cout <<  "rows: " << m_player->rows() << " , col:" << m_player->cols() << std::endl; //for showing columns and rows 

    //std::cout << "Amount of objects: " << m_objects.size() << " = " << getObjectCount() << std::endl;

    //std::cout << "Amount of monsters: " << m_monsters.size() << " = " << getMonsterCount() << std::endl; 


   //for (int i = 0; i < m_monsters.size(); i++)
   //    std::cout << m_monsters[i]->hp() <<  std::endl; 

   //for (int i = 0; i < m_objects.size(); i++)
   //    std::cout << "rows: " << m_objects[i]->rows() << " , col:" << m_objects[i]->cols() << std::endl; //for showing columns and rows 


}

int Temple::level() const {
    return m_levelNumber;
}

Player* Temple::player() const {
    return m_player;    //return player 
}

Monster* Temple::monster(int i) const
{
    if (i >= 0 && i < m_monsters.size()) {
        return m_monsters[i];
    }
    else
        exit(1); // just for control paths warning but will never pass in a bad parameter
}

GameObject* Temple::Gameobjects(int i) const
{
    if (i >= 0 && i < m_objects.size()) {
        return m_objects[i];
    }
    else
        exit(1); 
}



void Temple::generate()  {

   //for (int i = 0; i < 100; i++) {
   //     int row = randInt(2, 17);
   //     int col = randInt(2, 69);
   //     if (isInBounds(row, col)) {
   //         m_player->setR(row);
   //         m_player->setC(col); 
   //         break; 
   //     }
   // }

    // initialize the map with boundaries and empty spaces
    //for (r = 0; r < 18; r++) {
    //    for (c = 0; c < 70; c++) {
    //        // print '#' for the boundary
    //        if (r == 0 || r == 17 || c == 0 || c == 69) {
    //            m_map[r][c] = '#';
    //        }
    //        else {
    //            m_map[r][c] = ' ';
    //        }
    //    }
    //    std::cout << std::endl;
    //}
    
    for (int i = 0; i < 18; i++)
    {
        for (int j = 0; j < 70; j++)
            m_map[i][j] = '#';
    }
}

void Temple::setLevel(int level) {
    if (level > 4)
        m_levelNumber = 4; 
    else 
        m_levelNumber = level;
}   

bool Temple::addPlayer() {
    int r, c; 
    r = randInt(2, 17);
    c = randInt(2, 69);

    if (!isInBounds(r, c))
        return false;

    // Don't add a player if one already exists
    if (m_player != nullptr)
        return false;

  
    if (isInBounds(r, c)) {
        // Dynamically allocate new Player and add it to the temple
        m_player = new Player(this, r, c);
        m_map[m_player->rows()][m_player->cols()] = '@';    // set charcters's location to @
    }

    m_player->returnInventory().push_back(new Weapon("short sword", 0, 0));

    return true;
}


bool Temple::addMonster() {
    int monsterCount = randInt(2, 5 * (level() + 1) + 1);
    if (monsterCount > 26)
        monsterCount = 26; 
    setMonsterCount(monsterCount);


    int r(0), c(0);
    for (int i = 0; i < monsterCount; ) {
        int whichmonster = randInt(1, 4);
        // int whichmonster = 1; 
        if (whichmonster == 1) { // 1 is snakewoman 
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_monsters.push_back(new Snakewoman(this, r, c));
            i++; 
        }
        if (whichmonster == 2 && level() >= 2) { // bogeyman so they can spawn on the second level
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_monsters.push_back(new Bogeyman(this, r, c));
            i++; 
        }
        if (whichmonster == 3 && level() >= 3) {
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_monsters.push_back(new Dragon(this, r, c)); 
            i++; 
        }
        if (whichmonster == 4) {
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_monsters.push_back(new Goblin(this, r, c));
            i++; 
        }
    }
    return true;
}

bool Temple::addObjects()
{
    //objects include: maces, short swords, long swords
    // scrolls include:  scroll of improve armor, scroll of raised strength, scroll of enhance health
    //scroll of enhance dexterity
    int objectCount = randInt(2, 3); 
    int row, col; 
    if (level() == 4) {
        do {
            row = randInt(2, 15);
            col = randInt(2, 68);
        } while (!isInBounds(row, col)); 
        m_objects.push_back(new GoldenIdol("Golden Idol", row, col)); 
    }

    do {
        row = randInt(2, 15);
        col = randInt(2, 68);
    } while (!isInBounds(row, col));
    m_objects.push_back(new Stair("stair", row, col)); 


    int r, c;
    for (int i = 0; i < objectCount; ) {
        int whichweapon = randInt(1, 7); 
        //choosing random wepaon/scroll to spawn
        if (whichweapon == 1) { // 1 is Mace
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Weapon("mace", r, c));
            setObjectCount(getObjectCount() + 1); 
            i++;
            continue; 
        }
        if (whichweapon == 2) { //2 is shortsword 
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Weapon("short sword", r, c));
            setObjectCount(getObjectCount() + 1);
            i++;
            continue;
        }
        if (whichweapon == 3) {  // 3 is long sword 
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Weapon("long sword", r, c));
            setObjectCount(getObjectCount() + 1);
            i++;
            continue;
        }
        if (whichweapon == 4) { //4 is scroll of improving armor 
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Scroll("scroll of enhance armor", r, c));
            setObjectCount(getObjectCount() + 1);
            i++;
            continue;
        }
        if (whichweapon == 5) { //5 is scroll of raised strength
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Scroll("scroll of raise strength", r, c));
            setObjectCount(getObjectCount() + 1);
            i++;
            continue;
        }
        if (whichweapon == 6) { //6 is scroll of raised dexterity
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Scroll("scroll of enhance dexterity", r, c));
            setObjectCount(getObjectCount() + 1);
            i++;
            continue;
        }
        if (whichweapon == 7) { //7 is scroll of enhanced health
            do {
                r = randInt(2, 15);
                c = randInt(2, 68);
            } while (!isInBounds(r, c));
            m_objects.push_back(new Scroll("scroll of enhance health", r, c));
            setObjectCount(getObjectCount() + 1);
            i++;
            continue;
        }
        //if (whichweapon == 8) { // 8 is scroll of teleportation // just for testing purposes 
        //    do {
        //        r = randInt(2, 15);
        //        c = randInt(2, 68);
        //    } while (!isInBounds(r, c));
        //    m_objects.push_back(new Scroll("scroll of teleportation", r, c));
        //    setObjectCount(getObjectCount() + 1);
        //    i++;
        //    continue;
        //}
    }
    return true;
}



void Temple::setMonsterCount(int monstercount) {
    m_nMonsters = monstercount; 
}


int Temple::getMonsterCount()
{
    return m_nMonsters; 
}

void Temple::setObjectCount(int count)
{
    m_objectcount = count; 
}

int Temple::getObjectCount()
{
    return m_objectcount; 
}


bool Temple::newPosi(int& r, int& c, char dir) {
    int newR = r;
    int newC = c;
    setMap(); 
    switch (dir) {
        // checks cases for all directions and if they're valid 
        // if statement checks if movement in that direction is valid. return false if not 
        // if valid, then subtract the current r by 1 and set new coordinates to be in that direction
    case ARROW_UP:
        if (newR <= 1 || m_map[newR - 1][c] == 'S' || m_map[newR - 1][c] == '@' || m_map[newR - 1][c] == '#' || m_map[newR - 1][c] == 'B' || m_map[newR - 1][c] == 'D' || m_map[newR - 1][c] == 'G')
            return false;
        else
            newR--;
        break;
    case ARROW_DOWN:
        if (newR >= 16 || m_map[newR + 1][c] == 'S' || m_map[newR + 1][c] == '@' || m_map[newR + 1][c] == '#' || m_map[newR + 1][c] == 'B' || m_map[newR + 1][c] == 'D' || m_map[newR + 1][c] == 'G') return false;
        else newR++;
        break;
    case ARROW_LEFT:
        if (newC <= 1 || m_map[r][newC - 1] == 'S' || m_map[r][newC - 1] == '@' || m_map[newR][c - 1] == '#' || m_map[newR][c - 1] == 'B' || m_map[newR][c - 1] == 'D' || m_map[newR][c - 1] == 'G') return false;
        else newC--;
        break;
    case ARROW_RIGHT:
        if (newC >= 68 || m_map[r][newC + 1] == 'S' || m_map[r][newC + 1] == '@' || m_map[newR][c + 1] == '#' || m_map[newR][c + 1] == 'B' || m_map[newR][c + 1] == 'D' || m_map[newR][c + 1] == 'G') return false;
        else newC++;
        break;
    default:
        return false;
    }

    // update the player's position if movement is allowed
    r = newR;
    c = newC;

    return true;
}

void Temple::setMap() {

    for (int i = 0; i < 18; i++)    // delete the current symbols and replace it wiht empty space 
        for (int j = 0; j < 80; j++)
            if (m_map[i][j] == '@' || m_map[i][j] == 'B' || m_map[i][j] == 'G' || m_map[i][j] == 'S')
                m_map[i][j] = ' ';

    for (int i = 0; i < m_objects.size(); i++)  //add the objects onto the map 
        m_map[m_objects[i]->rows()][m_objects[i]->cols()] = m_objects[i]->getCharacterObj(); 


    for (int i = 0; i < m_monsters.size(); i++)     //add the monsters onto the map 
        m_map[m_monsters[i]->rows()][m_monsters[i]->cols()] = m_monsters[i]->getCharacterMonster();

    m_map[m_player->rows()][m_player->cols()] = '@';    //allow player to move

}

bool Temple::isMonsterAt(int row, int col) const
{
    for (int i = 0; i < m_nMonsters; ++i) {
        if (m_monsters[i] && m_monsters[i]->rows() == row && m_monsters[i]->cols() == col) {
            return true;
        }
    }
    return false;
}

void Temple::generateRooms()
{
    int numberofRooms = randInt(4, 7);
    int maxAttempts = 100;  // maximum number of attempts to place a room
    int attemptCount = 0;

    int r = 0, c = 0, width = 0, height = 0, row, col, lastWidth, lastHeight, previousX, previousY, currentX, currentY;

    for (int i = 0; i < numberofRooms; i++)
    {
        // Using the saved values set by the hallways
        row = r;
        col = c;
        lastWidth = width;
        lastHeight = height;

        bool roomPlaced = false;

        while (attemptCount < maxAttempts) {
            attemptCount++;

            // top left corner coordinates 
            r = randInt(1, 16); 
            c = randInt(1, 65); 

            // dimensions for the room 
            width = randInt(8, 12);
            height = randInt(4, 7);

            if (isValidRoom(r, c, width, height)) {
                // Set the room to be empty space 
                for (int row = r; row < r + height; row++)
                {
                    for (int col = c; col < c + width; col++)
                        m_map[row][col] = ' ';
                }

                roomPlaced = true;
                break;
            }
        }

        if (!roomPlaced) {
            std::cout << "Could not place more rooms after " << maxAttempts << " attempts"; 
            break;
        }

        // reset the attempt counter for the next room
        attemptCount = 0;

        // for the hallways 
        if (i > 0)
        {
            previousX = randInt(row + 2, row + lastHeight - 2);
            previousY = randInt(col + 2, col + lastWidth - 2);
            currentX = randInt(r + 2, r + height - 2);
            currentY = randInt(c + 2, c + width - 2);

            m_map[previousX][previousY] = 'X';
            m_map[currentX][currentY] = 'Y';


            if (previousY < currentY)   //right
            {
                for (int col = previousY; col <= currentY; col++)
                    m_map[previousX][col] = ' ';
            }
            else   //left
            {
                for (int col = previousY; col >= currentY; col--)
                    m_map[previousX][col] = ' ';
                
            }

 
            if (previousX < currentX)   //down
            {
                for (int row = previousX; row <= currentX; row++)
                    m_map[row][currentY] = ' ';
            }
            else   //up 
            {
                for (int row = previousX; row >= currentX; row--)
                    m_map[row][currentY] = ' ';
            }
        }
    }
}



bool Temple::isValidRoom(int r, int c, int width, int height) const
{
    // Check if the room itself is within bounds
    if (r < 0 || r + height > 18 || c < 0 || c + width > 70) {
        return false;
    }

    // Check if the buffer area around the room is within bounds
    if (r - 2 < 0 || r + height + 2 > 18 || c - 2 < 0 || c + width + 2 > 70) {
        return false;
    }

    // Check that the room does not overlap with existing rooms, considering the buffer
    for (int row = r; row < r + height; row++) {
        for (int col = c; col < c + width; col++) {
            if (m_map[row][col] == ' ' ||
                (row + 2 < 18 && m_map[row + 2][col] == ' ') ||
                (row - 2 >= 0 && m_map[row - 2][col] == ' ') ||
                (col + 2 < 70 && m_map[row][col + 2] == ' ') ||
                (col - 2 >= 0 && m_map[row][col - 2] == ' ')) {
                return false;
            }
        }
    }

    return true;
}

void Temple::goToNextLevel()
{
    int row = m_player->rows();
    int col = m_player->cols();

    for (auto it = m_objects.begin(); it != m_objects.end(); it++) {
        if ((*it)-> rows() == row  && (*it) -> cols() == col && (*it) -> getCharacterObj() == '>') {   // if the map has > on the player

            for (auto it = m_objects.begin(); it != m_objects.end(); ) {    //delete all objects
                delete* it;
                it = m_objects.erase(it);
            }

            for (auto it = m_monsters.begin(); it != m_monsters.end(); ) {      //delete all monsters
                delete* it;
                it = m_monsters.erase(it);
            }
            setMonsterCount(0); 
            setObjectCount(0); 
            // reset the map
            for (int i = 0; i < 18; i++) {
                for (int j = 0; j < 70; j++) {
                    m_map[i][j] = '#';
                }
            }

            //set the new level to increase by 1
            setLevel(level() + 1);

            //generate new rooms and add objects and monsters
            generateRooms();

            //try adding objects and monsters until successful
            while (!(addObjects() && addMonster())) {
                //clear and regenerate if adding objects or monsters fails
                for (int i = 0; i < 18; i++) {
                    for (int j = 0; j < 70; j++) {
                        m_map[i][j] = ' ';
                    }
                }
                generateRooms();
            }

            // Place player in a valid location
            int r, c;
            do {
                r = randInt(1, 16);
                c = randInt(1, 68);
            } while (!isInBounds(r, c) || m_map[r][c] != ' ');

            m_player->setR(r);
            m_player->setC(c);

            // update the display
            display();
            break; 
        }
    }

    
}


std::vector<std::string> &Temple::returnmessage() 
{
    return m_message;
}

void Temple::pickUp()
{
    int row = m_player->rows();
    int col = m_player->cols();

    if (m_player->returnInventory().size() <= 25) {
        for (auto it = m_objects.begin(); it != m_objects.end(); it++) {
            // if the object is stairs
            if ((*it)->getCharacterObj() == '>') {
                continue;
            }
            if ((*it)->rows() == row && (*it)->cols() == col && (*it)->getCharacterObj() == '&') {
                std::cout << "You pick up the golden idol" << std::endl;
                std::cout << "Congratulations, you won!" << std::endl;
                exit(1);
            }
            if ((*it)->rows() == row && (*it)->cols() == col && (*it)->getCharacterObj() == ')') {
                m_message.push_back("You picked up a " + (*it)->name());
                m_player->returnInventory().push_back(new Weapon((*it)->name(), (*it)->rows(), (*it)->cols()));
                setObjectCount(getObjectCount() - 1);
                delete* it;
                m_objects.erase(it);
                break;

            }
            if ((*it)->rows() == row && (*it)->cols() == col && (*it)->getCharacterObj() == '?') {
                m_message.push_back("You picked up a scroll called " + (*it)->name());
                m_player->returnInventory().push_back(new Scroll((*it)->name(), (*it)->rows(), (*it)->cols()));
                setObjectCount(getObjectCount() - 1);
                delete* it;
                m_objects.erase(it);
                break;
            }

        }
    }
    else {
        m_message.push_back("You're inventory is too full"); 
    }
}

void Temple::removeMonster(Monster* monster) {
    //implement part where monster dies can drop object here

    // magic fangs of sleep, magic axes, and teleportation scrolls are never placed on the level, implemented here 
    // dragons spawn any scroll just call randInt to choose a scroll 

    auto it = std::find(m_monsters.begin(), m_monsters.end(), monster);
    int r, c; 
    if (it != m_monsters.end()) {
         r = (*it)->rows();  //get the rows and cols of the monster
         c = (*it)->cols();
        if ((*it)->chanceOfDrop() == 1 && m_map[r][c] != ')') {   // if there is not existing object and the chance of integer choice is 1 then 
            if ((*it)->getCharacterMonster() == 'B') {  // check the monster character if boogeyman drop magic axe 
                m_objects.push_back(new Weapon("magic axe", r, c));  
                setObjectCount(getObjectCount() + 1);
                delete* it; //delete
                m_monsters.erase(it);   //delete monster
                setMonsterCount(getMonsterCount() - 1); //deincriment the size by one 
            }
            else if ((*it)->getCharacterMonster() == 'G') {  
                int choice = randInt(1, 2); 
                if (choice == 1) {
                    m_objects.push_back(new Weapon("magic axe", r, c));  
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one 
                }
                if (choice == 2) {
                    m_objects.push_back(new Weapon("magic fangs of sleep", r, c));  
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one 
                }
            }
            else if ((*it)->getCharacterMonster() == 'S') {
                m_objects.push_back(new Weapon("magic fangs of sleep", r, c));  
                setObjectCount(getObjectCount() + 1);
                delete* it; //delete
                m_monsters.erase(it);   //delete monster
                setMonsterCount(getMonsterCount() - 1); //deincriment the size by one 
            }
            else if ((*it)->getCharacterMonster() == 'D') { // dragons will always drop something 
                int scrollnumber = randInt(1, 5);
                if (scrollnumber == 1) {
                    m_objects.push_back(new Scroll("scroll of teleportation", r, c));
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one 
                }
                if (scrollnumber == 2) {
                    m_objects.push_back(new Scroll("scroll of enhance armor", r, c));
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one 
                }
                if (scrollnumber == 3) {
                    m_objects.push_back(new Scroll("scroll of raise strength", r, c));
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one
                }
                if (scrollnumber == 4) {
                    m_objects.push_back(new Scroll("scroll of enhance dexterity", r, c));
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one

                }
                if (scrollnumber == 5) {
                    m_objects.push_back(new Scroll("scroll of enhance health", r, c));
                    setObjectCount(getObjectCount() + 1);
                    delete* it; //delete
                    m_monsters.erase(it);   //delete monster
                    setMonsterCount(getMonsterCount() - 1); //deincriment the size by one
                }
            }
        }
        else {  //nothing is dropped then just delete the monster
            delete* it;
            m_monsters.erase(it);
            setMonsterCount(getMonsterCount() - 1);
        }
    }
}

bool Temple::goblinBFS(int sr, int sc, int er, int ec, int smellDistance, std::vector<std::string>& path) {
   
    return false;  
}

int Temple::getgoblinsmell()
{
    return m_goblinsmell;
}



bool Temple::isInBounds(int row, int col) const {
    return m_map[row][col] != '#' && m_map[row][col] != '@' && m_map[row][col] != 'B' && m_map[row][col] != 'S' && m_map[row][col] != 'G' && m_map[row][col] != 'D' && m_map[row][col] != ')';
}

