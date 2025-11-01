#include "Actor.h" 
#include "Weapon.h" 
#include "Scroll.h"


// Actor implementation

Actor::Actor() {}

Actor::~Actor() {

}

Weapon* Actor::weapons() const
{
    return m_weapons;
}

Scroll* Actor::scrolls() const {
    return m_scrolls; 
}

void Actor::setR(int r) {
    m_r = r;
}

void Actor::setC(int c) {
    m_c = c;
}

void Actor::setTemple(Temple* temple) {
    m_temple = temple;
}

bool Actor::setHp(int hp) {
    if (hp > 99 )
        m_hp = hp; 
    else 
     m_hp = hp;
    return true; 
}

void Actor::setWeapon(Weapon* weapon) {
    m_weapons = weapon; 
}

void Actor::setArmor(int armor) {
    if (armor > 99)
        m_armor = 99; 
    else 
        m_armor = armor;
}

void Actor::setStrength(int strength) {
    if (strength > 99)
        m_strength = 99; 
    else 
        m_strength = strength;
}

void Actor::setDexterity(int dex) {
    if (dex > 99)
        m_dexterity = 99; 
    else 
      m_dexterity = dex;
}

void Actor::setName(std::string name)
{
    m_name = name; 
}

void Actor::setSleep(int sleep)
{
    m_sleep = sleep; 
}

int Actor::sleep() const
{
    return m_sleep;
}

void Actor::maxhp(int change)
{
    m_maxhp = change; 
}

int Actor::getmaxhp()
{
    return m_maxhp; 
}

std::string Actor::getName()
{
    return m_name;
}

Temple* Actor::getTemple() const {
    return m_temple;
}

int Actor::rows() const {
    return m_r;
}

int Actor::cols() const {
    return m_c;
}

int Actor::hp() const {
    return m_hp;
}

int Actor::strength() const {
    return m_strength;
}

int Actor::armor() const {
    return m_armor;
}

int Actor::dexterity() const {
    return m_dexterity;
}


