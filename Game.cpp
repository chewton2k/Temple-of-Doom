// Game.cpp
#include <cstdlib>
#include <string>
#include "Game.h"
#include "Monster.h"
#include <iostream>

// Implement these and other Game member functions you may have added.

Game::Game(int goblinSmellDistance) {
    m_temple = new Temple(goblinSmellDistance);
    m_temple->setLevel(0);
    m_temple->generateRooms();
    while (true) {
        if (m_temple->addPlayer() && m_temple->addObjects() && m_temple->addMonster()) {
            break;
        }
    }

}

Game::~Game() {
    delete m_temple; 
}


void Game::play() {
    clearScreen(); 
    char input(' ');
    while (true) {
        int increasehealth = randInt(1, 10); 
        if (increasehealth == 1) {
            if (m_temple -> player() -> hp() < m_temple -> player() -> getmaxhp())
            m_temple -> player() -> setHp(m_temple -> player() -> hp() + 1); 
        }
        m_temple->display();    // call display level 
        if (!m_temple->player()->isAlive()) {
            std::cout << "Press q to exit." << std::endl;
            while (input != 'q') {
                input = getCharacter();
            }
            exit(1);
        }
        if (m_temple->player()->sleep() > 0) { // if there is a sleep timer
            // std::cout << m_temple->player()->sleep() << std::endl; // to check the timer 
            m_temple->player()->setSleep(m_temple->player()->sleep() - 1); //subtract sleep timer and set it as the new one 
            getCharacter(); //void all the characters that the player puts; 
            for (int i = 0; i < m_temple->getMonsterCount(); i++) {
                m_temple->monster(i)->action();
                m_temple->setMap();
            }
            continue; //continue because the player cannot do inputs; 
        }
        input = getCharacter(); //input to character
        if (input == 'q') {
            exit(1); 
        }
        else {
            switch (input) {
            case ARROW_LEFT:
            case ARROW_RIGHT:
            case ARROW_DOWN:
            case ARROW_UP: {
                m_temple->player()->move(input);
                m_temple->setMap(); 
                break;
            }
            case 'g': {
                m_temple->pickUp(); 
                break;
            }
            case 'r': {
                m_temple->player()->readScroll();
                break;
            }
            case 'i': {
                m_temple->player()->displayInventory();
                break;
            }
            case '>':
                m_temple->goToNextLevel();
                break;
            case 'c':
                m_temple->player()->cheat();
                break;
            case 'w': {
                m_temple->player()->wield();
                break;
            }
            default:
                break;
            }
            //determine where to go 
            for (int i = 0; i < m_temple->getMonsterCount(); i++) {
                m_temple->monster(i)->action();
                m_temple->setMap();
            }

        }
    }
}









// You will presumably add to this project other .h/.cpp files for the various
// classes of objects you need to play the game:  player, monsters, weapons, 
// etc.  You might have a separate .h/.cpp pair for each class (e.g., Player.h,
// Bogeyman.h, etc.), or you might put the class declarations for all actors in
// Actor.h, all game objects in GameObject.h, etc.
