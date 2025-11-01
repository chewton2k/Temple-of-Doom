#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H
#include <string> 


class Temple; 

class GameObject {
public:
	GameObject();
	virtual ~GameObject();

	//accessors: 
	void setR(int r);
	void setC(int c);
	void setName(std::string name); 
	void setCharacterObj(char input);
	void setType(int objecttype); 


	int getType(); 
	std::string name() const; 
	char getCharacterObj() const;
	int rows() const;
	int cols() const;



private:
	int m_type; //1 weapon, 2 scroll
	std::string m_name; 
	char m_character; 
	int m_row; 
	int m_col; 
};







#endif

