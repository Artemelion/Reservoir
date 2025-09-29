#include "Reservoir.h"
using namespace std;

Reservoir::Reservoir()
{
	name = nullptr;
	type = nullptr;
	width = 0.0;
	length = 0.0;
	maxDepth = 0.0;
}

Reservoir::Reservoir(const char* _name, const char* _type, double _width, double _length, double _maxDepth)
{
	if (_name != nullptr)
	{
		name = new char[strlen(_name) + 1];
		strcpy_s(name, strlen(_name) + 1, _name);
	}
	else
	{
		name = nullptr;
	}
	if (_type != nullptr)
	{
		type = new char[strlen(_type) + 1];
		strcpy_s(type, strlen(_type) + 1, _type);
	}
	else
	{
		type = nullptr;
	}
	if (_width >= 0.0) width = _width; else width = 0.0;
	if (_length >= 0.0) length = _length; else length = 0.0;
	if (_maxDepth >= 0.0) maxDepth = _maxDepth; else maxDepth = 0.0;
}

Reservoir::Reservoir(const Reservoir& other)
{
	if (other.name != nullptr)
	{
		name = new char[strlen(other.name) + 1];
		strcpy_s(name, strlen(other.name) + 1, other.name);
	}
	else
	{
		name = nullptr;
	}
	if (other.type != nullptr)
	{
		type = new char[strlen(other.type) + 1];
		strcpy_s(type, strlen(other.type) + 1, other.type);
	}
	else
	{
		type = nullptr;
	}
	width = other.width;
	length = other.length;
	maxDepth = other.maxDepth;
}

Reservoir& Reservoir::operator=(const Reservoir& other)
{
	if (this == &other) return *this;
	delete[] name;
	delete[] type;
	if (other.name != nullptr)
	{
		name = new char[strlen(other.name) + 1];
		strcpy_s(name, strlen(other.name) + 1, other.name);
	}
	else
	{
		name = nullptr;
	}
	if (other.type != nullptr)
	{
		type = new char[strlen(other.type) + 1];
		strcpy_s(type, strlen(other.type) + 1, other.type);
	}
	else
	{
		type = nullptr;
	}
	width = other.width;
	length = other.length;
	maxDepth = other.maxDepth;
	return *this;
}

Reservoir::~Reservoir()
{
	delete[] name;
	delete[] type;
	name = nullptr;
	type = nullptr;
}

char* Reservoir::GetName()
{
	return name;
}
char* Reservoir::GetType()
{
	return type;
}
double Reservoir::GetWidth()
{
	return width;
}
double Reservoir::GetLength()
{
	return length;
}
double Reservoir::GetMaxDepth()
{
	return maxDepth;
}

void Reservoir::SetName(const char* _name)
{
	delete[] name;
	if (_name != nullptr)
	{
		name = new char[strlen(_name) + 1];
		strcpy_s(name, strlen(_name) + 1, _name);
	}
	else
	{
		name = nullptr;
	}
}
void Reservoir::SetType(const char* _type)
{
	delete[] type;
	if (_type != nullptr)
	{
		type = new char[strlen(_type) + 1];
		strcpy_s(type, strlen(_type) + 1, _type);
	}
	else
	{
		type = nullptr;
	}
}
void Reservoir::SetWidth(double _width)
{
	if (_width >= 0.0) width = _width; else width = 0.0;
}
void Reservoir::SetLength(double _length)
{
	if (_length >= 0.0) length = _length; else length = 0.0;
}
void Reservoir::SetMaxDepth(double _maxDepth)
{
	if (_maxDepth >= 0.0) maxDepth = _maxDepth; else maxDepth = 0.0;
}

double Reservoir::CalculateApproximateVolume()
{
	return width * length * maxDepth;
}
double Reservoir::CalculateSurfaceArea()
{
	return width * length;
}

bool Reservoir::IsSameType(Reservoir& other)
{
	if (type == nullptr || other.type == nullptr) return false;
	if (strcmp(type, other.type) == 0) return true; else return false;
}

int Reservoir::CompareSurfaceAreaIfSameType(Reservoir& other)
{
	if (IsSameType(other) == false) return 2;
	double a1 = CalculateSurfaceArea();
	double a2 = other.CalculateSurfaceArea();
	double eps = 1e-9;
	if (a1 < a2 - eps) return -1;
	if (a1 > a2 + eps) return 1;
	return 0;
}

void Reservoir::Print()
{
	cout << "name=";
	if (name != nullptr) cout << name; else cout << "null";
	cout << ", type=";
	if (type != nullptr) cout << type; else cout << "null";
	cout << ", width=" << width << ", length=" << length << ", maxDepth=" << maxDepth
		<< ", area=" << CalculateSurfaceArea()
		<< ", volumeApprox=" << CalculateApproximateVolume() << endl;
}

ReservoirArray::ReservoirArray()
{
	items = nullptr;
	count = 0;
}
ReservoirArray::ReservoirArray(const ReservoirArray& other)
{
	count = other.count;
	if (count > 0)
	{
		items = new Reservoir[count];
		for (int i = 0; i < count; i = i + 1) items[i] = other.items[i];
	}
	else
	{
		items = nullptr;
	}
}
ReservoirArray& ReservoirArray::operator=(const ReservoirArray& other)
{
	if (this == &other) return *this;
	delete[] items;
	count = other.count;
	if (count > 0)
	{
		items = new Reservoir[count];
		for (int i = 0; i < count; i = i + 1) items[i] = other.items[i];
	}
	else
	{
		items = nullptr;
	}
	return *this;
}
ReservoirArray::~ReservoirArray()
{
	delete[] items;
	items = nullptr;
	count = 0;
}
int ReservoirArray::GetCount()
{
	return count;
}
Reservoir& ReservoirArray::GetAt(int index)
{
	if (index < 0 || index >= count) index = 0;
	return items[index];
}
void ReservoirArray::AddItem(const Reservoir& item)
{
	Reservoir* tmp = new Reservoir[count + 1];
	for (int i = 0; i < count; i = i + 1) tmp[i] = items[i];
	tmp[count] = item;
	delete[] items;
	items = tmp;
	count = count + 1;
}
bool ReservoirArray::RemoveAtIndex(int index)
{
	if (index < 0 || index >= count) return false;
	if (count == 1)
	{
		delete[] items;
		items = nullptr;
		count = 0;
		return true;
	}
	Reservoir* tmp = new Reservoir[count - 1];
	int w = 0;
	for (int i = 0; i < count; i = i + 1)
	{
		if (i == index) continue;
		tmp[w] = items[i];
		w = w + 1;
	}
	delete[] items;
	items = tmp;
	count = count - 1;
	return true;
}
int ReservoirArray::FindIndexByName(const char* _name)
{
	if (_name == nullptr) return -1;
	for (int i = 0; i < count; i = i + 1)
	{
		char* n = items[i].GetName();
		if (n != nullptr && strcmp(n, _name) == 0) return i;
	}
	return -1;
}
void ReservoirArray::ClearAll()
{
	delete[] items;
	items = nullptr;
	count = 0;
}
void ReservoirArray::PrintAllItems()
{
	cout << "count=" << count << endl;
	for (int i = 0; i < count; i = i + 1)
	{
		cout << "[" << i << "] ";
		items[i].Print();
	}
}
