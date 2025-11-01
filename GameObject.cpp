#include "GameObject.h"

GameObject::GameObject()
{
	setR(0); 
	setC(0); 
	setCharacterObj(' '); 
}

GameObject::~GameObject()
{
}

void GameObject::setR(int r)
{
	m_row = r; 
}

void GameObject::setC(int c)
{
	m_col = c; 
}


void GameObject::setName(std::string name)
{
	m_name = name; 
}

char GameObject::getCharacterObj() const
{
	return m_character; 
}



void GameObject::setCharacterObj(char input)
{
	m_character = input; 
}

void GameObject::setType(int objecttype)
{
	m_type = objecttype; 
}

int GameObject::getType()
{
	return m_type;
}

std::string GameObject::name() const
{
	return m_name;
}

int GameObject::rows() const
{
	return m_row; 
}

int GameObject::cols() const
{
	return m_col; 
}
