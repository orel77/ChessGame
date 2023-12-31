#pragma once
#include <string>

class Piece {
protected:
	std::string _type;
	std::string _name;
	int _maxSteps;
	int _row;
	int _col;

public:
	Piece(const std::string& type, const std::string& name, const int maxSteps, const int row, const int col);
	~Piece();
	const std::string& GetName() const;
	const std::string& GetType() const;
	const int GetMaxSteps() const;
	const int GetRow() const;
	const int GetCol() const;
	void SetName(const std::string& name);
	void SetType(const std::string& type);
	void SetRow(const int row);
	void SetCol(const int col);
	virtual bool Move(const int srcRow, const int srcCol, const int dstRow, const int dstCol, char* errorCode) = 0;

};
