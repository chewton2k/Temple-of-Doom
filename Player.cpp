#include <iostream> 
#include "Player.h"
#include "Weapon.h"


Player::Player(Temple* level, int r, int c) {
    setTemple(level);
    m_temple = level;
    setR(r);
    setC(c);
    maxhp(20); 
    setHp(20);
    setWeapon(new Weapon("short sword", 0, 0));
    setArmor(2);
    setStrength(2);
    setDexterity(2);
    setSleep(0); 
    setName("Player"); 

    if (level == nullptr) {
        exit(1);
    }
}

Player::~Player() {
    for (int i = 0; i < m_inventory.size(); i++)
        delete m_inventory[i]; 
}




bool Player::readScroll() {
    clearScreen();
    std::cout << "Inventory:" << std::endl;
    for (int i = 0; i < m_inventory.size(); i++) {
        char letter = 97 + i; 
        std::cout <<  letter << ". " << m_inventory[i]->name() << std::endl;
    }

    char input = getCharacter();
    int scrollnumber = input - 97;

    if (scrollnumber < 0 || scrollnumber >= m_inventory.size()) {
        return false;
    }

    int r, c;

    // check if the item can be wielded
    if (m_inventory[scrollnumber]->getType() == 2) { //type 2 is a scroll
        Scroll* chosenscroll = dynamic_cast<Scroll*>(m_inventory[scrollnumber]);
        if (chosenscroll!= nullptr) {
            m_temple->returnmessage().push_back("You read the scroll called " + chosenscroll->name());
            if (chosenscroll->name() == "scroll of raise strength") {
                m_temple->returnmessage().push_back("Your muscle buldge.");
                setStrength(strength() + randInt(1, 3));
            }
            else if (chosenscroll->name() == "scroll of enhance health") {
                m_temple->returnmessage().push_back("You feel your heart beating stronger.");
                maxhp(getmaxhp() + randInt(3, 8)); 
            }
            else if (chosenscroll->name() == "scroll of enhance armor") {
                int result = randInt(1, 3); 
                if (result == 1 || result == 2) {
                    m_temple->returnmessage().push_back("Your armor glows blue.");
                    setArmor(armor() + result);
                }
                else {
                    m_temple->returnmessage().push_back("Your armor glows silver.");
                }

            }
            else if (chosenscroll->name() == "scroll of enhance dexterity") {
                m_temple->returnmessage().push_back("You feel like less of a klutz.");
                setDexterity(dexterity() + 1);
            }
            else if (chosenscroll->name() == "scroll of teleportation") {
                //m_temple->returnmessage().push_back("You got drunk and lost your way."); 
                m_temple->returnmessage().push_back("You feel your body wrenched in space and time. ");
                do {
                    r = randInt(2, 16);
                    c = randInt(2, 69); 
                } while (!m_temple->isInBounds(r, c)); 
                setR(r); 
                setC(c); 
            }
            delete chosenscroll; // delete the scroll object
            m_inventory.erase(m_inventory.begin() + scrollnumber); // erase the scroll from inventory 
        }
    }
    else {
        m_temple->returnmessage().push_back("You can't read " + m_inventory[scrollnumber]->name());
    }

    //if statements to apply affects 
    return true;

}

bool Player::wield() {
    clearScreen();
    std::cout << "Inventory:" << std::endl;
    for (int i = 0; i < m_inventory.size(); i++) {
        char letter = 97 + i;
        std::cout << letter << ". " << m_inventory[i]->name() << std::endl;
    }
    char input = getCharacter();
    int weaponNumber = input - 97;

    if (weaponNumber < 0 || weaponNumber >= m_inventory.size()) {
        return false;
    }


    // check if the item can be wielded
    if (m_inventory[weaponNumber]->getType() == 1) { //type 1 is a weapon
        Weapon* chosenWeapon = dynamic_cast<Weapon*>(m_inventory[weaponNumber]);
        if (chosenWeapon != nullptr) {
            setWeapon(chosenWeapon); // Assume setWeapon sets the current weapon
            m_temple->returnmessage().push_back("You are wielding " + chosenWeapon->name());
        }
        else {
            m_temple->returnmessage().push_back("You can't wield this item.");
        }
    }
    else {
        m_temple->returnmessage().push_back("You can't wield " + m_inventory[weaponNumber]->name());
    }
    return true;
}

bool Player::cheat()
{
    setStrength(9); 
    return setHp(50);
}

bool Player::displayInventory()
{
    clearScreen();
    std::cout << "Inventory:" << std::endl;
    for (int i = 0; i < m_inventory.size(); i++) {
        char letter = 97 + i;
        std::cout << letter << ". " << m_inventory[i]->name() << std::endl;
    }
    getCharacter();  
    return true; 
}

std::vector<GameObject*>& Player::returnInventory()
{
    return m_inventory; 
}


