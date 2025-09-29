#pragma once
#include <iostream>

class Reservoir
{
private:
	char* name;
	char* type;
	double width;
	double length;
	double maxDepth;

public:
	Reservoir();
	Reservoir(const char* _name, const char* _type, double _width, double _length, double _maxDepth);
	Reservoir(const Reservoir& other);
	Reservoir& operator=(const Reservoir& other);
	~Reservoir();

	char* GetName();
	char* GetType();
	double GetWidth();
	double GetLength();
	double GetMaxDepth();

	void SetName(const char* _name);
	void SetType(const char* _type);
	void SetWidth(double _width);
	void SetLength(double _length);
	void SetMaxDepth(double _maxDepth);

	double CalculateApproximateVolume();
	double CalculateSurfaceArea();

	bool IsSameType(Reservoir& other);
	int CompareSurfaceAreaIfSameType(Reservoir& other);

	void Print();
};

class ReservoirArray
{
private:
	Reservoir* items;
	int count;

public:
	ReservoirArray();
	ReservoirArray(const ReservoirArray& other);
	ReservoirArray& operator=(const ReservoirArray& other);
	~ReservoirArray();

	int GetCount();
	Reservoir& GetAt(int index);
	void AddItem(const Reservoir& item);
	bool RemoveAtIndex(int index);
	int FindIndexByName(const char* _name);
	void ClearAll();
	void PrintAllItems();
};
