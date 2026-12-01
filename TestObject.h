#pragma once
#include <iostream>

using namespace std;

class TestObject
{
	int id;
	double value;
	static int aliveCount;

public:
	TestObject(int id = 0, double value = 0.0);
	~TestObject();

	int GetId() const;
	double GetValue() const;
	void SetValue(double value);
	void Print() const;

	static int GetAliveCount();
};