void Player::move(char direction) {


    int playerR = rows();
    int playerC = cols();

    int weaponDexterity(0);
    int damage(0);
    int sleeptime(0);
    int sleepchance(0);
    if (weapons() -> name() == "magic fangs of sleep") { //magic fangs of sleep 
        weaponDexterity = 3;
        damage = 2;
        sleepchance = randInt(1, 5); //chance to put to sleep 
    }
    else if (weapons() -> name() == "magic axe") {  //magic axe 
        weaponDexterity = 5;
        damage = 5;
    }
    else if (weapons()->name() == "short sword") {  //short sword
        weaponDexterity = 0; 
        damage = 2; 
    }
    else if (weapons()->name() == "long sword") {    //long sword
        weaponDexterity = 2;
        damage = 4;
    }
    else if (weapons()->name() == "mace") {    //mace
        weaponDexterity = 0; 
        damage = 2; 
    }


    for (int i = 0; i < m_temple->getMonsterCount(); i++) {
        int monsterR = m_temple->monster(i)->rows();
        int monsterC = m_temple->monster(i)->cols();


        if (sleepchance == 1) {
            sleeptime = randInt(2, 6);
            // chance equal to 
            if (m_temple->monster(i)->sleep() == 0) {   //if sleep time was not set the first time; 
                sleeptime = randInt(2, 6);
                m_temple->monster(i)->setSleep(sleeptime);

            }
            else if (sleeptime > m_temple->monster(i)->sleep()) {    //if sleeptime is longer than what the player is put to sleep then set to sleep
                m_temple->monster(i)->setSleep(sleeptime);
            }
            //                         m_temple->returnmessage().push_back("");
        }
        // calculate the distance to the player
        int distance = abs(monsterR - playerR) + abs(monsterC - playerC);
        if (distance == 1 && !m_temple->newPosi(playerR, playerC, direction)) {    //if the monster is close enough and the person is not moving away 
            //checks if there is a monster in the direction that the player is going in
            if (monsterR == playerR - 1 && direction == ARROW_UP) {
                int attackerpoints = dexterity() + weaponDexterity;
                int defenderpoints = m_temple->monster(i)->dexterity() + m_temple->monster(i)->armor();
                if (randInt(1, attackerpoints) >= randInt(1, defenderpoints)) {
                    int damagepoints = randInt(2, strength() + damage - 1);

                    //subtract damagepoints from hp 
                    int monsterCurrentHp = m_temple->monster(i)->hp();
                    int newHp = monsterCurrentHp - damagepoints;

                    m_temple->monster(i)->setHp(newHp); 
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple -> monster(i) -> getName() + " and hits.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons() -> name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    break; 
                }
                else {
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    break; 
                }
            }
            if (direction == ARROW_DOWN && monsterR == playerR + 1) {
                int attackerpoints = dexterity() + weaponDexterity;
                int defenderpoints = m_temple->monster(i)->dexterity() + m_temple->monster(i)->armor();
                if (randInt(1, attackerpoints) >= randInt(1, defenderpoints)) {
                    int damagepoints = randInt(2, strength() + damage - 1);

                    //subtract damagepoints from hp 
                    int monsterCurrentHp = m_temple->monster(i)->hp();
                    int newHp = monsterCurrentHp - damagepoints;

                    m_temple->monster(i)->setHp(newHp);
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    break;
                }
                else {
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    break;
                }
            }
            if (direction == ARROW_RIGHT && monsterC == playerC + 1) {
                int attackerpoints = dexterity() + weaponDexterity;
                int defenderpoints = m_temple->monster(i)->dexterity() + m_temple->monster(i)->armor();
                if (randInt(1, attackerpoints) >= randInt(1, defenderpoints)) {
                    int damagepoints = randInt(2, strength() + damage - 1);

                    //subtract damagepoints from hp 
                    int monsterCurrentHp = m_temple->monster(i)->hp();
                    int newHp = monsterCurrentHp - damagepoints;

                    m_temple->monster(i)->setHp(newHp);
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    break;
                }
                else {
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    break;
                }
            }
            if (direction == ARROW_LEFT && monsterC == playerC - 1) {
                int attackerpoints = dexterity() + weaponDexterity;
                int defenderpoints = m_temple->monster(i)->dexterity() + m_temple->monster(i)->armor();
                if (randInt(1, attackerpoints) >= randInt(1, defenderpoints)) {
                    int damagepoints = randInt(2, strength() + damage - 1);

                    //subtract damagepoints from hp 
                    int monsterCurrentHp = m_temple->monster(i)->hp();
                    int newHp = monsterCurrentHp - damagepoints;

                    m_temple->monster(i)->setHp(newHp);
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and hits.");
                    }
                    break;
                }
                else {
                    if (weapons()->name() == "magic fangs of sleep") {
                        m_temple->returnmessage().push_back("Player strikes magic fangs of sleep at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "magic axe") {
                        m_temple->returnmessage().push_back("Player chops " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else if (weapons()->name() == "mace") {
                        m_temple->returnmessage().push_back("Player swings " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    else {
                        m_temple->returnmessage().push_back("Player slashes " + weapons()->name() + " at " + m_temple->monster(i)->getName() + " and misses.");
                    }
                    break;
                }
            }
        }
    }
    int newC = cols();
    int newR = rows();
    if (m_temple->newPosi(newR, newC, direction) == true) { //if new position is allowed 
            setR(newR);
            setC(newC);
    }
 
}

bool Player::isAlive() const
{
    return hp() > 0; 
}

bool Player::attack()
{
    return true; 
}

